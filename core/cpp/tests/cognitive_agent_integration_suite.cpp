#include "jarvis/core/cognitive_agent.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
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

    const auto health = brain.self_test();
    assert(health.healthy());

    // Evaluation checkpoints use unique private journals. Their lock sidecars
    // must be removed after the corresponding Brain instances are destroyed;
    // unlike production journal lock files, these paths are never shared.
    const auto evaluation_checkpoint = std::filesystem::temp_directory_path() /
                                       "jarvis_evaluation_checkpoint_cleanup.bin";
    const auto evaluation_episode = std::filesystem::path(
        evaluation_checkpoint.string() + ".run.0.episode.0");
    for (const auto& path : {
             evaluation_checkpoint,
             std::filesystem::path(evaluation_checkpoint.string() + ".meta"),
             std::filesystem::path(evaluation_checkpoint.string() + ".lock"),
             evaluation_episode,
             std::filesystem::path(evaluation_episode.string() + ".meta"),
             std::filesystem::path(evaluation_episode.string() + ".lock")}) {
        std::filesystem::remove(path, ec);
        ec.clear();
    }

    bool evaluation_finished = false;
    CognitiveEnvironment evaluation_environment;
    evaluation_environment.reset = [&] { evaluation_finished = false; };
    evaluation_environment.observe = [&] {
        return Event{0, 0, "evaluation-cleanup", "observation", {{"state", 1.0}}};
    };
    evaluation_environment.available_actions = [] {
        return std::vector<CandidateAction>{action("evaluation_action", 1.0)};
    };
    evaluation_environment.execute = [&](const CandidateAction& selected) {
        evaluation_finished = selected.name == "evaluation_action";
        return evaluation_finished;
    };
    evaluation_environment.verify = [](const CandidateAction& selected) {
        return selected.name == "evaluation_action";
    };
    evaluation_environment.reward = [](const Event&, const ActionExecutionResult& execution,
                                       const Event&) {
        return execution.verified ? 0.25 : -0.25;
    };
    evaluation_environment.terminal = [&] { return evaluation_finished; };

    {
        CognitiveEvaluationSession session(
            brain, evaluation_checkpoint, std::move(evaluation_environment));
        assert(session.ready());
        const auto evaluated = session.run(1, 1);
        assert(evaluated.error.empty());
        assert(evaluated.completed_episodes == 1);
        assert(!std::filesystem::exists(evaluation_episode));
        assert(!std::filesystem::exists(evaluation_episode.string() + ".meta"));
        assert(!std::filesystem::exists(evaluation_episode.string() + ".lock"));
    }
    assert(!std::filesystem::exists(evaluation_checkpoint));
    assert(!std::filesystem::exists(evaluation_checkpoint.string() + ".meta"));
    assert(!std::filesystem::exists(evaluation_checkpoint.string() + ".lock"));

    // A failed fork must not transfer ownership of or delete a pre-existing
    // caller path. An existing directory is rejected by checkpoint copying.
    const auto rejected_checkpoint = std::filesystem::temp_directory_path() /
                                     "jarvis_evaluation_checkpoint_rejected";
    std::filesystem::remove_all(rejected_checkpoint, ec);
    ec.clear();
    assert(std::filesystem::create_directory(rejected_checkpoint, ec));
    ec.clear();
    {
        CognitiveEnvironment rejected_environment;
        CognitiveEvaluationSession rejected_session(
            brain, rejected_checkpoint, std::move(rejected_environment));
        assert(!rejected_session.ready());
    }
    assert(std::filesystem::is_directory(rejected_checkpoint));
    std::filesystem::remove_all(rejected_checkpoint, ec);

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
    std::filesystem::remove(journal, ec);
    std::filesystem::remove(std::filesystem::path(journal.string() + ".meta"), ec);
    return 0;
}
