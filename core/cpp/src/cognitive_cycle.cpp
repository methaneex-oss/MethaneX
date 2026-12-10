#include "jarvis/core/cognitive_cycle.hpp"

#include <algorithm>
#include <limits>
#include <string>
#include <utility>

namespace jarvis::core {

std::optional<Goal> CognitiveCycle::select_goal(const CognitiveCycleInput& input,
                                                const std::vector<Goal>& eligible) const {
    if (eligible.empty()) {
        return std::nullopt;
    }

    if (input.goal_id.has_value()) {
        const auto it = std::find_if(eligible.begin(), eligible.end(), [&](const Goal& goal) {
            return goal.id == *input.goal_id;
        });
        if (it == eligible.end()) {
            return std::nullopt;
        }
        return *it;
    }

    return eligible.front();
}

CognitiveCycleResult CognitiveCycle::run(const CognitiveCycleInput& input) const {
    CognitiveCycleResult result;

    if (input.perception.has_value() &&
        (input.perception->sequence == 0 ||
         !RepresentationEngine{}.validate(*input.perception))) {
        result.status = CognitiveCycleStatus::failed;
        result.error = "cognitive_cycle_perception_invalid";
        return result;
    }
    result.context.perception = input.perception;

    if (input.planning_horizon == 0 && !input.perception.has_value()) {
        result.status = CognitiveCycleStatus::no_action;
        return result;
    }

    Event cognitive_observation = input.observation;
    if (input.perception.has_value()) {
        RepresentationEngine codec;
        if (input.recorded_observation.has_value()) {
            Event raw_recorded = codec.cognitive_view(
                input.recorded_observation->event);
            for (auto field = raw_recorded.data.begin(); field != raw_recorded.data.end();) {
                if (field->first.rfind("percept.node.", 0) == 0) {
                    field = raw_recorded.data.erase(field);
                } else {
                    ++field;
                }
            }
            const auto reconstructed = codec.materialize(
                std::move(raw_recorded), *input.perception);
            if (input.recorded_observation->event.sequence == 0 ||
                !reconstructed.has_value() ||
                reconstructed->persisted_event.data !=
                    input.recorded_observation->event.data) {
                result.status = CognitiveCycleStatus::failed;
                result.error = "cognitive_cycle_perception_record_mismatch";
                return result;
            }
            result.context.observation = *input.recorded_observation;
            cognitive_observation = codec.cognitive_view(
                input.recorded_observation->event);
        } else {
            if (input.observation.kind != "observation") {
                result.status = CognitiveCycleStatus::failed;
                result.error = "cognitive_cycle_perception_requires_observation_event";
                return result;
            }
            auto materialized = codec.materialize(input.observation, *input.perception);
            if (!materialized.has_value()) {
                result.status = CognitiveCycleStatus::failed;
                result.error = "cognitive_cycle_perception_materialization_failed";
                return result;
            }
            result.context.observation = brain_.observe(materialized->persisted_event);
            if (result.context.observation.event.sequence == 0) {
                result.status = CognitiveCycleStatus::failed;
                result.error = "cognitive_cycle_perception_persistence_failed";
                return result;
            }
            cognitive_observation = std::move(materialized->cognitive_event);
            cognitive_observation.sequence = result.context.observation.event.sequence;
            cognitive_observation.timestamp_ns = result.context.observation.event.timestamp_ns;
        }
    } else {
        result.context.observation = input.recorded_observation.has_value()
            ? *input.recorded_observation : brain_.observe(input.observation);
    }
    result.context.attention = brain_.attention();
    result.context.strategy = brain_.strategy();
    result.context.attended_features = brain_.attention_focus(input.memory_limit);
    Attributes attended_query;
    for (const auto& feature : result.context.attended_features) {
        const auto observed = cognitive_observation.data.find(feature.key);
        if (observed != cognitive_observation.data.end()) {
            attended_query.insert_or_assign(feature.key, observed->second);
        }
    }
    if (attended_query.empty()) attended_query = cognitive_observation.data;
    result.context.attended_context = attended_query;
    // The current observation is already available in the cognitive context.
    // Do not let it consume a slot intended for retrieved prior experience.
    std::size_t recall_limit = input.memory_limit;
    if (recall_limit < std::numeric_limits<std::size_t>::max()) ++recall_limit;
    result.context.memories = brain_.memory().recall_ranked(
        result.context.attended_context, recall_limit);
    result.context.memories.erase(
        std::remove_if(result.context.memories.begin(), result.context.memories.end(),
            [&](const MemoryRecord& memory) {
                return memory.event.sequence >= result.context.observation.event.sequence;
            }),
        result.context.memories.end());
    if (result.context.memories.size() > input.memory_limit) {
        result.context.memories.resize(input.memory_limit);
    }
    result.context.beliefs = brain_.beliefs();
    if (input.planning_horizon == 0) {
        result.status = CognitiveCycleStatus::no_action;
        return result;
    }
    result.context.causal_links = brain_.causal_links();

    std::uint64_t working_memory_floor =
        result.context.observation.event.sequence;
    if (input.working_memory_window != 0) {
        const auto recent_events = brain_.memory().recent(input.working_memory_window);
        if (!recent_events.empty()) working_memory_floor = recent_events.front().sequence;
    }

    ReasoningProblem problem;
    problem.premises = result.context.beliefs;
    problem.causal_links = result.context.causal_links;
    problem.max_steps = input.reasoning_steps;
    problem.episodic_memories = result.context.memories;
    problem.current_context = result.context.attended_context;
    problem.observed_context = cognitive_observation.data;
    problem.has_observation_context = true;
    problem.current_sequence = result.context.observation.event.sequence;
    problem.working_memory_floor = working_memory_floor;
    result.context.reasoning = ReasoningEngine{}.solve(problem);
    if (!result.context.reasoning.valid) {
        // Contradictory premises or deductions invalidate the current decision
        // basis. Do not execute an action from a cognitively inconsistent state.
        result.status = CognitiveCycleStatus::failed;
        result.error = "cognitive_cycle_reasoning_contradiction";
        result.context.reflection = brain_.reflect();
        return result;
    }

    // Reasoning is part of the decision path, not a diagnostic side-channel:
    // supported deductions become assumptions for the next predictive stage.
    const auto& reasoned_assumptions = result.context.reasoning.active_conclusions;

    // Project the reasoned state through the causal model and persist the
    // resulting predictions. Keys are cycle-scoped so every prediction remains
    // independently resolvable by the outcome/learning layer.
    if (!result.context.causal_links.empty()) {
        const auto simulation = brain_.simulate(reasoned_assumptions, input.planning_horizon);
        // Preserve the causal model's ambiguity penalty, then temper it with
        // persisted outcome error for each stable prediction key. The empirical
        // reliability factor is an error complement, not a calibrated probability.
        double reliability_sum = 0.0;
        std::size_t reliability_count = 0;
        for (const auto& projected : simulation.predictions) {
            if (projected.key.empty()) continue;
            reliability_sum += brain_.prediction_reliability(projected.key);
            ++reliability_count;
        }
        const double feedback_reliability = reliability_count == 0
            ? 1.0 : reliability_sum / static_cast<double>(reliability_count);
        const double model_confidence =
            std::clamp(simulation.confidence * feedback_reliability, 0.0, 1.0);
        const double reasoning_confidence =
            std::clamp(result.context.reasoning.confidence, 0.0, 1.0) *
            (1.0 - std::clamp(result.context.reasoning.episodic_conflict, 0.0, 1.0));
        const double perception_confidence = input.perception.has_value()
            ? std::clamp(input.perception->confidence, 0.0, 1.0) : 1.0;
        result.context.prediction_confidence =
            std::min({model_confidence, reasoning_confidence, perception_confidence});
        const std::string prefix = "cycle." + std::to_string(result.context.observation.event.sequence) + ".";
        result.context.predictions.reserve(simulation.predictions.size());
        for (const auto& projected : simulation.predictions) {
            if (projected.key.empty()) continue;
            double episodic_conflict = 0.0;
            for (const auto& evidence : result.context.reasoning.episodic_evidence) {
                if (evidence.conclusion_key == projected.key && !evidence.agrees) {
                    episodic_conflict = std::max(
                        episodic_conflict, evidence.context_similarity *
                            evidence.memory_reliability);
                }
            }
            const double prediction_confidence = std::min(
                std::clamp(projected.confidence *
                    brain_.prediction_reliability(projected.key), 0.0, 1.0),
                std::min(
                    std::clamp(result.context.reasoning.confidence, 0.0, 1.0),
                    std::min(
                        input.perception.has_value()
                            ? std::clamp(input.perception->confidence, 0.0, 1.0) : 1.0,
                        1.0 - episodic_conflict)));
            const auto prediction = brain_.predict(
                prefix + projected.key,
                projected.value,
                prediction_confidence,
                projected.key);
            if (!prediction.key.empty()) result.context.predictions.push_back(prediction);
        }
    }

    result.context.eligible_goals = brain_.eligible_goals();
    const auto selected = select_goal(input, result.context.eligible_goals);
    if (!selected.has_value()) {
        result.status = input.goal_id.has_value() ? CognitiveCycleStatus::invalid_goal
                                                   : CognitiveCycleStatus::no_goal;
        result.context.reflection = brain_.reflect();
        return result;
    }
    result.context.selected_goal = *selected;

    if (input.candidate_actions.empty()) {
        result.status = CognitiveCycleStatus::no_action;
        result.context.reflection = brain_.reflect();
        return result;
    }

    // Environment-supplied utility is the current task estimate. Add the
    // persisted empirical reward for each action so verified experience can
    // change future planning and selection without a hard-coded action map.
    auto candidate_actions = input.candidate_actions;
    result.context.action_value_evidence.reserve(candidate_actions.size());
    for (auto& action : candidate_actions) {
        const auto estimate = brain_.action_value_estimate(
            action.name, result.context.attended_context);
        action.utility += estimate.value;
        result.context.action_value_evidence.push_back(
            CognitiveActionValueEvidence{action.name, estimate});
    }

    const auto self_state = brain_.self_state_model().snapshot();
    const double goal_priority = std::clamp(selected->priority, 0.0, 1.0);
    const double goal_progress = std::clamp(selected->progress, 0.0, 1.0);
    const double threat = std::clamp(brain_.threat().score, 0.0, 1.0);
    // Preserve the established self-state uncertainty calibration while
    // allowing model and reasoning support to temper its effect on planning.
    const double uncertainty = std::clamp(
        self_state.uncertainty * (1.0 - result.context.prediction_confidence),
        0.0, 1.0);
    const double deadline_pressure = std::clamp(
        std::max(input.deadline_pressure, result.context.strategy.planning.deadline_pressure),
        0.0, 1.0);

    const PlanningContext planning_context{
        goal_priority,
        goal_progress,
        threat,
        uncertainty,
        input.resource_budget,
        deadline_pressure,
        result.context.prediction_confidence,
    };
    result.context.plan = brain_.plan(candidate_actions, input.planning_horizon,
                                      planning_context);
    if (result.context.plan.steps.empty()) {
        result.status = CognitiveCycleStatus::no_action;
        result.context.reflection = brain_.reflect();
        return result;
    }

    std::vector<CandidateAction> planned_actions;
    planned_actions.reserve(result.context.plan.steps.size());
    for (const auto& step : result.context.plan.steps) {
        planned_actions.push_back(step.action);
    }

    result.context.decision_context = DecisionContext{
        goal_priority,
        goal_progress,
        result.context.plan.expected_value,
        result.context.plan.risk,
        input.resource_budget,
        uncertainty,
        threat,
        deadline_pressure,
        result.context.prediction_confidence,
    };

    result.context.decisions = brain_.decision_engine().decide(
        planned_actions, result.context.decision_context);
    if (result.context.decisions.empty()) {
        result.status = CognitiveCycleStatus::no_action;
        result.context.reflection = brain_.reflect();
        return result;
    }

    // Action assessment is the final cognitive gate before an external action layer.
    // It evaluates the selected decisions against explicit execution constraints but
    // does not authorize or execute anything; authorization remains outside the cycle.
    result.context.action_assessments = brain_.action_model().assess(
        result.context.decisions, input.action_constraints);

    result.context.reflection = brain_.reflect();
    result.status = CognitiveCycleStatus::completed;
    return result;
}

double CognitiveCycle::learn_from_outcome(const Evidence& evidence) const {
    return brain_.learn(evidence);
}

bool CognitiveCycle::resolve_prediction(const std::string& key, const Scalar& actual) const {
    return brain_.resolve_prediction(key, actual);
}

CognitiveFeedbackResult CognitiveCycle::process_outcome(
    const std::optional<std::string>& prediction_key,
    const Scalar& actual,
    const std::optional<Evidence>& evidence,
    double fitness) const {
    CognitiveFeedbackResult result;
    if (prediction_key.has_value() && !prediction_key->empty()) {
        const auto before = brain_.snapshot().predictions;
        const auto found = std::find_if(before.begin(), before.end(), [&](const Prediction& prediction) {
            return prediction.key == *prediction_key && !prediction.resolved;
        });
        if (found != before.end()) {
            result.prediction_correct = scalar_equivalent(found->predicted, actual);
            result.learning = brain_.learn_from_prediction(*prediction_key, actual, fitness);
            const auto after = brain_.snapshot().predictions;
            result.prediction_resolved = std::any_of(
                after.begin(), after.end(), [&](const Prediction& prediction) {
                    return prediction.key == *prediction_key && prediction.resolved;
                });
        }
    }
    if (evidence.has_value()) {
        result.learned_reliability = learn_from_outcome(*evidence);
    }
    result.reflection = brain_.reflect();
    return result;
}

} // namespace jarvis::core
