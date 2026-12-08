#include "jarvis/core/cognitive_agent.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

using namespace jarvis::core;

namespace {

struct EnvironmentState {
    bool finished{false};
    std::string executed_action;
};

std::string file_bytes(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return {};
    return std::string(std::istreambuf_iterator<char>(input),
                       std::istreambuf_iterator<char>());
}

void remove_checkpoint(const std::filesystem::path& path) {
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
    ignored.clear();
    std::filesystem::remove(path.string() + ".meta", ignored);
}

Goal make_goal() {
    Goal goal;
    goal.id = "cross-context-transfer";
    goal.description = "Select actions that improve the measured environment outcome";
    goal.priority = 0.8;
    return goal;
}

CognitiveEnvironment make_environment(EnvironmentState& state,
                                      std::string source,
                                      Attributes context,
                                      double adapt_utility,
                                      double hold_utility) {
    CognitiveEnvironment environment;
    environment.reset = [&state] {
        state.finished = false;
        state.executed_action.clear();
    };
    environment.observe = [&state, source, context] {
        return Event{0, 0, source, "observation", context};
    };
    environment.available_actions = [adapt_utility, hold_utility] {
        return std::vector<CandidateAction>{
            CandidateAction{"adapt_power", adapt_utility, 0.0, 0.0, 1.0, 0.0,
                            0.0, 0.0, DecisionOutcome::act, {}},
            CandidateAction{"hold_power", hold_utility, 0.0, 0.0, 1.0, 0.0,
                            0.0, 0.0, DecisionOutcome::act, {}}};
    };
    environment.execute = [&state](const CandidateAction& action) {
        state.executed_action = action.name;
        state.finished = true;
        return true;
    };
    environment.verify = [&state](const CandidateAction& action) {
        return state.finished && state.executed_action == action.name;
    };
    environment.reward = [](const Event&, const ActionExecutionResult& execution,
                            const Event&) {
        return execution.verified && execution.action.name == "adapt_power" ? 1.0 : -1.0;
    };
    environment.terminal = [&state] { return state.finished; };
    return environment;
}

void prepare_brain(Brain& brain) {
    const auto goal = make_goal();
    assert(brain.create_goal(goal));
    assert(brain.activate_goal(goal.id));
}

} // namespace

