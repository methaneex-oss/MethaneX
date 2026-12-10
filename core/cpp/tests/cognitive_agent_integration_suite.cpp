#include "jarvis/core/cognitive_agent.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

using namespace jarvis::core;

namespace {

struct EnvironmentState {
    bool fan_on{true};
    double temperature{30.0};
    bool finished{false};
    bool trained{false};
};

struct EmptyRepresentationProvider final : PerceptionProvider {
    bool supports(const PerceptionInput& input) const noexcept override {
        return input.source == "empty-sensor";
    }

    PerceptualRepresentation perceive(const PerceptionInput&,
                                       const PerceptionContext& context) const override {
        PerceptualRepresentation representation;
        representation.sequence = context.sequence;
        representation.modality = Modality::sensor;
        representation.confidence = 0.0;
        return representation;
    }
};

struct SemanticTemperatureProvider final : PerceptionProvider {
    explicit SemanticTemperatureProvider(double interpretation) : interpretation_(interpretation) {}

    bool supports(const PerceptionInput& input) const noexcept override {
        return input.source == "semantic-sensor";
    }

    PerceptualRepresentation perceive(const PerceptionInput& input,
                                       const PerceptionContext& context) const override {
        PerceptualRepresentation representation;
        representation.sequence = context.sequence;
        representation.modality = Modality::sensor;
        representation.confidence = 0.93;

        SemanticNode temperature;
        temperature.id = "temperature-reading";
        temperature.kind = RepresentationKind::attribute;
        temperature.label = "temperature";
        temperature.attributes.emplace("value", interpretation_);
        temperature.confidence = 0.91;
        temperature.evidence.push_back(
            EvidenceSpan{input.source, context.sequence, 0.91});

        SemanticNode room;
        room.id = "room-1";
        room.kind = RepresentationKind::entity;
        room.label = "room";
        room.attributes.emplace("name", std::string("laboratory"));
        room.confidence = 0.9;
        room.evidence.push_back(EvidenceSpan{input.source, context.sequence, 0.9});

        SemanticNode sensor;
        sensor.id = "sensor-1";
        sensor.kind = RepresentationKind::entity;
        sensor.label = "sensor";
        sensor.attributes.emplace("type", std::string("temperature"));
        sensor.confidence = 0.9;
        sensor.evidence.push_back(EvidenceSpan{input.source, context.sequence, 0.9});

        representation.nodes = {temperature, room, sensor};
        representation.relations.push_back(SemanticRelation{
            "room-contains-sensor", "room-1", "contains", "sensor-1", 0.88,
            {EvidenceSpan{input.source, context.sequence, 0.88}}});
        return representation;
    }

private:
    double interpretation_;
};


Event observation(const EnvironmentState& state) {
    return Event{0, 0, "test_environment", "observation",
                 {{"temperature", state.temperature}, {"fan", state.fan_on}}};
}

CandidateAction action(std::string name, double utility) {
    return CandidateAction{std::move(name), utility, utility, 0.0, 1.0, 0.0,
                           0.0, 0.0, DecisionOutcome::act, {}};
}

std::vector<char> read_bytes(const std::filesystem::path& path, bool required = false) {
    std::error_code error;
    const bool exists = std::filesystem::exists(path, error);
    assert(!error);
    if (!exists) {
        assert(!required);
        return {};
    }
    const auto expected_size = std::filesystem::file_size(path, error);
    assert(!error);
    std::ifstream input(path, std::ios::binary);
    assert(input.is_open());
    std::vector<char> bytes{std::istreambuf_iterator<char>(input),
                            std::istreambuf_iterator<char>()};
    assert(!input.bad());
    assert(bytes.size() == expected_size);
    return bytes;
}

bool same_snapshot(BrainSnapshot left, BrainSnapshot right) {
    const auto& a = left.state;
    const auto& b = right.state;
    if (a.cycle != b.cycle || a.events_seen != b.events_seen ||
        a.novelty != b.novelty || a.attention != b.attention || a.threat != b.threat) return false;

    const auto& sa = left.self_state;
    const auto& sb = right.self_state;
    // revision and cycle count setter/synchronization invocations, not durable
    // cognitive state; reconstruction intentionally coalesces them into one sync.
    if (sa.events_seen != sb.events_seen || sa.activity != sb.activity ||
        !(sa.health == sb.health) || sa.workload != sb.workload ||
        sa.uncertainty != sb.uncertainty || sa.active_goals != sb.active_goals ||
        sa.resource_pressure != sb.resource_pressure) return false;

    const auto by_key = [](const auto& x, const auto& y) { return x.key < y.key; };
    std::sort(left.beliefs.begin(), left.beliefs.end(), by_key);
    std::sort(right.beliefs.begin(), right.beliefs.end(), by_key);
    if (left.beliefs.size() != right.beliefs.size()) return false;
    for (std::size_t i = 0; i < left.beliefs.size(); ++i) {
        const auto& x = left.beliefs[i];
        const auto& y = right.beliefs[i];
        if (x.key != y.key || x.value != y.value || x.confidence != y.confidence ||
            x.observations != y.observations || x.updated_sequence != y.updated_sequence) return false;
    }

    const auto by_prediction_key = [](const Prediction& x, const Prediction& y) {
        return x.key < y.key;
    };
    std::sort(left.predictions.begin(), left.predictions.end(), by_prediction_key);
    std::sort(right.predictions.begin(), right.predictions.end(), by_prediction_key);
    if (left.predictions.size() != right.predictions.size()) return false;
    for (std::size_t i = 0; i < left.predictions.size(); ++i) {
        const auto& x = left.predictions[i];
        const auto& y = right.predictions[i];
        if (x.key != y.key || x.predicted != y.predicted ||
            x.confidence != y.confidence || x.created_sequence != y.created_sequence ||
            x.resolved != y.resolved || x.error != y.error ||
            x.learning_key != y.learning_key) return false;
    }

    const auto by_causal_key = [](const CausalLink& x, const CausalLink& y) {
        return x.cause != y.cause ? x.cause < y.cause : x.effect < y.effect;
    };
    std::sort(left.causal_links.begin(), left.causal_links.end(), by_causal_key);
    std::sort(right.causal_links.begin(), right.causal_links.end(), by_causal_key);
    if (left.causal_links.size() != right.causal_links.size()) return false;
    for (std::size_t i = 0; i < left.causal_links.size(); ++i) {
        const auto& x = left.causal_links[i];
        const auto& y = right.causal_links[i];
        if (x.cause != y.cause || x.effect != y.effect || x.strength != y.strength ||
            x.observations != y.observations || x.contradictions != y.contradictions) return false;
    }

    const auto by_goal_id = [](const Goal& x, const Goal& y) { return x.id < y.id; };
    std::sort(left.goals.begin(), left.goals.end(), by_goal_id);
    std::sort(right.goals.begin(), right.goals.end(), by_goal_id);
    if (left.goals.size() != right.goals.size()) return false;
    for (std::size_t i = 0; i < left.goals.size(); ++i) {
        const auto& x = left.goals[i];
        const auto& y = right.goals[i];
        if (x.id != y.id || x.description != y.description || x.priority != y.priority ||
            x.progress != y.progress || x.created_cycle != y.created_cycle ||
            x.deadline_cycle != y.deadline_cycle || x.status != y.status ||
            x.prerequisites != y.prerequisites || x.subgoals != y.subgoals) return false;
    }
    return true;
}

bool same_events(const std::vector<Event>& left, const std::vector<Event>& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) {
        const auto& x = left[i];
        const auto& y = right[i];
        if (x.sequence != y.sequence || x.timestamp_ns != y.timestamp_ns ||
            x.source != y.source || x.kind != y.kind || x.data != y.data) return false;
    }
    return true;
}

