#include "jarvis/core/cognitive_agent.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>
#include <utility>

using namespace jarvis::core;

namespace {

struct EnvironmentState {
    bool fan_on{true};
    double temperature{30.0};
    bool finished{false};
    bool trained{false};
};

Event observation(const EnvironmentState& state) {
    return Event{0, 0, "test_environment", "observation",
                 {{"temperature", state.temperature}, {"fan", state.fan_on}}};
}

CandidateAction action(std::string name, double utility) {
    return CandidateAction{std::move(name), utility, utility, 0.0, 1.0, 0.0,
                           0.0, 0.0, DecisionOutcome::act, {}};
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
    assert(brain.observe(Event{0, 1, "sensor", "observation",
                               {{"temperature", 20.0}, {"fan", false}}}).event.sequence != 0);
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
    for (std::size_t episode_index = 0; episode_index < 2; ++episode_index) {
        const auto stale_episode_path = std::filesystem::path(
            evaluation_checkpoint.string() + ".run.0.episode." + std::to_string(episode_index));
        std::filesystem::remove(stale_episode_path, ec);
        ec.clear();
        std::filesystem::remove(std::filesystem::path(stale_episode_path.string() + ".meta"), ec);
        ec.clear();
    }
    const auto read_file_bytes = [](const std::filesystem::path& path) {
        std::ifstream input(path, std::ios::binary);
        if (!input) return std::vector<char>{};
        return std::vector<char>(std::istreambuf_iterator<char>(input),
                                 std::istreambuf_iterator<char>());
    };
    const auto training_journal_before = read_file_bytes(brain.memory().journal_path());
    const bool training_metadata_existed_before =
        std::filesystem::exists(brain.memory().metadata_path());
    const auto training_metadata_before = read_file_bytes(brain.memory().metadata_path());
    assert(!training_journal_before.empty());
    assert(!training_metadata_existed_before || !training_metadata_before.empty());
    const auto training_events_before_evaluation = brain.memory().size();
    const auto training_cycle_before_evaluation = brain.state().cycle;
    const auto training_snapshot_before_evaluation = brain.snapshot();
    const auto training_action_value_before_evaluation =
        brain.action_value_estimate("turn_off_fan", warm_context);
    const auto training_attention_before_evaluation = brain.attention_policy();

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
        // The fork must begin from byte-identical journal and metadata files,
        // not merely matching event counts or selected learned values.
        assert(read_file_bytes(evaluation_checkpoint) == training_journal_before);
        const auto evaluation_metadata_path =
            std::filesystem::path(evaluation_checkpoint.string() + ".meta");
        assert(std::filesystem::exists(evaluation_metadata_path) ==
               training_metadata_existed_before);
        assert(read_file_bytes(evaluation_metadata_path) == training_metadata_before);
        const auto checkpoint_action_value =
            evaluation_checkpoint_brain->action_value_estimate("turn_off_fan", warm_context);
        assert(checkpoint_action_value.observations ==
               training_action_value_before_evaluation.observations);
        assert(std::abs(checkpoint_action_value.value -
                        training_action_value_before_evaluation.value) < 1e-12);

        const auto held_out = evaluation.run(2, 1);
        assert(held_out.error.empty());
        assert(held_out.completed_episodes == 2);
        assert(held_out.failed_episodes == 0);
        assert(held_out.episodes.size() == 2);
        // Episode writes must not advance the stable session checkpoint.
        assert(read_file_bytes(evaluation_checkpoint) == training_journal_before);
        assert(std::filesystem::exists(evaluation_metadata_path) ==
               training_metadata_existed_before);
        assert(read_file_bytes(evaluation_metadata_path) == training_metadata_before);
        for (const auto& episode : held_out.episodes) {
            assert(episode.steps.size() == 1);
            assert(episode.steps.front().execution.has_value());
            assert(episode.steps.front().execution->verified);
            assert(episode.steps.front().execution->action.name == "held_out_action");
            assert(episode.steps.front().reward_measured);
            assert(episode.total_reward == 0.5);
        }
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
    }

    assert(!std::filesystem::exists(evaluation_checkpoint));
    assert(!std::filesystem::exists(std::filesystem::path(evaluation_checkpoint.string() + ".meta")));
    for (std::size_t episode_index = 0; episode_index < 2; ++episode_index) {
        const auto episode_path = std::filesystem::path(
            evaluation_checkpoint.string() + ".run.0.episode." + std::to_string(episode_index));
        assert(!std::filesystem::exists(episode_path));
        assert(!std::filesystem::exists(std::filesystem::path(episode_path.string() + ".meta")));
    }

