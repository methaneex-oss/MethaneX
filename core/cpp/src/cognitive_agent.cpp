#include "jarvis/core/cognitive_agent.hpp"

#include <algorithm>
#include <cmath>
#include <exception>
#include <stdexcept>
#include <utility>
#include <unordered_map>
#include <unordered_set>

namespace jarvis::core {
namespace {

void remove_evaluation_checkpoint_files(const std::filesystem::path& path) noexcept {
    if (path.empty()) return;
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
    ignored.clear();
    std::filesystem::remove(path.string() + ".meta", ignored);
    ignored.clear();
    // Evaluation checkpoint names are unique and private to the session. Once
    // their Brain instances are destroyed, their stable lock sidecars can be
    // removed safely; production journal lock files remain persistent.
    std::filesystem::remove(path.string() + ".lock", ignored);
}

class EvaluationCheckpointCleanup {
public:
    explicit EvaluationCheckpointCleanup(std::filesystem::path path)
        : path_(std::move(path)) {}
    ~EvaluationCheckpointCleanup() { cleanup(); }
    void cleanup() noexcept {
        if (path_.empty()) return;
        remove_evaluation_checkpoint_files(path_);
        path_.clear();
    }
    EvaluationCheckpointCleanup(const EvaluationCheckpointCleanup&) = delete;
    EvaluationCheckpointCleanup& operator=(const EvaluationCheckpointCleanup&) = delete;
private:
    std::filesystem::path path_;
};

} // namespace

CognitiveAgent::CognitiveAgent(Brain& brain, CognitiveEnvironment environment,
                               CognitiveAgentConfig config)
    : brain_(brain), environment_(std::move(environment)), config_(std::move(config)),
      cycle_(brain) {}

CognitiveAgentStepResult CognitiveAgent::step() {
    CognitiveAgentStepResult result;
    std::optional<Event> unjournaled_after_action;
    try {
        const bool capability_path_ready = config_.capability_registry &&
            environment_.capability_input && environment_.capability_provider;
        if (!environment_.observe ||
            (!environment_.available_actions && !capability_path_ready) ||
            ((!environment_.execute || !environment_.verify) && !capability_path_ready)) {
            result.cognition.status = CognitiveCycleStatus::failed;
            result.cognition.error = "cognitive_environment_missing_required_callback";
            result.terminal = true;
            return result;
        }

        std::unordered_map<std::string, CapabilityDescriptor> generated_capabilities;
        std::unordered_map<std::string, CapabilityProvider> capability_providers;
        std::unordered_set<std::string> candidate_names;

        CognitiveCycleInput input;
        if (pending_observation_.has_value()) {
            input.recorded_observation = std::move(*pending_observation_);
            result.observation = input.recorded_observation->event;
            pending_observation_.reset();
        } else {
            result.observation = environment_.observe();
        }
        input.observation = result.observation;
        input.candidate_actions = environment_.available_actions
            ? environment_.available_actions() : std::vector<CandidateAction>{};

        if (config_.capability_registry) {
            const auto registered = config_.capability_registry->discover(
                CapabilityAvailability::unavailable);
            std::unordered_set<std::string> registered_ids;
            for (const auto& capability : registered) {
                registered_ids.insert(capability.id);
            }
            // Environment-provided candidates cannot shadow a registered
            // capability ID and bypass its descriptor permissions/risk.
            input.candidate_actions.erase(
                std::remove_if(input.candidate_actions.begin(), input.candidate_actions.end(),
                    [&](const CandidateAction& action) {
                        return registered_ids.contains(action.name);
                    }),
                input.candidate_actions.end());
        }
        for (const auto& action : input.candidate_actions) candidate_names.insert(action.name);

        if (capability_path_ready) {
            std::vector<CapabilityDescriptor> available;
            for (const auto& capability : config_.capability_registry->discover(
                     CapabilityAvailability::unavailable)) {
                if (capability.availability == CapabilityAvailability::available) {
                    available.push_back(capability);
                }
            }
            const auto evaluated = brain_.evaluate_capabilities(
                available, config_.capability_constraints);
            for (const auto& candidate : evaluated) {
                const auto& capability = candidate.capability;
                if (!candidate.eligible || capability.id.empty() ||
                    candidate_names.contains(capability.id)) continue;

                auto provider = environment_.capability_provider(capability);
                if (provider.capability_id != capability.id || !provider.execute) continue;

                const double risk = static_cast<double>(
                    static_cast<std::uint8_t>(capability.risk)) / 3.0;
                input.candidate_actions.push_back(CandidateAction{
                    capability.id,
                    candidate.score,
                    0.0,
                    risk,
                    capability.reversible ? 1.0 : 0.0,
                    capability.estimated_cost,
                    0.0,
                    0.0,
                    DecisionOutcome::act,
                    capability.permissions});
                candidate_names.insert(capability.id);
                generated_capabilities.emplace(capability.id, capability);
                capability_providers.emplace(capability.id, std::move(provider));
            }
        }

        input.goal_id = config_.goal_id;
        input.planning_horizon = config_.planning_horizon;
        input.memory_limit = config_.memory_limit;
        input.reasoning_steps = config_.reasoning_steps;
        input.resource_budget = config_.resource_budget;
        input.deadline_pressure = config_.deadline_pressure;
        input.action_constraints = config_.action_constraints;
        result.cognition = cycle_.run(input);

        if (result.cognition.status == CognitiveCycleStatus::completed) {
            const auto permitted = std::find_if(
                result.cognition.context.action_assessments.begin(),
                result.cognition.context.action_assessments.end(),
                [](const ActionAssessment& assessment) { return assessment.permitted; });

            if (permitted != result.cognition.context.action_assessments.end()) {
                const auto execute = [&](const CandidateAction& action) {
                    const auto capability = generated_capabilities.find(action.name);
                    if (capability == generated_capabilities.end()) {
                        return environment_.execute && environment_.execute(action);
                    }
                    const auto provider = capability_providers.find(action.name);
                    if (provider == capability_providers.end()) return false;

                    // Discovery and execution are separated by planning. Re-read
                    // the registry at the execution boundary so a revoked or
                    // materially changed capability cannot run from a stale snapshot.
                    const auto current = config_.capability_registry
                        ? config_.capability_registry->find(action.name) : std::nullopt;
                    const auto& discovered = capability->second;
                    if (!current ||
                        current->id != discovered.id ||
                        current->name != discovered.name ||
                        current->description != discovered.description ||
                        current->input_schema != discovered.input_schema ||
                        current->output_schema != discovered.output_schema ||
                        current->permissions != discovered.permissions ||
                        current->estimated_cost != discovered.estimated_cost ||
                        current->risk != discovered.risk ||
                        current->reliability != discovered.reliability ||
                        current->availability != CapabilityAvailability::available ||
                        current->reversible != discovered.reversible) {
                        return false;
                    }

                    const std::string payload = environment_.capability_input(
                        capability->second, result.observation,
                        result.cognition.context.selected_goal);
                    result.capability_execution = brain_.execute_capability(
                        capability->second, payload,
                        config_.authorization.granted_permissions,
                        config_.authorization.maximum_risk, provider->second,
                        config_.learn_from_outcomes);
                    return result.capability_execution->status ==
                           CapabilityExecutionStatus::succeeded;
                };
                const auto verify = [&](const CandidateAction& action) {
                    if (generated_capabilities.contains(action.name)) {
                        return result.capability_execution.has_value() &&
                            result.capability_execution->capability_id == action.name &&
                            result.capability_execution->status ==
                                CapabilityExecutionStatus::succeeded;
                    }
                    return environment_.verify && environment_.verify(action);
                };
                result.execution = brain_.execute_action(
                    *permitted, execute, verify, {}, config_.authorization,
                    config_.learn_from_outcomes);
                if (generated_capabilities.contains(permitted->action.name) &&
                    (!result.execution->executed || !result.execution->verified)) {
                    throw std::runtime_error("capability_action_execution_not_verified");
                }

                if (result.execution->executed) {
                    Event after = environment_.observe();
                    result.next_observation = after;
                    unjournaled_after_action = after;

                    if (environment_.reward) {
                        const double measured = environment_.reward(
                            result.observation, *result.execution, after);
                        if (!std::isfinite(measured) || measured < -1.0 || measured > 1.0) {
                            throw std::runtime_error("environment_reward_must_be_finite_and_within_minus_one_to_one");
                        }
                        result.reward = measured;
                        result.reward_measured = true;
                    }

                    // Resolve only predictions whose stable keys are explicitly
                    // present in the measured post-action state.
                    if (config_.learn_from_outcomes) for (const auto& prediction : result.cognition.context.predictions) {
                        if (prediction.key.empty() || prediction.learning_key.empty()) continue;
                        const auto actual = after.data.find(prediction.learning_key);
                        if (actual == after.data.end()) continue;
                        auto feedback = cycle_.process_outcome(
                            prediction.key, actual->second, std::nullopt, result.reward);
                        if (feedback.prediction_resolved) result.feedback.push_back(std::move(feedback));
                    }

                    if (result.reward_measured && config_.learn_from_outcomes) {
                        result.action_outcome_updated = brain_.record_action_outcome(
                            result.execution->action.name, result.reward,
                            result.observation.data);
                        result.attention_updated = brain_.feedback_attention(
                            result.cognition.context.observation.event.sequence, result.reward);
                        if (!result.action_outcome_updated || !result.attention_updated) {
                            throw std::runtime_error("measured_reward_feedback_persistence_failed");
                        }
                    }

                    // Journal the resulting state now, including terminal outcomes.
                    // The next cycle consumes this exact Observation without adding
                    // it to memory a second time.
                    auto recorded = brain_.observe(std::move(after));
                    result.next_observation = recorded.event;
                    pending_observation_ = std::move(recorded);
                    unjournaled_after_action.reset();
                }
            }
        }

        result.terminal = environment_.terminal && environment_.terminal();
    } catch (const std::exception& error) {
        if (unjournaled_after_action.has_value()) {
            try {
                auto recorded = brain_.observe(std::move(*unjournaled_after_action));
                result.next_observation = recorded.event;
                pending_observation_ = std::move(recorded);
            } catch (...) {
                // Preserve the original environment/learning failure in the result.
            }
        }
        result.cognition.status = CognitiveCycleStatus::failed;
        result.cognition.error = error.what();
        result.terminal = true;
    } catch (...) {
        if (unjournaled_after_action.has_value()) {
            try {
                auto recorded = brain_.observe(std::move(*unjournaled_after_action));
                result.next_observation = recorded.event;
                pending_observation_ = std::move(recorded);
            } catch (...) {
                // Preserve the original failure classification.
            }
        }
        result.cognition.status = CognitiveCycleStatus::failed;
        result.cognition.error = "unknown_cognitive_agent_failure";
        result.terminal = true;
    }
    return result;
}

CognitiveAgentEpisodeResult CognitiveAgent::run_episode(std::size_t maximum_steps) {
    CognitiveAgentEpisodeResult episode;
    // A new episode begins from the environment's reset state, not the terminal
    // observation cached by the preceding episode. The prior terminal observation
    // has already been journaled before this cache is discarded.
    pending_observation_.reset();
    if (environment_.reset) {
        try {
            environment_.reset();
        } catch (const std::exception& error) {
            episode.error = error.what();
            return episode;
        } catch (...) {
            episode.error = "cognitive_environment_reset_failed";
            return episode;
        }
    }
    if (maximum_steps == 0) {
        episode.step_limit_reached = true;
        return episode;
    }

    episode.steps.reserve(maximum_steps);
    for (std::size_t index = 0; index < maximum_steps; ++index) {
        auto step_result = step();
        if (step_result.cognition.status == CognitiveCycleStatus::failed) {
            episode.error = step_result.cognition.error;
            break;
        }
        episode.total_reward += step_result.reward;
        if (!std::isfinite(episode.total_reward)) {
            episode.error = "cognitive_episode_reward_overflow";
            break;
        }
        episode.terminal = step_result.terminal;
        episode.steps.push_back(std::move(step_result));
        if (episode.terminal) break;
    }

    episode.step_limit_reached = !episode.terminal && episode.error.empty() &&
                                 episode.steps.size() == maximum_steps;
    return episode;
}

CognitiveTrainingResult CognitiveAgent::train(
    std::size_t episodes, std::size_t maximum_steps_per_episode) {
    CognitiveTrainingResult training;
    if (episodes == 0 || maximum_steps_per_episode == 0) {
        training.error = "training_requires_nonzero_episode_and_step_limits";
        return training;
    }
    if (!config_.learn_from_outcomes) {
        training.error = "training_requires_outcome_learning_enabled";
        return training;
    }
    if (!environment_.reward) {
        training.error = "training_requires_measured_environment_reward";
        return training;
    }
    if (episodes > 1 && !environment_.reset) {
        training.error = "multi_episode_training_requires_environment_reset";
        return training;
    }

    training.episodes.reserve(episodes);
    double reward_sum = 0.0;
    bool has_best = false;
    for (std::size_t index = 0; index < episodes; ++index) {
        auto episode = run_episode(maximum_steps_per_episode);
        if (!episode.error.empty()) {
            training.error = episode.error;
            ++training.failed_episodes;
            training.episodes.push_back(std::move(episode));
            break;
        }
        const bool has_measured_verified_action = std::any_of(
            episode.steps.begin(), episode.steps.end(), [](const CognitiveAgentStepResult& step) {
                return step.execution.has_value() && step.execution->executed &&
                       step.execution->verified && step.reward_measured;
            });
        if (!has_measured_verified_action) {
            episode.error = "cognitive_training_episode_missing_verified_measured_outcome";
            training.error = episode.error;
            ++training.failed_episodes;
            training.episodes.push_back(std::move(episode));
            break;
        }

        reward_sum += episode.total_reward;
        if (!std::isfinite(reward_sum)) {
            training.error = "cognitive_training_reward_overflow";
            ++training.failed_episodes;
            training.episodes.push_back(std::move(episode));
            break;
        }
        if (!has_best || episode.total_reward > training.best_reward) {
            training.best_reward = episode.total_reward;
            has_best = true;
        }
        ++training.completed_episodes;
        training.episodes.push_back(std::move(episode));
    }

    if (training.completed_episodes != 0) {
        training.mean_reward = reward_sum /
            static_cast<double>(training.completed_episodes);
    }
    return training;
}


CognitiveEvaluationSession::CognitiveEvaluationSession(
    Brain& training_brain,
    std::filesystem::path evaluation_checkpoint,
    CognitiveEnvironment environment,
    CognitiveAgentConfig config)
    : evaluation_brain_(training_brain.fork_for_evaluation(evaluation_checkpoint)),
      evaluation_checkpoint_(std::move(evaluation_checkpoint)),
      environment_(std::move(environment)),
      config_(std::move(config)) {
    if (!evaluation_brain_) error_ = "evaluation_checkpoint_fork_failed";
}

CognitiveEvaluationSession::~CognitiveEvaluationSession() {
    // A failed fork does not transfer ownership of the caller's checkpoint
    // path. Preserve any pre-existing path unless this session created a Brain.
    if (!evaluation_brain_) return;
    // Release every Memory lock before unlinking the private checkpoint files.
    evaluation_brain_.reset();
    remove_evaluation_checkpoint_files(evaluation_checkpoint_);
}

CognitiveTrainingResult CognitiveEvaluationSession::run(
    std::size_t episodes, std::size_t maximum_steps_per_episode) {
    CognitiveTrainingResult result;
    if (!evaluation_brain_) {
        result.error = error_.empty() ? "evaluation_session_not_ready" : error_;
        return result;
    }
    if (episodes == 0 || maximum_steps_per_episode == 0) {
        result.error = "evaluation_requires_nonzero_episode_and_step_limits";
        return result;
    }
    if (!environment_.reward || !environment_.reset) {
        result.error = "evaluation_requires_measured_reward_and_environment_reset";
        return result;
    }

    result.episodes.reserve(episodes);
    double reward_sum = 0.0;
    bool has_best = false;
    CognitiveAgentConfig evaluation_config = config_;
    evaluation_config.learn_from_outcomes = false;

    for (std::size_t index = 0; index < episodes; ++index) {
        const auto episode_path = std::filesystem::path(
            evaluation_checkpoint_.string() + ".run." + std::to_string(run_sequence_) +
            ".episode." + std::to_string(index));
        // Declared before episode_brain so stack unwinding destroys the Brain
        // (and releases its file handles) before deleting the private sidecars.
        EvaluationCheckpointCleanup episode_cleanup(episode_path);
        auto episode_brain = evaluation_brain_->fork_for_evaluation(episode_path);
        if (!episode_brain) {
            result.error = "evaluation_episode_checkpoint_fork_failed";
            ++result.failed_episodes;
            break;
        }

        CognitiveAgentEpisodeResult episode;
        {
            CognitiveAgent evaluator(*episode_brain, environment_, evaluation_config);
            episode = evaluator.run_episode(maximum_steps_per_episode);
        }
        episode_brain.reset();
        episode_cleanup.cleanup();

        bool measured = !episode.steps.empty();
        for (const auto& step : episode.steps) {
            if (!step.execution.has_value() || !step.execution->executed ||
                !step.execution->verified || !step.reward_measured) {
                measured = false;
                break;
            }
        }

        if (!episode.error.empty() || !measured) {
            result.error = !episode.error.empty()
                ? episode.error : "evaluation_episode_missing_verified_measured_outcome";
            ++result.failed_episodes;
            result.episodes.push_back(std::move(episode));
            break;
        }

        reward_sum += episode.total_reward;
        if (!std::isfinite(reward_sum)) {
            result.error = "evaluation_reward_overflow";
            ++result.failed_episodes;
            result.episodes.push_back(std::move(episode));
            break;
        }
        if (!has_best || episode.total_reward > result.best_reward) {
            result.best_reward = episode.total_reward;
            has_best = true;
        }
        ++result.completed_episodes;
        result.episodes.push_back(std::move(episode));
    }

    ++run_sequence_;
    if (result.completed_episodes != 0) {
        result.mean_reward = reward_sum / static_cast<double>(result.completed_episodes);
    }
    return result;
}

} // namespace jarvis::core