int main() {
    const auto root = std::filesystem::temp_directory_path();
    const auto baseline_path = root / "jarvis_cross_context_baseline.bin";
    const auto trained_path = root / "jarvis_cross_context_trained.bin";
    const auto baseline_eval_path = root / "jarvis_cross_context_baseline_eval.bin";
    const auto trained_eval_path = root / "jarvis_cross_context_trained_eval.bin";
    const auto baseline_eval_path_2 = root / "jarvis_cross_context_baseline_eval_2.bin";
    const auto trained_eval_path_2 = root / "jarvis_cross_context_trained_eval_2.bin";
    const auto baseline_battery_eval_path = root / "jarvis_cross_task_baseline_eval.bin";
    const auto trained_battery_eval_path = root / "jarvis_cross_task_trained_eval.bin";
    for (const auto& path : {baseline_path, trained_path, baseline_eval_path, trained_eval_path,
                             baseline_eval_path_2, trained_eval_path_2,
                             baseline_battery_eval_path, trained_battery_eval_path}) {
        remove_checkpoint(path);
    }

    const Attributes training_context{{"load", 0.20}, {"mode", std::string("eco")}};
    // Held-out context is related but not identical; it is never presented to
    // the training Brain or used to update its reward model.
    const Attributes held_out_context{{"load", 0.25}, {"mode", std::string("eco")}};

    {
        Brain baseline(baseline_path);
        Brain trained(trained_path);
        prepare_brain(baseline);
        prepare_brain(trained);

        CognitiveAgentConfig config;
        config.goal_id = "cross-context-transfer";
        config.planning_horizon = 2;
        config.resource_budget = 10.0;

        EnvironmentState training_state;
        auto training_environment = make_environment(
            training_state, "training-environment", training_context, 1.0, 0.9);
        CognitiveAgent trainer(trained, std::move(training_environment), config);
        const auto training = trainer.train(4, 1);
        assert(training.error.empty());
        assert(training.completed_episodes == 4);
        assert(training.failed_episodes == 0);
        assert(std::abs(training.mean_reward - 1.0) < 1e-9);
        for (const auto& episode : training.episodes) {
            assert(episode.steps.size() == 1);
            assert(episode.steps.front().execution.has_value());
            assert(episode.steps.front().execution->action.name == "adapt_power");
            assert(episode.steps.front().reward_measured);
        }

        const auto trained_value = trained.action_value_estimate("adapt_power", held_out_context);
        assert(trained_value.value > 0.1);
        assert(trained_value.confidence > 0.0);

        const auto baseline_bytes_before = file_bytes(baseline_path);
        const auto baseline_metadata_before = file_bytes(baseline_path.string() + ".meta");
        const auto trained_bytes_before = file_bytes(trained_path);
        const auto trained_metadata_before = file_bytes(trained_path.string() + ".meta");
        const auto baseline_cycle_before = baseline.state().cycle;
        const auto trained_cycle_before = trained.state().cycle;
        const auto baseline_size_before = baseline.memory().size();
        const auto trained_size_before = trained.memory().size();

        EnvironmentState baseline_eval_state;
        auto baseline_environment = make_environment(
            baseline_eval_state, "held-out-environment", held_out_context, 0.8, 0.9);
        CognitiveEvaluationSession baseline_evaluation(
            baseline, baseline_eval_path, std::move(baseline_environment), config);
        assert(baseline_evaluation.ready());
        const auto baseline_result = baseline_evaluation.run(5, 1);
        assert(baseline_result.error.empty());
        assert(baseline_result.completed_episodes == 5);
        assert(baseline_result.failed_episodes == 0);
        assert(std::abs(baseline_result.mean_reward - (-1.0)) < 1e-9);
        for (const auto& episode : baseline_result.episodes) {
            assert(episode.steps.size() == 1);
            assert(episode.steps.front().execution->action.name == "hold_power");
            assert(episode.steps.front().reward_measured);
        }

        EnvironmentState trained_eval_state;
        auto trained_environment = make_environment(
            trained_eval_state, "held-out-environment", held_out_context, 0.8, 0.9);
        CognitiveEvaluationSession trained_evaluation(
            trained, trained_eval_path, std::move(trained_environment), config);
        assert(trained_evaluation.ready());
        const auto trained_result = trained_evaluation.run(5, 1);
        assert(trained_result.error.empty());
        assert(trained_result.completed_episodes == 5);
        assert(trained_result.failed_episodes == 0);
        assert(std::abs(trained_result.mean_reward - 1.0) < 1e-9);
        for (const auto& episode : trained_result.episodes) {
            assert(episode.steps.size() == 1);
            assert(episode.steps.front().execution->action.name == "adapt_power");
            assert(episode.steps.front().reward_measured);
        }

        // Evaluation is read-only with respect to both source checkpoints:
        // no held-out observation or reward may be appended to training state.
        assert(file_bytes(baseline_path) == baseline_bytes_before);
        assert(file_bytes(baseline_path.string() + ".meta") == baseline_metadata_before);
        assert(file_bytes(trained_path) == trained_bytes_before);
        assert(file_bytes(trained_path.string() + ".meta") == trained_metadata_before);
        assert(baseline.state().cycle == baseline_cycle_before);
        assert(trained.state().cycle == trained_cycle_before);
        assert(baseline.memory().size() == baseline_size_before);
        assert(trained.memory().size() == trained_size_before);
        assert(baseline.action_outcome_bias("adapt_power", held_out_context) == 0.0);
        assert(trained.action_value_estimate("adapt_power", held_out_context).value ==
               trained_value.value);

        for (const auto& event : trained.memory().all()) {
            assert(event.source != "held-out-environment");
            if (event.kind == "action_outcome") {
                const auto load = event.data.find("context.load");
                assert(load != event.data.end());
                assert(scalar_equivalent(load->second, Scalar{0.20}));
            }
        }

        // Second, independently held-out numeric context. Both baseline and
        // trained brains are evaluated from isolated forks; this broadens the
        // integrated benchmark beyond one held-out point without exposing the
        // new context or its reward to training.
        const Attributes second_held_out_context{
            {"load", 0.22}, {"mode", std::string("eco")}};
        EnvironmentState baseline_eval_state_2;
        auto baseline_environment_2 = make_environment(
            baseline_eval_state_2, "held-out-environment-2",
            second_held_out_context, 0.8, 0.9);
        CognitiveEvaluationSession baseline_evaluation_2(
            baseline, baseline_eval_path_2, std::move(baseline_environment_2), config);
        assert(baseline_evaluation_2.ready());
        const auto baseline_result_2 = baseline_evaluation_2.run(5, 1);
        assert(baseline_result_2.error.empty());
        assert(baseline_result_2.completed_episodes == 5);
        assert(std::abs(baseline_result_2.mean_reward - (-1.0)) < 1e-9);

        EnvironmentState trained_eval_state_2;
        auto trained_environment_2 = make_environment(
            trained_eval_state_2, "held-out-environment-2",
            second_held_out_context, 0.8, 0.9);
        CognitiveEvaluationSession trained_evaluation_2(
            trained, trained_eval_path_2, std::move(trained_environment_2), config);
        assert(trained_evaluation_2.ready());
        const auto trained_result_2 = trained_evaluation_2.run(5, 1);
        assert(trained_result_2.error.empty());
        assert(trained_result_2.completed_episodes == 5);
        assert(trained_result_2.failed_episodes == 0);
        assert(std::abs(trained_result_2.mean_reward - 1.0) < 1e-9);
        for (const auto& episode : trained_result_2.episodes) {
            assert(episode.steps.size() == 1);
            assert(episode.steps.front().execution->action.name == "adapt_power");
            assert(episode.steps.front().reward_measured);
        }
        assert(file_bytes(trained_path) == trained_bytes_before);
        assert(file_bytes(trained_path.string() + ".meta") == trained_metadata_before);
        assert(trained.state().cycle == trained_cycle_before);
        assert(trained.memory().size() == trained_size_before);

        // A distinct but related battery-buffering task adds task-specific
        // context dimensions and supplies its own measured reward contract.
        // Brain receives no task mapping or reward function; it only reuses
        // the action-value evidence learned from the grid-power task.
        const Attributes battery_context{
            {"load", 0.22}, {"mode", std::string("eco")},
            {"task", std::string("battery-buffering")}, {"battery_temperature", 35.0}};
        const auto battery_estimate =
            trained.action_value_estimate("adapt_power", battery_context);
        assert(battery_estimate.value > 0.08);
        assert(battery_estimate.confidence > 0.0);
        assert(battery_estimate.confidence < 0.2);

        const auto make_battery_environment = [battery_context](EnvironmentState& state) {
            CognitiveEnvironment environment;
            environment.reset = [&state] {
                state.finished = false;
                state.executed_action.clear();
            };
            environment.observe = [&state, battery_context] {
                return Event{0, 0, "battery-buffering-task", "observation", battery_context};
            };
            environment.available_actions = [] {
                return std::vector<CandidateAction>{
                    CandidateAction{"adapt_power", 0.8, 0.0, 0.0, 1.0, 0.0,
                                    0.0, 0.0, DecisionOutcome::act, {}},
                    CandidateAction{"hold_power", 0.85, 0.0, 0.0, 1.0, 0.0,
                                    0.0, 0.0, DecisionOutcome::act, {}}};
            };
            environment.execute = [&state](const CandidateAction& selected) {
                state.executed_action = selected.name;
                state.finished = true;
                return true;
            };
            environment.verify = [&state](const CandidateAction& selected) {
                return state.finished && state.executed_action == selected.name;
            };
            environment.reward = [](const Event&, const ActionExecutionResult& execution,
                                    const Event&) {
                return execution.verified && execution.action.name == "adapt_power"
                    ? 0.75 : -0.75;
            };
            environment.terminal = [&state] { return state.finished; };
            return environment;
        };

        EnvironmentState baseline_battery_state;
        auto baseline_battery_environment = make_battery_environment(baseline_battery_state);
        CognitiveEvaluationSession baseline_battery_evaluation(
            baseline, baseline_battery_eval_path,
            std::move(baseline_battery_environment), config);
        assert(baseline_battery_evaluation.ready());
        const auto baseline_battery_result = baseline_battery_evaluation.run(5, 1);
        assert(baseline_battery_result.error.empty());
        assert(baseline_battery_result.completed_episodes == 5);
        assert(baseline_battery_result.failed_episodes == 0);
        assert(std::abs(baseline_battery_result.mean_reward - (-0.75)) < 1e-9);
        for (const auto& episode : baseline_battery_result.episodes) {
            assert(episode.steps.size() == 1);
            assert(episode.steps.front().execution.has_value());
            assert(episode.steps.front().execution->action.name == "hold_power");
            assert(episode.steps.front().reward_measured);
        }

        EnvironmentState trained_battery_state;
        auto trained_battery_environment = make_battery_environment(trained_battery_state);
        CognitiveEvaluationSession trained_battery_evaluation(
            trained, trained_battery_eval_path,
            std::move(trained_battery_environment), config);
        assert(trained_battery_evaluation.ready());
        const auto trained_battery_result = trained_battery_evaluation.run(5, 1);
        assert(trained_battery_result.error.empty());
        assert(trained_battery_result.completed_episodes == 5);
        assert(trained_battery_result.failed_episodes == 0);
        assert(std::abs(trained_battery_result.mean_reward - 0.75) < 1e-9);
        for (const auto& episode : trained_battery_result.episodes) {
            assert(episode.steps.size() == 1);
            assert(episode.steps.front().execution.has_value());
            assert(episode.steps.front().execution->action.name == "adapt_power");
            assert(episode.steps.front().reward_measured);
        }

        // Task-B observations/rewards remain outside both source training
        // checkpoints, even though the trained policy transfers its choice.
        assert(file_bytes(baseline_path) == baseline_bytes_before);
        assert(file_bytes(baseline_path.string() + ".meta") == baseline_metadata_before);
        assert(file_bytes(trained_path) == trained_bytes_before);
        assert(file_bytes(trained_path.string() + ".meta") == trained_metadata_before);
        assert(baseline.state().cycle == baseline_cycle_before);
        assert(trained.state().cycle == trained_cycle_before);
        assert(baseline.memory().size() == baseline_size_before);
        assert(trained.memory().size() == trained_size_before);
        for (const auto& event : trained.memory().all()) {
            assert(event.source != "battery-buffering-task");
        }
    }

    for (const auto& path : {baseline_path, trained_path, baseline_eval_path, trained_eval_path,
                             baseline_eval_path_2, trained_eval_path_2,
                             baseline_battery_eval_path, trained_battery_eval_path}) {
        remove_checkpoint(path);
    }
    return 0;
}