    assert(brain.memory().size() == training_events_before_evaluation);
    assert(brain.state().cycle == training_cycle_before_evaluation);
    // Compare durable source files byte-for-byte. This catches accidental
    // writes that leave event counts or selected model metrics unchanged.
    assert(read_file_bytes(brain.memory().journal_path()) == training_journal_before);
    assert(std::filesystem::exists(brain.memory().metadata_path()) ==
           training_metadata_existed_before);
    assert(read_file_bytes(brain.memory().metadata_path()) == training_metadata_before);
    const auto training_snapshot_after_evaluation = brain.snapshot();
    const auto& before_state = training_snapshot_before_evaluation.state;
    const auto& after_state = training_snapshot_after_evaluation.state;
    assert(after_state.cycle == before_state.cycle);
    assert(after_state.events_seen == before_state.events_seen);
    assert(after_state.novelty == before_state.novelty);
    assert(after_state.attention == before_state.attention);
    assert(after_state.threat == before_state.threat);
    const auto& before_self = training_snapshot_before_evaluation.self_state;
    const auto& after_self = training_snapshot_after_evaluation.self_state;
    assert(after_self.revision == before_self.revision);
    assert(after_self.cycle == before_self.cycle);
    assert(after_self.events_seen == before_self.events_seen);
    assert(after_self.activity == before_self.activity);
    assert(after_self.health == before_self.health);
    assert(after_self.workload == before_self.workload);
    assert(after_self.uncertainty == before_self.uncertainty);
    assert(after_self.active_goals == before_self.active_goals);
    assert(after_self.resource_pressure == before_self.resource_pressure);

    const auto same_beliefs = [](const auto& lhs, const auto& rhs) {
        if (lhs.size() != rhs.size()) return false;
        for (std::size_t i = 0; i < lhs.size(); ++i) {
            if (lhs[i].key != rhs[i].key || lhs[i].value != rhs[i].value ||
                lhs[i].confidence != rhs[i].confidence ||
                lhs[i].observations != rhs[i].observations ||
                lhs[i].updated_sequence != rhs[i].updated_sequence) return false;
        }
        return true;
    };
    const auto same_predictions = [](const auto& lhs, const auto& rhs) {
        if (lhs.size() != rhs.size()) return false;
        for (std::size_t i = 0; i < lhs.size(); ++i) {
            if (lhs[i].key != rhs[i].key || lhs[i].predicted != rhs[i].predicted ||
                lhs[i].confidence != rhs[i].confidence ||
                lhs[i].created_sequence != rhs[i].created_sequence ||
                lhs[i].resolved != rhs[i].resolved || lhs[i].error != rhs[i].error ||
                lhs[i].learning_key != rhs[i].learning_key) return false;
        }
        return true;
    };
    const auto same_causal_links = [](const auto& lhs, const auto& rhs) {
        if (lhs.size() != rhs.size()) return false;
        for (std::size_t i = 0; i < lhs.size(); ++i) {
            if (lhs[i].cause != rhs[i].cause || lhs[i].effect != rhs[i].effect ||
                lhs[i].strength != rhs[i].strength ||
                lhs[i].observations != rhs[i].observations ||
                lhs[i].contradictions != rhs[i].contradictions) return false;
        }
        return true;
    };
    const auto same_goals = [](const auto& lhs, const auto& rhs) {
        if (lhs.size() != rhs.size()) return false;
        for (std::size_t i = 0; i < lhs.size(); ++i) {
            if (lhs[i].id != rhs[i].id || lhs[i].description != rhs[i].description ||
                lhs[i].priority != rhs[i].priority || lhs[i].progress != rhs[i].progress ||
                lhs[i].created_cycle != rhs[i].created_cycle ||
                lhs[i].deadline_cycle != rhs[i].deadline_cycle ||
                lhs[i].status != rhs[i].status ||
                lhs[i].prerequisites != rhs[i].prerequisites ||
                lhs[i].subgoals != rhs[i].subgoals) return false;
        }
        return true;
    };
    assert(same_beliefs(training_snapshot_after_evaluation.beliefs,
                        training_snapshot_before_evaluation.beliefs));
    assert(same_predictions(training_snapshot_after_evaluation.predictions,
                            training_snapshot_before_evaluation.predictions));
    assert(same_causal_links(training_snapshot_after_evaluation.causal_links,
                             training_snapshot_before_evaluation.causal_links));
    assert(same_goals(training_snapshot_after_evaluation.goals,
                      training_snapshot_before_evaluation.goals));
    const auto training_action_value_after_evaluation =
        brain.action_value_estimate("turn_off_fan", warm_context);
    assert(training_action_value_after_evaluation.observations ==
           training_action_value_before_evaluation.observations);
    assert(std::abs(training_action_value_after_evaluation.value -
                    training_action_value_before_evaluation.value) < 1e-12);
    assert(std::abs(brain.attention_policy().uncertainty_weight -
                    training_attention_before_evaluation.uncertainty_weight) < 1e-12);
    assert(brain.self_test().healthy());

