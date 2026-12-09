#include "jarvis/core/cognitive_cycle.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <string>

using namespace jarvis::core;

namespace {

CognitiveCycleInput input_for(Event observation, const std::string& goal_id) {
    CognitiveCycleInput input;
    input.observation = std::move(observation);
    input.goal_id = goal_id;
    input.planning_horizon = 2;
    input.memory_limit = 16;
    input.reasoning_steps = 8;
    input.resource_budget = 10.0;
    input.candidate_actions = {
        CandidateAction{"conservative", 0.65, 0.25, 0.0, 1.0, 0.0, 0.0, 0.0,
                        DecisionOutcome::act, {}},
        CandidateAction{"efficient", 0.40, 0.75, 0.0, 0.1, 0.0, 0.0, 0.0,
                        DecisionOutcome::act, {}},
    };
    return input;
}

Event state(double temperature, bool fan) {
    return Event{0, 0, "environment", "observation",
                 {{"temperature", temperature}, {"fan", fan}, {"urgency", 1.0}}};
}

const Decision& selected(const CognitiveCycleResult& result) {
    assert(result.status == CognitiveCycleStatus::completed);
    assert(!result.context.decisions.empty());
    return result.context.decisions.front();
}

} // namespace

int main() {
    const auto root = std::filesystem::temp_directory_path() /
                      "jarvis_experience_to_behavior_suite";
    std::error_code ec;
    std::filesystem::remove_all(root, ec);
    std::filesystem::create_directories(root, ec);
    const auto journal = root / "continuity.bin";
    const std::string goal_id = "maintain-environment";

    double initial_prediction_confidence = 0.0;
    std::string initial_action;
    std::uint64_t initial_prediction_sequence = 0;
    std::string learned_prediction_key;
    std::string learned_prediction_learning_key;
    double learned_prediction_reliability = 1.0;

    {
        Brain brain(journal);
        Goal goal;
        goal.id = goal_id;
        goal.description = "Maintain the environment using observed system behavior";
        goal.priority = 0.1;
        assert(brain.create_goal(goal));
        assert(brain.activate_goal(goal_id));

        // Initial experience: at temperature 30, the fan was on.
        assert(brain.observe(state(0.2, false)).event.sequence != 0);
        assert(brain.observe(state(0.3, true)).event.sequence != 0);

        CognitiveCycle cycle(brain);
        const auto first = cycle.run(input_for(state(30.0, true), goal_id));
        const auto& first_decision = selected(first);
        initial_prediction_confidence = first.context.prediction_confidence;
        initial_action = first_decision.action.name;

        assert(!first.context.memories.empty());
        assert(!first.context.beliefs.empty());
        assert(!first.context.causal_links.empty());
        assert(!first.context.predictions.empty());
        assert(initial_prediction_confidence > 0.0);
        assert(initial_action == "conservative");

        // The cycle must route prediction error into the learning loop, not only
        // mark a prediction as resolved.
        const auto temperature_prediction = std::find_if(
            first.context.predictions.begin(), first.context.predictions.end(),
            [](const Prediction& prediction) {
                return prediction.key.ends_with(".temperature");
            });
        assert(temperature_prediction != first.context.predictions.end());
        initial_prediction_sequence = temperature_prediction->created_sequence;
        learned_prediction_key = temperature_prediction->key;
        learned_prediction_learning_key = temperature_prediction->learning_key;
        assert(!learned_prediction_learning_key.empty());
        assert(learned_prediction_learning_key != learned_prediction_key);

        const auto feedback = cycle.process_outcome(
            temperature_prediction->key, Scalar{0.35}, std::nullopt, 0.7);
        assert(feedback.prediction_resolved);
        assert(!feedback.prediction_correct);
        assert(feedback.learning.adaptation.observations == 1);
        assert(feedback.learning.adaptation.mean_error > 0.0);
        const auto* live_metric = brain.learning_metric(learned_prediction_learning_key);
        assert(live_metric != nullptr);
        assert(live_metric->observations == 1);
        learned_prediction_reliability =
            brain.prediction_reliability(learned_prediction_learning_key);
        assert(learned_prediction_reliability < 1.0);

        // Execute the selected action through the existing authorization/execution
        // boundary and record its verified outcome.
        const auto assessment = first.context.action_assessments.front();
        assert(assessment.action.name == initial_action);
        assert(assessment.permitted);
        const auto causal_links_before_execution = brain.causal_links().size();
        const auto associations_before_execution = brain.associations().size();
        const auto executed = brain.execute_action(
            assessment,
            [](const CandidateAction&) { return true; },
            [](const CandidateAction&) { return true; });
        assert(executed.status == ActionExecutionStatus::verified);
        assert(brain.causal_links().size() == causal_links_before_execution);
        assert(brain.associations().size() == associations_before_execution);
        assert(executed.verified);

        // Prediction IDs are cycle-scoped, but feedback must transfer to a later
        // prediction of the same semantic variable without requiring new evidence.
        const auto feedback_adjusted = cycle.run(input_for(state(30.0, true), goal_id));
        assert(feedback_adjusted.context.prediction_confidence < initial_prediction_confidence);
        assert(selected(feedback_adjusted).action.name == "conservative");
        const auto adjusted_temperature_prediction = std::find_if(
            feedback_adjusted.context.predictions.begin(), feedback_adjusted.context.predictions.end(),
            [&](const Prediction& prediction) { return prediction.learning_key == learned_prediction_learning_key; });
        assert(adjusted_temperature_prediction != feedback_adjusted.context.predictions.end());
        assert(adjusted_temperature_prediction->confidence < temperature_prediction->confidence);
        const auto initial_efficient = std::find_if(
            first.context.decisions.begin(), first.context.decisions.end(),
            [](const Decision& decision) { return decision.action.name == "efficient"; });
        const auto feedback_efficient = std::find_if(
            feedback_adjusted.context.decisions.begin(), feedback_adjusted.context.decisions.end(),
            [](const Decision& decision) { return decision.action.name == "efficient"; });
        assert(initial_efficient != first.context.decisions.end());
        assert(feedback_efficient != feedback_adjusted.context.decisions.end());
        assert(feedback_efficient->score < initial_efficient->score);

        // New experience repeatedly contradicts the original temperature->fan
        // association. Causal confidence must strengthen from the observed
        // transitions rather than from a hard-coded outcome mapping.
        for (int i = 0; i < 16; ++i) {
            assert(brain.observe(state(0.4, true)).event.sequence != 0);
            assert(brain.observe(state(30.0, false)).event.sequence != 0);
        }
        const auto world_links = brain.causal_links();
        assert(std::none_of(world_links.begin(), world_links.end(), [](const CausalLink& link) {
            return link.effect.starts_with("action.conservative=") ||
                   link.effect.starts_with("action.efficient=");
        }));

        const auto learned = cycle.run(input_for(state(30.0, false), goal_id));
        std::cerr << "DEBUG prediction_confidence=" << learned.context.prediction_confidence
                  << " initial=" << initial_prediction_confidence
                  << " reasoning_confidence=" << learned.context.reasoning.confidence
                  << " episodic_conflict=" << learned.context.reasoning.episodic_conflict
                  << " support=" << learned.context.reasoning.episodic_support << "\\n";
        for (const auto& decision : learned.context.decisions) {
            std::cerr << "DEBUG decision=" << decision.action.name
                      << " score=" << decision.score << "\\n";
        }
        for (const auto& prediction : learned.context.predictions) {
            std::cerr << "DEBUG prediction=" << prediction.key
                      << " confidence=" << prediction.confidence << "\\n";
        }
        assert(learned.context.prediction_confidence > initial_prediction_confidence);
        assert(selected(learned).action.name == "efficient");
        assert(selected(learned).action.name != initial_action);
        assert(learned.context.prediction_confidence > 0.80);
        const auto learned_assessment = learned.context.action_assessments.front();
        assert(learned_assessment.action.name == "efficient");
        assert(learned_assessment.permitted);
        const auto learned_execution = brain.execute_action(
            learned_assessment,
            [](const CandidateAction&) { return true; },
            [](const CandidateAction&) { return true; });
        assert(learned_execution.status == ActionExecutionStatus::verified);

        const auto history = brain.memory().all();
        assert(std::any_of(history.begin(), history.end(), [](const Event& event) {
            return event.kind == "prediction_outcome";
        }));
        assert(std::any_of(history.begin(), history.end(), [](const Event& event) {
            return event.kind == "learning";
        }));
        assert(brain.memory().by_kind("learning").size() >= 2);
        assert(std::any_of(history.begin(), history.end(), [](const Event& event) {
            return event.kind == "learning" && event.data.contains("action.efficient");
        }));
    }

    // A fresh Brain must reconstruct the learned causal model and make the same
    // changed decision from the persisted experience journal.
    {
        Brain restored(journal);
        assert(restored.memory().size() > 20);
        assert(restored.memory().by_kind("prediction_outcome").size() >= 1);
        assert(restored.memory().by_kind("observation").size() >= 30);
        assert(restored.memory().by_kind("learning").size() >= 2);
        const auto* restored_metric = restored.learning_metric(learned_prediction_learning_key);
        assert(restored_metric != nullptr);
        assert(restored_metric->observations == 1);
        assert(restored_metric->mean_error > 0.0);
        assert(std::abs(restored.prediction_reliability(learned_prediction_learning_key) -
                        learned_prediction_reliability) < 1e-9);

        CognitiveCycle cycle(restored);
        const auto after_restart = cycle.run(input_for(state(30.0, false), goal_id));
        assert(after_restart.context.prediction_confidence > initial_prediction_confidence);
        assert(selected(after_restart).action.name == "efficient");
        assert(selected(after_restart).action.name != initial_action);
        assert(restored.memory().next_sequence() > initial_prediction_sequence);
    }

    // Categorical feedback has no numeric adaptation metric, but its fitness
    // must still be applied consistently before and after journal replay.
    const auto categorical_journal = root / "categorical.bin";
    {
        Brain brain(categorical_journal);
        brain.register_evolution_parameter("categorical.prediction", 0.25);
        brain.predict("categorical.prediction", Scalar{std::string("open")}, 0.9);
        const auto first_feedback = brain.learn_from_prediction(
            "categorical.prediction", Scalar{std::string("closed")}, 0.6);
        assert(first_feedback.proposals.empty());
        brain.predict("categorical.prediction", Scalar{std::string("open")}, 0.9);
        const auto second_feedback = brain.learn_from_prediction(
            "categorical.prediction", Scalar{std::string("closed")}, 0.6);
        assert(!second_feedback.proposals.empty());
        const auto* parameter = brain.evolution_parameter("categorical.prediction");
        assert(parameter != nullptr);
        assert(parameter->observations == 2);
        assert(std::abs(parameter->fitness - 0.6) < 1e-9);
        assert(brain.learning_metric("categorical.prediction") == nullptr);
    }
    {
        Brain restored(categorical_journal);
        const auto* parameter = restored.evolution_parameter("categorical.prediction");
        assert(parameter != nullptr);
        assert(parameter->observations == 2);
        assert(std::abs(parameter->fitness - 0.6) < 1e-9);
        assert(!restored.evolution_options().empty());
        assert(restored.learning_metric("categorical.prediction") == nullptr);
    }

    // Integer Scalars are numeric feedback too. Their adaptive metric must
    // update live and reconstruct identically from the journal.
    const auto integer_journal = root / "integer.bin";
    {
        Brain brain(integer_journal);
        CognitiveCycle cycle(brain);
        brain.predict("integer.prediction", Scalar{std::int64_t{0}}, 0.9);
        const auto feedback = cycle.process_outcome(
            std::string{"integer.prediction"}, Scalar{1.0}, std::nullopt, 0.4);
        assert(feedback.prediction_resolved);
        assert(!feedback.prediction_correct);
        assert(feedback.learning.adaptation.observations == 1);
        assert(std::abs(feedback.learning.adaptation.mean_error - 1.0) < 1e-9);

        brain.predict("mixed.equal", Scalar{std::int64_t{1}}, 0.9);
        const auto equal_feedback = cycle.process_outcome(
            std::string{"mixed.equal"}, Scalar{1.0}, std::nullopt, 0.4);
        assert(equal_feedback.prediction_resolved);
        assert(equal_feedback.prediction_correct);
        assert(equal_feedback.learning.adaptation.observations == 1);
        assert(std::abs(equal_feedback.learning.adaptation.mean_error) < 1e-9);

        brain.predict("direct.resolve", Scalar{std::int64_t{7}}, 0.9);
        assert(brain.resolve_prediction("direct.resolve", Scalar{7.0}));
        const auto* metric = brain.learning_metric("integer.prediction");
        assert(metric != nullptr);
        assert(metric->observations == 1);
        assert(std::abs(metric->estimate - 1.0) < 1e-9);
        const auto* mixed_metric = brain.learning_metric("mixed.equal");
        assert(mixed_metric != nullptr);
        assert(mixed_metric->observations == 1);
        assert(std::abs(mixed_metric->mean_error) < 1e-9);
        const auto* direct_metric = brain.learning_metric("direct.resolve");
        assert(direct_metric != nullptr);
        assert(direct_metric->observations == 1);
        assert(std::abs(direct_metric->mean_error) < 1e-9);
    }
    {
        Brain restored(integer_journal);
        const auto* metric = restored.learning_metric("integer.prediction");
        assert(metric != nullptr);
        assert(metric->observations == 1);
        assert(std::abs(metric->mean_error - 1.0) < 1e-9);
        assert(std::abs(metric->estimate - 1.0) < 1e-9);
        const auto* mixed_metric = restored.learning_metric("mixed.equal");
        assert(mixed_metric != nullptr);
        assert(mixed_metric->observations == 1);
        assert(std::abs(mixed_metric->mean_error) < 1e-9);
        const auto* direct_metric = restored.learning_metric("direct.resolve");
        assert(direct_metric != nullptr);
        assert(direct_metric->observations == 1);
        assert(std::abs(direct_metric->mean_error) < 1e-9);
    }

    // Ambiguous causal outcomes must lower the confidence actually passed
    // into planning; averaging only the surviving predictions would erase that
    // uncertainty penalty.
    const auto ambiguous_journal = root / "ambiguous.bin";
    {
        Brain brain(ambiguous_journal);
        Goal goal;
        goal.id = goal_id;
        goal.description = "Choose actions under uncertain environmental dynamics";
        goal.priority = 0.2;
        assert(brain.create_goal(goal));
        assert(brain.activate_goal(goal_id));
        const auto observe_state = [&](double temperature, bool fan) {
            return brain.observe(Event{0, 0, "environment", "observation",
                {{"temperature", temperature}, {"fan", fan}, {"urgency", 1.0}}});
        };
        assert(observe_state(20.0, false).event.sequence != 0);
        assert(observe_state(30.0, true).event.sequence != 0);
        assert(observe_state(20.0, true).event.sequence != 0);
        assert(observe_state(30.0, false).event.sequence != 0);
        assert(observe_state(20.0, false).event.sequence != 0);
        assert(observe_state(30.0, true).event.sequence != 0);
        assert(observe_state(20.0, true).event.sequence != 0);
        assert(observe_state(30.0, false).event.sequence != 0);

        CognitiveCycle cycle(brain);
        const auto result = cycle.run(input_for(state(30.0, false), goal_id));
        assert(result.status == CognitiveCycleStatus::completed);
        const auto model_confidence = brain.simulate(brain.beliefs(), 2).confidence;
        assert(std::abs(result.context.prediction_confidence - model_confidence) < 1e-9);
        assert(std::none_of(result.context.predictions.begin(), result.context.predictions.end(),
            [](const Prediction& prediction) { return prediction.key.ends_with(".fan"); }));
    }

    std::filesystem::remove_all(root, ec);
    return 0;
}
