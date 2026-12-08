#pragma once

#include "cognitive_cycle.hpp"

#include <cstddef>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace jarvis::core {

// The environment owns real observations, available actions, side effects and
// outcome measurement. The Brain owns cognition, ranking, authorization checks,
// persistent experience and learning. This boundary deliberately contains no
// task-specific state mapping or built-in reward function.
struct CognitiveEnvironment {
    std::function<void()> reset;
    std::function<Event()> observe;
    std::function<std::vector<CandidateAction>()> available_actions;
    std::function<bool(const CandidateAction&)> execute;
    std::function<bool(const CandidateAction&)> verify;
    // Measured reward for the transition, constrained to [-1,1].
    std::function<double(const Event&, const ActionExecutionResult&, const Event&)> reward;
    std::function<bool()> terminal;
};

struct CognitiveAgentConfig {
    std::optional<std::string> goal_id;
    std::size_t planning_horizon{1};
    std::size_t memory_limit{16};
    std::size_t reasoning_steps{8};
    double resource_budget{0.0};
    double deadline_pressure{0.0};
    ActionConstraints action_constraints{};
    ActionAuthorizationContext authorization{};
};

struct CognitiveAgentStepResult {
    Event observation;
    std::optional<Event> next_observation;
    CognitiveCycleResult cognition;
    std::optional<ActionExecutionResult> execution;
    std::vector<CognitiveFeedbackResult> feedback;
    double reward{0.0};
    bool reward_measured{false};
    bool action_outcome_updated{false};
    bool attention_updated{false};
    bool terminal{false};
};

struct CognitiveAgentEpisodeResult {
    std::vector<CognitiveAgentStepResult> steps;
    double total_reward{0.0};
    bool terminal{false};
    bool step_limit_reached{false};
    std::string error;
};

struct CognitiveTrainingResult {
    std::vector<CognitiveAgentEpisodeResult> episodes;
    double mean_reward{0.0};
    double best_reward{0.0};
    std::size_t completed_episodes{0};
    std::size_t failed_episodes{0};
    std::string error;
};

// Synchronous closed-loop controller. Call from one owning thread per agent;
// Brain itself retains its internal synchronization. Repeated episodes reuse
// the same Brain/journal, while callers must reset their environment explicitly.
class CognitiveAgent {
public:
    CognitiveAgent(Brain& brain, CognitiveEnvironment environment,
                   CognitiveAgentConfig config = {});

    CognitiveAgentStepResult step();
    CognitiveAgentEpisodeResult run_episode(std::size_t maximum_steps);
    CognitiveTrainingResult train(std::size_t episodes, std::size_t maximum_steps_per_episode);

private:
    Brain& brain_;
    CognitiveEnvironment environment_;
    CognitiveAgentConfig config_;
    CognitiveCycle cycle_;
    std::optional<Observation> pending_observation_;
};

} // namespace jarvis::core