    const auto health = brain.self_test();
    assert(health.healthy());

    // The integrated learning mechanisms must survive process restart, not
    // merely update in-memory objects during one test run.
    const auto persistence_journal = std::filesystem::temp_directory_path() /
                                     "jarvis_cognitive_training_persistence.bin";
    // Negative control for the documented callback trust boundary:
    // arbitrary std::function closures can capture and mutate the source Brain.
    const auto callback_training_journal = std::filesystem::temp_directory_path() /
        "jarvis_evaluation_callback_trust_training.bin";
    const auto callback_evaluation_journal = std::filesystem::temp_directory_path() /
        "jarvis_evaluation_callback_trust_fork.bin";
    for (const auto& path : {callback_training_journal,
                             std::filesystem::path(callback_training_journal.string() + ".meta"),
                             std::filesystem::path(callback_training_journal.string() + ".lock"),
                             callback_evaluation_journal,
                             std::filesystem::path(callback_evaluation_journal.string() + ".meta"),
                             std::filesystem::path(callback_evaluation_journal.string() + ".lock"),
                             std::filesystem::path(callback_evaluation_journal.string() + ".run.0.episode.0"),
                             std::filesystem::path(callback_evaluation_journal.string() + ".run.0.episode.0.meta"),
                             std::filesystem::path(callback_evaluation_journal.string() + ".run.0.episode.0.lock")}) {
        std::filesystem::remove(path, ec);
        ec.clear();
    }
    {
        Brain callback_training_brain(callback_training_journal);
        assert(callback_training_brain.observe(
            Event{0, 100, "callback-trust", "seed", {}}).event.sequence == 1);
        Goal callback_goal;
        callback_goal.id = "callback-control-goal";
        callback_goal.description = "Exercise the isolated evaluation callback contract";
        callback_goal.priority = 0.8;
        assert(callback_training_brain.create_goal(callback_goal));
        const auto source_events_before = callback_training_brain.memory().size();
        std::size_t callback_observations = 0;
        CognitiveEnvironment capturing_adapter;
        capturing_adapter.reset = [] {};
        capturing_adapter.observe = [&] {
            ++callback_observations;
            // Deliberate forbidden capture: this adapter violates the
            // evaluation callback contract and mutates the source Brain.
            callback_training_brain.observe(
                Event{0, static_cast<std::int64_t>(100 + callback_observations),
                      "callback-trust", "forbidden_source_mutation", {}});
            return Event{0, static_cast<std::int64_t>(200 + callback_observations),
                         "evaluation-callback", "observation", {}};
        };
        capturing_adapter.available_actions = [] {
            return std::vector<CandidateAction>{
                CandidateAction{"callback_control_action", 1.0, 0.0, 0.0, 1.0,
                                0.0, 0.0, 0.0, DecisionOutcome::act, {}}};
        };
        capturing_adapter.execute = [](const CandidateAction&) { return true; };
        capturing_adapter.verify = [](const CandidateAction&) { return true; };
        capturing_adapter.reward = [](const Event&, const ActionExecutionResult& execution,
                                      const Event&) {
            return execution.verified ? 0.25 : -0.25;
        };
        capturing_adapter.terminal = [] { return true; };
        CognitiveAgentConfig callback_config = config;
        // Use the goal owned by this independent control Brain, not the
        // goal ID from the earlier integration fixture.
        callback_config.goal_id = callback_goal.id;
        callback_config.learn_from_outcomes = false;
        {
            CognitiveEvaluationSession control(
                callback_training_brain, callback_evaluation_journal,
                std::move(capturing_adapter), callback_config);
            assert(control.ready());
            const auto outcome = control.run(1, 1);
            assert(outcome.error.empty());
            assert(outcome.completed_episodes == 1);
        }
        // Initial and post-action observations both invoke the capturing
        // callback. This is expected only for this deliberate negative control.
        assert(callback_observations == 2);
        assert(callback_training_brain.memory().size() ==
               source_events_before + callback_observations);
    }
    for (const auto& path : {callback_training_journal,
                             std::filesystem::path(callback_training_journal.string() + ".meta"),
                             std::filesystem::path(callback_training_journal.string() + ".lock"),
                             callback_evaluation_journal,
                             std::filesystem::path(callback_evaluation_journal.string() + ".meta"),
                             std::filesystem::path(callback_evaluation_journal.string() + ".lock")}) {
        std::filesystem::remove(path, ec);
        ec.clear();
    }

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
    std::filesystem::remove(journal, ec);
    std::filesystem::remove(std::filesystem::path(journal.string() + ".meta"), ec);
    return 0;
}
