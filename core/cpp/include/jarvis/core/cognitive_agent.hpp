#pragma once

#include "cognitive_cycle.hpp"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace jarvis::core {

// The environment owns real observations, available actions, side effects and
// outcome measurement. The Brain owns cognition, ranking, authorization checks,
// persistent experience and learning. This boundary deliberately contains no
// task-specific state mapping or built-in reward function.
//
// Trust boundary: these callbacks are arbitrary in-process C++ callables. When
// used by CognitiveEvaluationSession, they MUST NOT capture or mutate the source
// training Brain (directly or through another alias). The evaluation session
// isolates its own Brain/journal and disables built-in outcome reinforcement;
// it cannot sandbox side effects performed by callback closures.
struct CognitiveEnvironment {
    std::function<void()> reset;
    std::function<Event()> observe;
    std::function<std::vector<CandidateAction>()> available_actions;
    // Capability input is prepared by the environment adapter; capability
    // discovery, eligibility, action construction and ranking are Brain-owned.
    std::function<std::string(const CapabilityDescriptor&, const Event&, const Goal&)> capability_input;
    std::function<CapabilityProvider(const CapabilityDescriptor&)> capability_provider;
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
    std::shared_ptr<CapabilityRegistry> capability_registry;
    CapabilityConstraints capability_constraints{};
    // Disable all outcome/reward reinforcement during held-out evaluation.
    bool learn_from_outcomes{true};
};

struct CognitiveAgentStepResult {
    Event observation;
    std::optional<Event> next_observation;
    CognitiveCycleResult cognition;
    std::optional<ActionExecutionResult> execution;
    std::optional<CapabilityExecutionResult> capability_execution;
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
// the same Brain/journal; run_episode invokes the environment reset callback.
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

// Owns an isolated checkpoint fork and runs evaluation episodes against that
// fork. Built-in cognition, episode observations, audit events and disabled
// reinforcement are confined to the evaluation copy. This is conditional on the
// CognitiveEnvironment trust contract above: arbitrary callback captures are
// not sandboxed and can still mutate external state, including the source Brain.
class CognitiveEvaluationSession {
public:
    CognitiveEvaluationSession(Brain& training_brain,
                               std::filesystem::path evaluation_checkpoint,
                               CognitiveEnvironment environment,
                               CognitiveAgentConfig config = {});
    ~CognitiveEvaluationSession();

    bool ready() const noexcept { return static_cast<bool>(evaluation_brain_); }
    const std::string& error() const noexcept { return error_; }
    CognitiveTrainingResult run(std::size_t episodes,
                                std::size_t maximum_steps_per_episode);
    const Brain* evaluation_brain() const noexcept { return evaluation_brain_.get(); }

private:
    std::unique_ptr<Brain> evaluation_brain_;
    std::filesystem::path evaluation_checkpoint_;
    std::uint64_t run_sequence_{0};
    CognitiveEnvironment environment_;
    CognitiveAgentConfig config_;
    std::string error_;
};

} // namespace jarvis::core
