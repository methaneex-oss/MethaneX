#include "jarvis/core/cognitive_agent.hpp"

#include <algorithm>
#include <cmath>
#include <exception>
#include <stdexcept>
#include <utility>

namespace jarvis::core {

CognitiveAgent::CognitiveAgent(Brain& brain, CognitiveEnvironment environment,
                               CognitiveAgentConfig config)
    : brain_(brain), environment_(std::move(environment)), config_(std::move(config)),
      cycle_(brain) {}

CognitiveAgentStepResult CognitiveAgent::step() {
    CognitiveAgentStepResult result;
    try {
        if (!environment_.observe || !environment_.available_actions ||
            !environment_.execute || !environment_.verify) {
            result.cognition.status = CognitiveCycleStatus::failed;
            result.cognition.error = "cognitive_environment_missing_required_callback";
            result.terminal = true;
            return result;
        }

        result.observation = pending_observation_.has_value()
            ? std::move(*pending_observation_) : environment_.observe();
        pending_observation_.reset();

        CognitiveCycleInput input;
        input.observation = result.observation;
        input.candidate_actions = environment_.available_actions();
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
                result.execution = brain_.execute_action(
                    *permitted, environment_.execute, environment_.verify, {},
                    config_.authorization);

                // Only an executed side effect warrants a post-action observation.
                // Cache it before reward/learning callbacks so a callback failure
                // cannot cause the next call to silently discard the real state.
                if (result.execution->executed) {
                    Event after = environment_.observe();
                    result.next_observation = after;
                    pending_observation_ = after;
                    if (environment_.reward) {
                        const double measured = environment_.reward(
                            result.observation, *result.execution, after);
                        if (!std::isfinite(measured) || measured < -1.0 || measured > 1.0) {
                            throw std::runtime_error("environment_reward_must_be_finite_and_within_minus_one_to_one");
                        }
                        result.reward = measured;
                        result.reward_measured = true;
                    }

                    // Prediction outcomes are grounded in the environment's measured
                    // next state. Missing fields are not fabricated or treated as
                    // negative evidence. Each prediction is resolved at most once.
                    for (const auto& prediction : result.cognition.context.predictions) {
                        if (prediction.key.empty() || prediction.learning_key.empty()) continue;
                        const auto actual = after.data.find(prediction.learning_key);
                        if (actual == after.data.end()) continue;
                        auto feedback = cycle_.process_outcome(
                            prediction.key, actual->second, std::nullopt, result.reward);
                        if (feedback.prediction_resolved) result.feedback.push_back(std::move(feedback));
                    }
                    if (result.reward_measured) {
                        result.action_outcome_updated = brain_.record_action_outcome(
                            result.execution->action.name, result.reward);
                        result.attention_updated = brain_.feedback_attention(
                            result.cognition.context.observation.event.sequence, result.reward);
                    }
                }
            }
        }

        result.terminal = environment_.terminal && environment_.terminal();
    } catch (const std::exception& error) {
        result.cognition.status = CognitiveCycleStatus::failed;
        result.cognition.error = error.what();
        result.terminal = true;
    } catch (...) {
        result.cognition.status = CognitiveCycleStatus::failed;
        result.cognition.error = "unknown_cognitive_agent_failure";
        result.terminal = true;
    }
    return result;
}

CognitiveAgentEpisodeResult CognitiveAgent::run_episode(std::size_t maximum_steps) {
    CognitiveAgentEpisodeResult episode;
    // A new episode begins from the environment's current state, not the
    // terminal observation cached by the preceding episode.
    pending_observation_.reset();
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

} // namespace jarvis::core
