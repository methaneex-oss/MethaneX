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
    for (const auto& path : {baseline_path, trained_path, baseline_eval_path, trained_eval_path}) {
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
    }

    // Context-conditioned values must separate contradictory evidence for
    // the same action and remain conservative in a genuinely unseen context.
    const auto conditioned_path = root / "jarvis_cross_context_conditioned_values.bin";
    remove_checkpoint(conditioned_path);
    const Attributes eco_context{{"load", 0.20}, {"mode", std::string("eco")}};
    const Attributes turbo_context{{"load", 0.80}, {"mode", std::string("turbo")}};
    const Attributes eco_probe{{"load", 0.25}, {"mode", std::string("eco")}};
    const Attributes turbo_probe{{"load", 0.75}, {"mode", std::string("turbo")}};
    const Attributes partial_probe{{"load", 0.25}};
    const Attributes category_mismatch_probe{{"load", 0.20}, {"mode", std::string("unknown")}};
    const Attributes unseen_probe{{"humidity", 0.90}, {"region", std::string("unseen")}};
    ContextualActionValueEstimate eco_before_restart;
    ContextualActionValueEstimate partial_before_restart;
    ContextualActionValueEstimate category_mismatch_before_restart;
    ContextualActionValueEstimate global_before_restart;
    ContextualActionValueEstimate turbo_before_restart;
    ContextualActionValueEstimate unseen_before_restart;
    {
        Brain conditioned(conditioned_path);
        for (int i = 0; i < 6; ++i) {
            assert(conditioned.record_action_outcome("adapt_power", 1.0, eco_context));
            assert(conditioned.record_action_outcome("adapt_power", -1.0, turbo_context));
        }
        eco_before_restart = conditioned.action_value_estimate("adapt_power", eco_probe);
        turbo_before_restart = conditioned.action_value_estimate("adapt_power", turbo_probe);
        partial_before_restart = conditioned.action_value_estimate("adapt_power", partial_probe);
        category_mismatch_before_restart =
            conditioned.action_value_estimate("adapt_power", category_mismatch_probe);
        unseen_before_restart = conditioned.action_value_estimate("adapt_power", unseen_probe);
        global_before_restart = conditioned.action_value_estimate("adapt_power", Attributes{});
        // observations counts every non-zero kernel contribution, including
        // weak cross-context samples; effective_support carries their weight.
        assert(eco_before_restart.observations == 12);
        assert(turbo_before_restart.observations == 12);
        assert(eco_before_restart.value > 0.45);
        assert(turbo_before_restart.value < -0.45);
        assert(eco_before_restart.confidence > 0.65);
        assert(turbo_before_restart.confidence > 0.65);
        // Partial and categorical-mismatch contexts receive only weak evidence.
        assert(partial_before_restart.value > 0.0 && partial_before_restart.value < 0.20);
        assert(partial_before_restart.confidence < 0.20);
        assert(category_mismatch_before_restart.value > 0.0 &&
               category_mismatch_before_restart.value < 0.20);
        assert(category_mismatch_before_restart.confidence < 0.20);
        // Context-free callers retain the global estimate; balanced contradictory
        // evidence for this action should leave that prior near neutral.
        assert(std::abs(global_before_restart.value) < 1e-12);
        // No overlapping feature keys means no evidence transfer. The
        // context-conditioned estimate shrinks to neutral, not global reward.
        assert(unseen_before_restart.observations == 0);
        assert(unseen_before_restart.value == 0.0);
        assert(unseen_before_restart.confidence == 0.0);
    }
    {
        Brain recovered(conditioned_path);
        const auto eco_after_restart = recovered.action_value_estimate("adapt_power", eco_probe);
        const auto turbo_after_restart = recovered.action_value_estimate("adapt_power", turbo_probe);
        const auto partial_after_restart = recovered.action_value_estimate("adapt_power", partial_probe);
        const auto category_mismatch_after_restart =
            recovered.action_value_estimate("adapt_power", category_mismatch_probe);
        const auto unseen_after_restart = recovered.action_value_estimate("adapt_power", unseen_probe);
        const auto global_after_restart = recovered.action_value_estimate("adapt_power", Attributes{});
        assert(std::abs(partial_after_restart.value - partial_before_restart.value) < 1e-12);
        assert(std::abs(category_mismatch_after_restart.value -
                        category_mismatch_before_restart.value) < 1e-12);
        assert(std::abs(global_after_restart.value - global_before_restart.value) < 1e-12);
        assert(std::abs(eco_after_restart.value - eco_before_restart.value) < 1e-12);
        assert(std::abs(turbo_after_restart.value - turbo_before_restart.value) < 1e-12);
        assert(std::abs(unseen_after_restart.value - unseen_before_restart.value) < 1e-12);
        assert(std::abs(eco_after_restart.confidence - eco_before_restart.confidence) < 1e-12);
        assert(std::abs(turbo_after_restart.confidence - turbo_before_restart.confidence) < 1e-12);
        assert(std::abs(eco_after_restart.effective_support -
                        eco_before_restart.effective_support) < 1e-12);
        assert(std::abs(turbo_after_restart.effective_support -
                        turbo_before_restart.effective_support) < 1e-12);
        assert(std::abs(partial_after_restart.effective_support -
                        partial_before_restart.effective_support) < 1e-12);
        assert(std::abs(category_mismatch_after_restart.effective_support -
                        category_mismatch_before_restart.effective_support) < 1e-12);
        assert(std::abs(unseen_after_restart.effective_support -
                        unseen_before_restart.effective_support) < 1e-12);
        assert(eco_after_restart.observations == eco_before_restart.observations);
        assert(turbo_after_restart.observations == turbo_before_restart.observations);
        assert(partial_after_restart.observations == partial_before_restart.observations);
        assert(category_mismatch_after_restart.observations ==
               category_mismatch_before_restart.observations);
        assert(unseen_after_restart.observations == 0);
        assert(recovered.self_test().healthy());
    }
    remove_checkpoint(conditioned_path);

    for (const auto& path : {baseline_path, trained_path, baseline_eval_path, trained_eval_path}) {
        remove_checkpoint(path);
    }
    return 0;
}