bool same_attention_signal(const AttentionSignal& left, const AttentionSignal& right) {
    return left.key == right.key && left.salience == right.salience &&
           left.novelty == right.novelty && left.uncertainty == right.uncertainty &&
           left.urgency == right.urgency;
}

} // namespace

int main() {
    const auto journal = std::filesystem::temp_directory_path() /
                         "jarvis_closed_loop_agent_suite.bin";
    std::error_code ec;
    std::filesystem::remove(journal, ec);
    std::filesystem::remove(std::filesystem::path(journal.string() + ".meta"), ec);

    Brain brain(journal);
    Goal goal;
    goal.id = "maintain-environment";
    goal.description = "Maintain the environment using verified actions";
    goal.priority = 0.8;
    assert(brain.create_goal(goal));
    assert(brain.activate_goal(goal.id));

    // Seed an association through observed state transitions, not a rule in the
    // agent: the same temperature has previously co-occurred with fan states.
    const auto first_observation = brain.observe(Event{
        0, 1, "sensor", "observation",
        {{"temperature", 20.0}, {"fan", false}}});
    assert(first_observation.event.sequence != 0);
    assert(first_observation.novelty == 1.0);
    assert(brain.observe(Event{0, 2, "sensor", "observation",
                               {{"temperature", 30.0}, {"fan", true}}}).event.sequence != 0);
    assert(!brain.causal_links().empty());
    const auto attention_before = brain.attention_policy();

    EnvironmentState environment;
    std::size_t reset_count = 0;
    CognitiveEnvironment adapter;
    adapter.reset = [&] {
        environment.fan_on = true;
        environment.temperature = 30.0;
        environment.finished = false;
        environment.trained = reset_count > 0;
        ++reset_count;
    };
    adapter.observe = [&] { return observation(environment); };
    adapter.available_actions = [&] {
        return std::vector<CandidateAction>{
            action("turn_off_fan", environment.trained ? 0.0 : 2.0),
            action("leave_fan_on", 0.1)};
    };
    adapter.execute = [&](const CandidateAction& selected) {
        if (selected.name == "turn_off_fan") { environment.fan_on = false; environment.temperature = 35.0; environment.finished = true; }
        else if (selected.name != "leave_fan_on") return false;
        return true;
    };
    adapter.verify = [&](const CandidateAction& selected) {
        return selected.name == "turn_off_fan" ? !environment.fan_on
             : selected.name == "leave_fan_on" && environment.fan_on;
    };
    adapter.reward = [](const Event&, const ActionExecutionResult& execution,
                        const Event& after) {
        const auto fan = after.data.find("fan");
        return execution.verified && fan != after.data.end() &&
                       std::get_if<bool>(&fan->second) != nullptr &&
                       !std::get<bool>(fan->second)
            ? 1.0 : -1.0;
    };
    adapter.terminal = [&] { return environment.finished; };

    CognitiveAgentConfig config;
    config.goal_id = goal.id;
    config.planning_horizon = 2;
    config.resource_budget = 10.0;
    CognitiveAgent agent(brain, std::move(adapter), config);

    // The environment marks the episode complete after the selected action is
    // executed and verified. The agent itself obtains the post-action state,
    // resolves predictions against it, and persists feedback.
    auto training = agent.train(2, 4);
    assert(training.error.empty());
    assert(training.completed_episodes == 2);
    assert(training.failed_episodes == 0);
    assert(training.episodes.size() == 2);
    assert(std::abs(training.mean_reward - 1.0) < 1e-9);
    assert(std::abs(training.best_reward - 1.0) < 1e-9);

    const auto& episode = training.episodes.front();
    assert(episode.steps.size() == 1);
    assert(episode.terminal);
    assert(!episode.step_limit_reached);

    const auto& step = episode.steps.front();
    assert(step.cognition.status == CognitiveCycleStatus::completed);
    assert(!step.cognition.context.memories.empty());
    assert(!step.cognition.context.beliefs.empty());
    assert(!step.cognition.context.causal_links.empty());
    assert(!step.cognition.context.predictions.empty());
    assert(step.execution.has_value());
    assert(step.execution->authorized);
    assert(step.execution->executed);
    assert(step.execution->verified);
    assert(step.execution->action.name == "turn_off_fan");
    assert(step.next_observation.has_value());
    assert(!environment.fan_on);
    assert(step.reward == 1.0);
    assert(episode.total_reward == 1.0);
    assert(step.feedback.size() >= 2);
    assert(step.attention_updated);
    assert(step.action_outcome_updated);
    assert(std::abs(brain.action_outcome_bias("turn_off_fan") - 1.0) < 1e-9);
    assert(step.cognition.context.attention.salience > 0.0);
    assert(step.cognition.context.strategy.planning.deadline_pressure >=
           step.cognition.context.attention.salience);

    // The numeric prediction is resolved in its native temperature scale; it
    // must not be clipped to [0,1] before adaptation.
    const auto* temperature_metric = brain.learning_metric("temperature");
    assert(temperature_metric != nullptr);
    assert(temperature_metric->observations >= 1);
    assert(std::abs(temperature_metric->estimate - 35.0) < 1e-9);
    assert(std::abs(temperature_metric->mean_error - (5.0 / 35.0)) < 1e-9);

    const auto outcomes = brain.memory().by_kind("prediction_outcome");
    assert(!outcomes.empty());
    const auto action_evidence = brain.memory().by_kind("learning");
    assert(!action_evidence.empty());
    const auto attention_feedback = brain.memory().by_kind("attention_feedback");
    assert(attention_feedback.size() == 2);
    const auto attention_after = brain.attention_policy();
    assert(attention_after.uncertainty_weight > attention_before.uncertainty_weight);

    // The second episode uses lower environment utility for the learned action.
    // It remains selected because the first verified reward changed its value.
    assert(training.episodes[1].steps.size() == 1);
    assert(training.episodes[1].steps.front().execution.has_value());
    assert(training.episodes[1].steps.front().execution->action.name == "turn_off_fan");

    const auto action_outcomes = brain.memory().by_kind("action_outcome");
    assert(action_outcomes.size() == 2);

    // End-to-end behavioural transfer: the agent first chooses alpha from
    // environment utility, receives a measured negative outcome and prediction
    // error, then changes to beta after feedback. A fresh Brain after restart
    // must preserve learning and transfer it to a held-out context.
    const auto transfer_root = std::filesystem::temp_directory_path() /
                               "jarvis_agent_closed_loop_transfer";
    std::filesystem::remove_all(transfer_root, ec);
    std::filesystem::create_directories(transfer_root, ec);
    const auto transfer_journal = transfer_root / "trained.bin";
    const auto baseline_journal = transfer_root / "baseline.bin";
    const auto make_transfer_goal = [](Brain& target) {
        Goal transfer_goal;
        transfer_goal.id = "closed-loop-transfer-goal";
        transfer_goal.description = "Select actions using measured environmental outcomes";
        transfer_goal.priority = 0.8;
        assert(target.create_goal(transfer_goal));
        assert(target.activate_goal(transfer_goal.id));
    };
    const auto held_out_context = Attributes{
        {"zone", std::string("north")},
        {"mode", std::string("eco")},
        {"switch", true},
        {"lighting", std::string("dim")}};
    const auto make_held_out_environment = [&]() {
        auto state = std::make_shared<std::pair<bool, std::string>>(false, std::string{});
        CognitiveEnvironment environment_adapter;
        environment_adapter.reset = [state] {
            state->first = false;
            state->second.clear();
        };
        environment_adapter.observe = [state, held_out_context] {
            Attributes observed = held_out_context;
            if (state->first) {
                observed.insert_or_assign("door", state->second == "beta");
            }
            return Event{0, 0, "held-out-environment", "observation", std::move(observed)};
        };
        environment_adapter.available_actions = [] {
            return std::vector<CandidateAction>{
                action("alpha", 0.2), action("beta", 0.1)};
        };
        environment_adapter.execute = [state](const CandidateAction& candidate) {
            state->second = candidate.name;
            state->first = true;
            return candidate.name == "alpha" || candidate.name == "beta";
        };
        environment_adapter.verify = [state](const CandidateAction& candidate) {
            return state->first && state->second == candidate.name;
        };
        environment_adapter.reward = [](const Event&, const ActionExecutionResult& execution,
                                         const Event&) {
            return execution.verified && execution.action.name == "beta" ? 1.0 : -1.0;
        };
        environment_adapter.terminal = [state] { return state->first; };
        return environment_adapter;
    };

    bool transfer_finished = false;
    std::string transfer_selected_action;
    double learned_prediction_reliability = 0.0;
    {
        Brain transfer_brain(transfer_journal);
        // Seed a causal transition: when switch becomes true, the Brain has
        // evidence that door becomes true. The action environment will later
        // provide measured post-action door state to resolve that prediction.
        transfer_brain.observe(Event{0, 1, "training-environment", "observation",
            {{"zone", std::string("north")}, {"mode", std::string("eco")},
             {"switch", false}, {"door", false}}});
        transfer_brain.observe(Event{0, 2, "training-environment", "observation",
            {{"zone", std::string("north")}, {"mode", std::string("eco")},
             {"switch", true}, {"door", true}}});
        assert(!transfer_brain.causal_links().empty());
        make_transfer_goal(transfer_brain);
        CognitiveEnvironment transfer_environment;
        transfer_environment.reset = [&] {
            transfer_finished = false;
            transfer_selected_action.clear();
        };
        transfer_environment.observe = [&] {
            Attributes observed{
                {"zone", std::string("north")},
                {"mode", std::string("eco")},
                {"switch", true}};
            if (transfer_finished) {
                observed.insert_or_assign("door", transfer_selected_action == "beta");
            }
            return Event{0, 0, "training-environment", "observation", std::move(observed)};
        };
        transfer_environment.available_actions = [] {
            // The initial environment utility ranking is held constant across
            // every episode; only measured experience can change the choice.
            return std::vector<CandidateAction>{
                action("alpha", 0.2), action("beta", 0.1)};
        };
        transfer_environment.execute = [&](const CandidateAction& candidate) {
            transfer_selected_action = candidate.name;
            transfer_finished = true;
            return candidate.name == "alpha" || candidate.name == "beta";
        };
        transfer_environment.verify = [&](const CandidateAction& candidate) {
            return transfer_finished && transfer_selected_action == candidate.name;
        };
        transfer_environment.reward = [](const Event&, const ActionExecutionResult& execution,
                                           const Event&) {
            return execution.verified && execution.action.name == "beta" ? 1.0 : -1.0;
        };
        transfer_environment.terminal = [&] { return transfer_finished; };

        CognitiveAgentConfig transfer_config;
        transfer_config.goal_id = "closed-loop-transfer-goal";
        transfer_config.resource_budget = 10.0;
        transfer_config.planning_horizon = 1;
        transfer_config.working_memory_window = 1;
        CognitiveAgent transfer_agent(
            transfer_brain, std::move(transfer_environment), transfer_config);
        const auto transfer_training = transfer_agent.train(3, 1);
        assert(transfer_training.error.empty());
        assert(transfer_training.completed_episodes == 3);
        assert(transfer_training.failed_episodes == 0);
        assert(transfer_training.episodes.size() == 3);
        assert(transfer_training.episodes[0].steps.front().execution->action.name == "alpha");
        assert(transfer_training.episodes[0].total_reward == -1.0);
        assert(transfer_training.episodes[1].steps.front().execution->action.name == "beta");
        assert(transfer_training.episodes[1].total_reward == 1.0);
        assert(transfer_training.episodes[2].steps.front().execution->action.name == "beta");
        assert(transfer_training.episodes[2].total_reward == 1.0);
        assert(std::any_of(
            transfer_training.episodes[0].steps.front().feedback.begin(),
            transfer_training.episodes[0].steps.front().feedback.end(),
            [](const CognitiveFeedbackResult& feedback) {
                return feedback.prediction_resolved && !feedback.prediction_correct;
            }));
        assert(std::any_of(
            transfer_training.episodes[1].steps.front().feedback.begin(),
            transfer_training.episodes[1].steps.front().feedback.end(),
            [](const CognitiveFeedbackResult& feedback) {
                return feedback.prediction_resolved && feedback.prediction_correct;
            }));
        learned_prediction_reliability =
            transfer_brain.prediction_reliability("door");
        assert(learned_prediction_reliability > 0.0 &&
               learned_prediction_reliability < 1.0);
        const auto prediction_history = transfer_brain.snapshot().predictions;
        assert(std::any_of(prediction_history.begin(), prediction_history.end(),
            [](const Prediction& prediction) {
                return prediction.learning_key == "door" && prediction.resolved &&
                       prediction.error > 0.0;
            }));
        assert(std::any_of(prediction_history.begin(), prediction_history.end(),
            [](const Prediction& prediction) {
                return prediction.learning_key == "door" && prediction.resolved &&
                       prediction.error == 0.0;
            }));
        assert(transfer_brain.action_value_estimate("beta", held_out_context).value >
               transfer_brain.action_value_estimate("alpha", held_out_context).value);
    }

    // An untrained baseline in the same held-out context follows the initial
    // utility ranking; it has no experience-derived reason to change to beta.
    {
        Brain baseline_brain(baseline_journal);
        make_transfer_goal(baseline_brain);
        CognitiveAgentConfig baseline_config;
        baseline_config.goal_id = "closed-loop-transfer-goal";
        baseline_config.resource_budget = 10.0;
        baseline_config.working_memory_window = 1;
        CognitiveEvaluationSession baseline_evaluation(
            baseline_brain, transfer_root / "baseline-evaluation.bin",
            make_held_out_environment(), baseline_config);
        assert(baseline_evaluation.ready());
        const auto baseline_result = baseline_evaluation.run(1, 1);
        assert(baseline_result.error.empty());
        assert(baseline_result.completed_episodes == 1);
        assert(baseline_result.episodes.front().steps.front().execution->action.name == "alpha");
        assert(baseline_result.mean_reward == -1.0);
    }

    // Reopen the trained journal before held-out evaluation: the improved
    // decision must come from replayed experience, not retained process memory.
    {
        Brain restored_transfer_brain(transfer_journal);
        const auto restored_alpha = restored_transfer_brain.action_value_estimate(
            "alpha", held_out_context);
        const auto restored_beta = restored_transfer_brain.action_value_estimate(
            "beta", held_out_context);
        assert(restored_beta.value > restored_alpha.value);
        assert(std::abs(
            restored_transfer_brain.prediction_reliability("door") -
            learned_prediction_reliability) < 1e-12);
        CognitiveAgentConfig evaluation_config;
        evaluation_config.goal_id = "closed-loop-transfer-goal";
        evaluation_config.resource_budget = 10.0;
        evaluation_config.working_memory_window = 1;
        const auto events_before_held_out = restored_transfer_brain.memory().size();
        CognitiveEvaluationSession held_out_evaluation(
            restored_transfer_brain, transfer_root / "trained-evaluation.bin",
            make_held_out_environment(), evaluation_config);
        assert(held_out_evaluation.ready());
        const auto held_out_result = held_out_evaluation.run(1, 1);
        assert(held_out_result.error.empty());
        assert(held_out_result.completed_episodes == 1);
        assert(held_out_result.failed_episodes == 0);
        assert(held_out_result.episodes.front().steps.front().execution->action.name == "beta");
        assert(held_out_result.mean_reward == 1.0);
        assert(restored_transfer_brain.memory().size() == events_before_held_out);
        assert(restored_transfer_brain.self_test().healthy());
    }
    std::filesystem::remove_all(transfer_root, ec);

    CognitiveEnvironment unmeasured_environment;
    CognitiveAgent unmeasured_agent(brain, std::move(unmeasured_environment), config);
    const auto unmeasured_training = unmeasured_agent.train(1, 1);
    assert(unmeasured_training.completed_episodes == 0);
    assert(unmeasured_training.failed_episodes == 0);
    assert(unmeasured_training.error == "training_requires_measured_environment_reward");

    const auto idempotency_observation = brain.observe(Event{
        0, 0, "sensor", "observation", {{"temperature", 40.0}, {"fan", false}}});
    assert(idempotency_observation.event.sequence != 0);
    assert(brain.feedback_attention(idempotency_observation.event.sequence, 0.25));
    assert(!brain.feedback_attention(idempotency_observation.event.sequence, 0.25));


    // Context-conditioned values separate the same action's measured outcomes
    // across distinct observed states rather than applying one global reward bias.
    const Attributes warm_context{{"temperature", 30.0}, {"fan", true}};
    const Attributes cold_context{{"temperature", 18.0}, {"fan", false}};
    assert(brain.record_action_outcome("turn_off_fan", -1.0, cold_context));
    const auto warm_value = brain.action_value_estimate("turn_off_fan", warm_context);
    const auto cold_value = brain.action_value_estimate("turn_off_fan", cold_context);
    assert(warm_value.observations >= 2);
    assert(cold_value.observations >= 1);
    assert(warm_value.confidence > 0.0);
    assert(cold_value.confidence > 0.0);
    assert(warm_value.value > cold_value.value);
    const auto unseen_value = brain.action_value_estimate(
        "turn_off_fan", Attributes{{"unrelated_feature", std::string("unknown")}});
    assert(unseen_value.value == 0.0);
    assert(unseen_value.confidence == 0.0);


    // The learned contextual estimate participates in the real CognitiveCycle
    // ranking path: identical candidate actions can rank differently by state.
    CognitiveCycle contextual_cycle(brain);
    const auto preferred_action = [&](const Attributes& context) {
        CognitiveCycleInput input;
        input.observation = Event{0, 0, "contextual-evaluation", "observation", context};
        input.goal_id = goal.id;
        input.resource_budget = 10.0;
        input.candidate_actions = {
            CandidateAction{"turn_off_fan", 0.1, 0.0, 0.0, 1.0, 0.0,
                            0.0, 0.0, DecisionOutcome::act, {}},
            CandidateAction{"leave_fan_on", 0.0, 0.0, 0.0, 1.0, 0.0,
                            0.0, 0.0, DecisionOutcome::act, {}}};
        const auto ranked = contextual_cycle.run(input);
        assert(ranked.status == CognitiveCycleStatus::completed);
        assert(!ranked.context.decisions.empty());
        assert(ranked.context.action_value_evidence.size() == 2);
        assert(ranked.context.action_value_evidence.front().action == "turn_off_fan");
        assert(ranked.context.action_value_evidence.front().estimate.confidence > 0.0);
        return ranked.context.decisions.front().action.name;
    };
    assert(preferred_action(warm_context) == "turn_off_fan");
    assert(preferred_action(cold_context) == "leave_fan_on");

    // Evaluation must execute against an isolated checkpoint fork. Its
    // observations, predictions and measured reward must not append to or
    // reinforce the source training Brain.
    const auto evaluation_checkpoint = std::filesystem::temp_directory_path() /
                                       "jarvis_evaluation_isolation_checkpoint.bin";
    std::filesystem::remove(evaluation_checkpoint, ec);
    std::filesystem::remove(std::filesystem::path(evaluation_checkpoint.string() + ".meta"), ec);
    const auto training_events_before_evaluation = brain.memory().size();
    const auto training_cycle_before_evaluation = brain.state().cycle;
    const auto training_snapshot_before_evaluation = brain.snapshot();
    const auto training_memory_before_evaluation = brain.memory().all();
    const auto training_journal_before_evaluation = read_bytes(brain.memory().journal_path(), true);
    const auto training_metadata_before_evaluation = read_bytes(brain.memory().metadata_path());
    const auto training_action_value_before_evaluation =
        brain.action_value_estimate("turn_off_fan", warm_context);
    const auto training_attention_before_evaluation = brain.attention_policy();
    const auto training_attention_signal_before_evaluation = brain.attention();

    EnvironmentState held_out_environment;
    CognitiveEnvironment held_out_adapter;
    held_out_adapter.reset = [&] {
        held_out_environment.fan_on = true;
        held_out_environment.temperature = 30.0;
        held_out_environment.finished = false;
    };
    held_out_adapter.observe = [&] { return observation(held_out_environment); };
    held_out_adapter.available_actions = [] {
        return std::vector<CandidateAction>{action("held_out_action", 1.0)};
    };
    held_out_adapter.execute = [&](const CandidateAction& selected) {
        if (selected.name != "held_out_action") return false;
        held_out_environment.finished = true;
        return true;
    };
    held_out_adapter.verify = [](const CandidateAction& selected) {
        return selected.name == "held_out_action";
    };
    held_out_adapter.reward = [](const Event&, const ActionExecutionResult& execution,
                                 const Event&) {
        return execution.verified ? 0.5 : -0.5;
    };
    held_out_adapter.terminal = [&] { return held_out_environment.finished; };

    {
        CognitiveEvaluationSession evaluation(
            brain, evaluation_checkpoint, std::move(held_out_adapter), config);
        assert(evaluation.ready());
        const Brain* evaluation_checkpoint_brain = evaluation.evaluation_brain();
        assert(evaluation_checkpoint_brain != nullptr);
        assert(evaluation_checkpoint_brain->memory().size() ==
               training_events_before_evaluation);
        assert(evaluation_checkpoint_brain->state().cycle ==
               training_cycle_before_evaluation);
        const auto checkpoint_action_value =
            evaluation_checkpoint_brain->action_value_estimate("turn_off_fan", warm_context);
        assert(checkpoint_action_value.observations ==
               training_action_value_before_evaluation.observations);
        assert(std::abs(checkpoint_action_value.value -
                        training_action_value_before_evaluation.value) < 1e-12);
        const auto checkpoint_snapshot_before = evaluation_checkpoint_brain->snapshot();
        const auto checkpoint_memory_before = evaluation_checkpoint_brain->memory().all();
        const auto checkpoint_journal_before =
            read_bytes(evaluation_checkpoint_brain->memory().journal_path(), true);
        const auto checkpoint_metadata_before =
            read_bytes(evaluation_checkpoint_brain->memory().metadata_path());
        // The fork must reconstruct the same public cognitive snapshot and
        // exact durable journal as its training source before evaluation starts.
        assert(same_snapshot(training_snapshot_before_evaluation, checkpoint_snapshot_before));
        assert(same_events(training_memory_before_evaluation, checkpoint_memory_before));
        assert(training_journal_before_evaluation == checkpoint_journal_before);
        assert(training_metadata_before_evaluation == checkpoint_metadata_before);
        const auto checkpoint_attention_before = evaluation_checkpoint_brain->attention_policy();
        assert(std::abs(checkpoint_attention_before.novelty_weight -
                        training_attention_before_evaluation.novelty_weight) < 1e-12);
        assert(std::abs(checkpoint_attention_before.uncertainty_weight -
                        training_attention_before_evaluation.uncertainty_weight) < 1e-12);
        assert(std::abs(checkpoint_attention_before.urgency_weight -
                        training_attention_before_evaluation.urgency_weight) < 1e-12);
        assert(same_attention_signal(training_attention_signal_before_evaluation,
                                     evaluation_checkpoint_brain->attention()));

        const auto held_out = evaluation.run(1, 1);
        assert(held_out.error.empty());
        assert(held_out.completed_episodes == 1);
        assert(held_out.failed_episodes == 0);
        assert(held_out.episodes.size() == 1);
        assert(held_out.episodes.front().steps.size() == 1);
        assert(held_out.episodes.front().steps.front().execution.has_value());
        assert(held_out.episodes.front().steps.front().execution->verified);
        assert(held_out.episodes.front().steps.front().execution->action.name ==
               "held_out_action");
        assert(held_out.episodes.front().steps.front().reward_measured);
        assert(held_out.episodes.front().total_reward == 0.5);
        // Episodes fork from the unchanged session checkpoint. The held-out
        // run's observations and reward live only in its disposable episode copy.
        assert(evaluation_checkpoint_brain->memory().size() ==
               training_events_before_evaluation);
        assert(evaluation_checkpoint_brain->state().cycle ==
               training_cycle_before_evaluation);
        const auto checkpoint_value_after =
            evaluation_checkpoint_brain->action_value_estimate("turn_off_fan", warm_context);
        assert(checkpoint_value_after.observations ==
               training_action_value_before_evaluation.observations);
        assert(std::abs(checkpoint_value_after.value -
                        training_action_value_before_evaluation.value) < 1e-12);
        assert(same_snapshot(checkpoint_snapshot_before, evaluation_checkpoint_brain->snapshot()));
        assert(same_events(checkpoint_memory_before, evaluation_checkpoint_brain->memory().all()));
        assert(checkpoint_journal_before ==
               read_bytes(evaluation_checkpoint_brain->memory().journal_path(), true));
        assert(checkpoint_metadata_before ==
               read_bytes(evaluation_checkpoint_brain->memory().metadata_path()));

        // A second independent run must fork from the same retained checkpoint,
        // not from the first episode's disposable mutated Brain.
        const auto repeated_held_out = evaluation.run(1, 1);
        assert(repeated_held_out.error.empty());
        assert(repeated_held_out.completed_episodes == 1);
        assert(repeated_held_out.failed_episodes == 0);
        assert(repeated_held_out.episodes.size() == 1);
        assert(repeated_held_out.episodes.front().steps.size() == 1);
        assert(repeated_held_out.episodes.front().steps.front().execution.has_value());
        assert(repeated_held_out.episodes.front().steps.front().execution->verified);
        assert(repeated_held_out.episodes.front().steps.front().reward_measured);
        assert(repeated_held_out.episodes.front().total_reward == 0.5);
        const auto repeated_checkpoint_value =
            evaluation_checkpoint_brain->action_value_estimate("turn_off_fan", warm_context);
        assert(repeated_checkpoint_value.observations ==
               training_action_value_before_evaluation.observations);
        assert(std::abs(repeated_checkpoint_value.value -
                        training_action_value_before_evaluation.value) < 1e-12);
        assert(same_attention_signal(training_attention_signal_before_evaluation,
                                     evaluation_checkpoint_brain->attention()));
        const auto repeated_checkpoint_policy = evaluation_checkpoint_brain->attention_policy();
        assert(std::abs(repeated_checkpoint_policy.novelty_weight -
                        training_attention_before_evaluation.novelty_weight) < 1e-12);
        assert(std::abs(repeated_checkpoint_policy.uncertainty_weight -
                        training_attention_before_evaluation.uncertainty_weight) < 1e-12);
        assert(std::abs(repeated_checkpoint_policy.urgency_weight -
                        training_attention_before_evaluation.urgency_weight) < 1e-12);
        assert(same_snapshot(checkpoint_snapshot_before, evaluation_checkpoint_brain->snapshot()));
        assert(same_events(checkpoint_memory_before, evaluation_checkpoint_brain->memory().all()));
        assert(checkpoint_journal_before ==
               read_bytes(evaluation_checkpoint_brain->memory().journal_path(), true));
        assert(checkpoint_metadata_before ==
               read_bytes(evaluation_checkpoint_brain->memory().metadata_path()));
    }

    assert(brain.memory().size() == training_events_before_evaluation);
    assert(brain.state().cycle == training_cycle_before_evaluation);
    assert(same_snapshot(training_snapshot_before_evaluation, brain.snapshot()));
    assert(same_events(training_memory_before_evaluation, brain.memory().all()));
    assert(training_journal_before_evaluation == read_bytes(brain.memory().journal_path(), true));
    assert(training_metadata_before_evaluation == read_bytes(brain.memory().metadata_path()));
    const auto training_action_value_after_evaluation =
        brain.action_value_estimate("turn_off_fan", warm_context);
    assert(training_action_value_after_evaluation.observations ==
           training_action_value_before_evaluation.observations);
    assert(std::abs(training_action_value_after_evaluation.value -
                    training_action_value_before_evaluation.value) < 1e-12);
    assert(same_attention_signal(training_attention_signal_before_evaluation, brain.attention()));
    const auto training_attention_after_evaluation = brain.attention_policy();
    assert(std::abs(training_attention_after_evaluation.novelty_weight -
                    training_attention_before_evaluation.novelty_weight) < 1e-12);
    assert(std::abs(training_attention_after_evaluation.uncertainty_weight -
                    training_attention_before_evaluation.uncertainty_weight) < 1e-12);
    assert(std::abs(training_attention_after_evaluation.urgency_weight -
                    training_attention_before_evaluation.urgency_weight) < 1e-12);
    assert(brain.self_test().healthy());

    const auto health = brain.self_test();
    assert(health.healthy());

    // The integrated learning mechanisms must survive process restart, not
    // merely update in-memory objects during one test run.
    const auto persistence_journal = std::filesystem::temp_directory_path() /
                                     "jarvis_cognitive_training_persistence.bin";
    std::filesystem::remove(persistence_journal, ec);
    std::filesystem::remove(std::filesystem::path(persistence_journal.string() + ".meta"), ec);
    double expected_uncertainty_weight = 0.0;
    {
        Brain trained(persistence_journal);
        const auto source = trained.observe(Event{
            0, 0, "sensor", "observation", {{"temperature", 27.0}}});
        assert(source.event.sequence != 0);
        assert(trained.record_action_outcome("persisted-action", 0.75,
                                             Attributes{{"mode", std::string("quiet")}}));
        assert(trained.feedback_attention(source.event.sequence, 0.5));
        assert(std::abs(trained.action_outcome_bias("persisted-action") - 0.75) < 1e-9);
        expected_uncertainty_weight = trained.attention_policy().uncertainty_weight;
    }
    {
        Brain recovered(persistence_journal);
        assert(std::abs(recovered.action_outcome_bias("persisted-action") - 0.75) < 1e-9);
        const auto restored_context_value = recovered.action_value_estimate(
            "persisted-action", Attributes{{"mode", std::string("quiet")}});
        assert(std::abs(restored_context_value.value - 0.25) < 1e-9);
        assert(restored_context_value.observations == 1);
        assert(std::abs(recovered.attention_policy().uncertainty_weight -
                        expected_uncertainty_weight) < 1e-9);
        assert(recovered.self_test().healthy());
    }

    std::filesystem::remove(persistence_journal, ec);
    std::filesystem::remove(std::filesystem::path(persistence_journal.string() + ".meta"), ec);

    // Perception is part of the actual CognitiveAgent path, not a standalone
    // normalizer. The same raw input is interpreted by two providers; their
    // semantic outputs alter Brain beliefs and are reconstructed after restart.
    const auto perception_journal = std::filesystem::temp_directory_path() /
                                    "jarvis_cognitive_perception_integration.bin";
    std::filesystem::remove(perception_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(perception_journal.string() + ".meta"), ec);
    {
        Brain perception_brain(perception_journal);
        Goal perception_goal;
        perception_goal.id = "understand-sensory-state";
        perception_goal.description = "Build a reliable semantic model from sensory input";
        perception_goal.priority = 0.9;
        assert(perception_brain.create_goal(perception_goal));
        assert(perception_brain.activate_goal(perception_goal.id));

        auto first_pipeline = std::make_shared<PerceptionPipeline>();
        first_pipeline->add_provider(std::make_shared<SemanticTemperatureProvider>(35.0));
        std::uint64_t sensor_sequence = 1001;
        CognitiveEnvironment first_environment;
        first_environment.perceive = [&] {
            return PerceptionInput{1, "semantic-sensor", "temperature-frame",
                                   {{"raw_temperature", 29.0}}, sensor_sequence++};
        };
        first_environment.available_actions = [] {
            return std::vector<CandidateAction>{action("observe_only", 0.2)};
        };
        first_environment.execute = [](const CandidateAction&) { return true; };
        first_environment.verify = [](const CandidateAction&) { return true; };
        first_environment.reward = [](const Event&, const ActionExecutionResult&, const Event& after) {
            const auto temperature = after.data.find("temperature");
            if (temperature == after.data.end()) return 0.0;
            const auto* value = std::get_if<double>(&temperature->second);
            return value != nullptr && *value > 30.0 ? 1.0 : 0.0;
        };

        CognitiveAgentConfig perception_config;
        perception_config.goal_id = perception_goal.id;
        perception_config.resource_budget = 10.0;
        perception_config.perception_pipeline = first_pipeline;
        CognitiveAgent first_perception_agent(
            perception_brain, std::move(first_environment), perception_config);
        const auto first_perception_step = first_perception_agent.step();
        assert(first_perception_step.cognition.status == CognitiveCycleStatus::completed);
        assert(first_perception_step.perception.has_value());
        assert(first_perception_step.cognition.context.perception.has_value());
        assert(first_perception_step.cognition.context.perception->relations.size() == 1);
        assert(!first_perception_step.cognition.context.attended_features.empty());
        assert(std::any_of(
            first_perception_step.cognition.context.attended_features.begin(),
            first_perception_step.cognition.context.attended_features.end(),
            [](const AttentionContext& feature) { return feature.key == "temperature"; }));
        assert(first_perception_step.execution.has_value());
        assert(first_perception_step.execution->executed);
        assert(first_perception_step.execution->verified);
        assert(first_perception_step.reward_measured);
        assert(first_perception_step.reward == 1.0);
        assert(first_perception_step.action_outcome_updated);
        assert(first_perception_step.attention_updated);
        assert(first_perception_step.observation.data.contains("temperature"));
        assert(std::get<double>(first_perception_step.observation.data.at("temperature")) == 35.0);
        const auto first_beliefs = first_perception_step.cognition.context.beliefs;
        const auto first_temperature_belief = std::find_if(
            first_beliefs.begin(), first_beliefs.end(),
            [](const Belief& belief) { return belief.key == "temperature"; });
        assert(first_temperature_belief != first_beliefs.end());
        assert(std::get<double>(first_temperature_belief->value) == 35.0);
        assert(std::abs(first_temperature_belief->confidence - 0.91) < 1e-12);
        const auto first_perception_sequence =
            first_perception_step.cognition.context.observation.event.sequence;
        assert(std::none_of(
            first_perception_step.cognition.context.memories.begin(),
            first_perception_step.cognition.context.memories.end(),
            [&](const MemoryRecord& record) {
                return record.event.sequence == first_perception_sequence;
            }));
        assert(perception_brain.world().relations_from("room-1").size() == 1);
        const auto first_restored = perception_brain.latest_perception();
        assert(first_restored.has_value());
        assert(first_restored->sequence == 1002);
        assert(first_perception_step.next_perception.has_value());
        assert(first_perception_step.next_perception->sequence == 1002);
        assert(first_perception_step.next_observation.has_value());
        assert(std::get<double>(first_perception_step.next_observation->data.at("temperature")) == 35.0);

        // The post-action sensory record is handed to the next cycle without
        // asking the environment for a duplicate observation.
        const auto pending_perception_step = first_perception_agent.step();
        assert(pending_perception_step.cognition.status == CognitiveCycleStatus::completed);
        assert(pending_perception_step.perception.has_value());
        assert(pending_perception_step.perception->sequence == 1002);
        const auto recalled_perception = std::find_if(
            pending_perception_step.cognition.context.memories.begin(),
            pending_perception_step.cognition.context.memories.end(),
            [&](const MemoryRecord& record) {
                return record.event.sequence == first_perception_sequence;
            });
        assert(recalled_perception != pending_perception_step.cognition.context.memories.end());
        assert(std::abs(recalled_perception->confidence - 0.93) < 1e-12);
        assert(pending_perception_step.execution.has_value());
        assert(pending_perception_step.execution->executed);
        assert(pending_perception_step.execution->verified);
        assert(pending_perception_step.next_perception.has_value());
        assert(pending_perception_step.next_perception->sequence == 1003);

        auto second_pipeline = std::make_shared<PerceptionPipeline>();
        second_pipeline->add_provider(std::make_shared<SemanticTemperatureProvider>(18.0));
        CognitiveEnvironment second_environment;
        second_environment.perceive = [&] {
            return PerceptionInput{2, "semantic-sensor", "temperature-frame",
                                   {{"raw_temperature", 29.0}}, sensor_sequence++};
        };
        second_environment.available_actions = [] {
            return std::vector<CandidateAction>{action("observe_only", 0.2)};
        };
        second_environment.execute = [](const CandidateAction&) { return false; };
        second_environment.verify = [](const CandidateAction&) { return false; };
        perception_config.perception_pipeline = second_pipeline;
        CognitiveAgent second_perception_agent(
            perception_brain, std::move(second_environment), perception_config);
        const auto second_perception_step = second_perception_agent.step();
        assert(second_perception_step.cognition.status == CognitiveCycleStatus::completed);
        assert(second_perception_step.perception.has_value());
        assert(second_perception_step.perception->sequence == 1004);
        assert(std::get<double>(second_perception_step.observation.data.at("temperature")) == 18.0);
        const auto changed_beliefs = perception_brain.beliefs();
        const auto changed_temperature = std::find_if(
            changed_beliefs.begin(), changed_beliefs.end(),
            [](const Belief& belief) { return belief.key == "temperature"; });
        assert(changed_temperature != changed_beliefs.end());
        assert(std::get<double>(changed_temperature->value) == 18.0);

        const auto perception_events = perception_brain.memory().by_kind("observation");
        assert(perception_events.size() == 4);
        const auto& latest_perception_event = perception_events.back();
        const auto encoded_representation =
            latest_perception_event.data.find("__perception_v1");
        assert(encoded_representation != latest_perception_event.data.end());
        const auto* encoded_value = std::get_if<std::string>(&encoded_representation->second);
        assert(encoded_value != nullptr);
        const auto restored_representation = RepresentationEngine{}.deserialize(*encoded_value);
        assert(restored_representation.has_value());
        assert(restored_representation->nodes.size() == 3);
        assert(restored_representation->relations.size() == 1);
        assert(restored_representation->relations.front().predicate == "contains");
        assert(perception_brain.self_test().healthy());
    }
    {
        Brain recovered_perception_brain(perception_journal);
        const auto recovered_beliefs = recovered_perception_brain.beliefs();
        const auto recovered_temperature = std::find_if(
            recovered_beliefs.begin(), recovered_beliefs.end(),
            [](const Belief& belief) { return belief.key == "temperature"; });
        assert(recovered_temperature != recovered_beliefs.end());
        assert(std::get<double>(recovered_temperature->value) == 18.0);
        const auto recovered_relations =
            recovered_perception_brain.world().relations_from("room-1");
        assert(recovered_relations.size() == 1);
        assert(recovered_relations.front().type == "contains");
        assert(recovered_relations.front().to == "sensor-1");
        assert(recovered_perception_brain.memory().by_kind("action_outcome").size() >= 2);
        const auto recovered_attention = recovered_perception_brain.attention_focus(256);
        assert(std::any_of(
            recovered_attention.begin(), recovered_attention.end(),
            [](const AttentionContext& feature) { return feature.key == "temperature"; }));
        const auto recovered_perception_events =
            recovered_perception_brain.memory().by_kind("observation");
        assert(recovered_perception_events.size() == 4);
        Attributes recovered_action_context = recovered_perception_events.front().data;
        recovered_action_context.erase("__perception_v1");
        recovered_action_context.erase("__perception_confidence");
        assert(recovered_perception_brain.action_value_estimate(
            "observe_only", recovered_action_context).value > 0.0);
        const auto& latest = recovered_perception_events.back();
        const auto encoded = latest.data.find("__perception_v1");
        assert(encoded != latest.data.end());
        const auto* serialized = std::get_if<std::string>(&encoded->second);
        assert(serialized != nullptr);
        const auto restored = RepresentationEngine{}.deserialize(*serialized);
        assert(restored.has_value());
        assert(restored->sequence == 1004);
        assert(restored->relations.size() == 1);
        const auto recovered_representation = recovered_perception_brain.latest_perception();
        assert(recovered_representation.has_value());
        assert(recovered_representation->sequence == 1004);
        assert(recovered_representation->relations.size() == 1);
        assert(recovered_perception_brain.self_test().healthy());
    }
    std::filesystem::remove(perception_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(perception_journal.string() + ".meta"), ec);

    const auto invalid_perception_journal = std::filesystem::temp_directory_path() /
                                            "jarvis_invalid_perception_integration.bin";
    std::filesystem::remove(invalid_perception_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(invalid_perception_journal.string() + ".meta"), ec);
    {
        Brain invalid_perception_brain(invalid_perception_journal);
        Goal invalid_goal;
        invalid_goal.id = "reject-empty-perception";
        invalid_goal.description = "Reject an empty semantic parse for nonempty sensory input";
        invalid_goal.priority = 0.8;
        assert(invalid_perception_brain.create_goal(invalid_goal));
        assert(invalid_perception_brain.activate_goal(invalid_goal.id));
        const auto events_before = invalid_perception_brain.memory().size();

        auto invalid_pipeline = std::make_shared<PerceptionPipeline>();
        invalid_pipeline->add_provider(std::make_shared<EmptyRepresentationProvider>());
        CognitiveEnvironment invalid_environment;
        invalid_environment.perceive = [] {
            return PerceptionInput{3, "empty-sensor", "frame", {{"raw_value", 1.0}}, 3001};
        };
        invalid_environment.available_actions = [] {
            return std::vector<CandidateAction>{action("observe_only", 0.2)};
        };
        invalid_environment.execute = [](const CandidateAction&) { return false; };
        invalid_environment.verify = [](const CandidateAction&) { return false; };
        CognitiveAgentConfig invalid_config;
        invalid_config.goal_id = invalid_goal.id;
        invalid_config.perception_pipeline = invalid_pipeline;
        CognitiveAgent invalid_agent(
            invalid_perception_brain, std::move(invalid_environment), invalid_config);
        const auto rejected_perception = invalid_agent.step();
        assert(rejected_perception.cognition.status == CognitiveCycleStatus::failed);
        assert(rejected_perception.cognition.error ==
               "perception_representation_empty_for_nonempty_input");
        assert(invalid_perception_brain.memory().size() == events_before);
        assert(invalid_perception_brain.beliefs().empty());
    }
    std::filesystem::remove(invalid_perception_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(invalid_perception_journal.string() + ".meta"), ec);

    std::filesystem::remove(journal, ec);
    std::filesystem::remove(std::filesystem::path(journal.string() + ".meta"), ec);
    return 0;
}
