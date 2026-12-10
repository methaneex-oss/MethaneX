#pragma once

#include "event.hpp"
#include "representation.hpp"
#include "memory.hpp"
#include "world_model.hpp"
#include "cognition.hpp"
#include "association_model.hpp"
#include "causal_model.hpp"
#include "decision.hpp"
#include "action_model.hpp"
#include "contextual_action_value.hpp"
#include "action_execution.hpp"
#include "capability_evaluator.hpp"
#include "capability_execution.hpp"
#include "adaptation.hpp"
#include "learning_loop.hpp"
#include "attention.hpp"
#include "attention_state.hpp"
#include "threat.hpp"
#include "resilience.hpp"
#include "evolution.hpp"
#include "evolution_experiment.hpp"
#include "evolution_controller.hpp"
#include "planning.hpp"
#include "reflection.hpp"
#include "knowledge.hpp"
#include "self_model.hpp"
#include "self_state.hpp"
#include "self_testing.hpp"
#include "goals.hpp"
#include "intent.hpp"
#include "strategy.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <limits>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace jarvis::core {

struct BrainState {
    std::uint64_t cycle{0};
    std::uint64_t events_seen{0};
    double novelty{0.0};
    double attention{0.0};
    double threat{0.0};
};

struct BrainSnapshot {
    BrainState state{};
    SelfState self_state{};
    std::vector<Belief> beliefs;
    std::vector<Prediction> predictions;
    std::vector<CausalLink> causal_links;
    std::vector<Goal> goals;
};

class Brain {
public:
    explicit Brain(std::filesystem::path journal_path = "data/brain/continuity.bin");
    Observation observe(Event event);
    double learn(const Evidence& evidence);
    LearningCycle learn_from_prediction(const std::string& key, const Scalar& actual, double fitness) {
        std::unique_lock lock(mutex_);
        LearningCycle cycle{};
        if (key.empty() || !std::isfinite(fitness)) return cycle;
        const auto prediction_it = predictions_.find(key);
        if (prediction_it == predictions_.end() || prediction_it->second.resolved) return cycle;

        const std::string& learning_key = prediction_it->second.learning_key.empty()
            ? key : prediction_it->second.learning_key;
        const auto predicted_number = scalar_numeric_value(prediction_it->second.predicted);
        const auto observed_number = scalar_numeric_value(actual);
        if ((predicted_number.has_value() && !std::isfinite(*predicted_number)) ||
            (observed_number.has_value() && !std::isfinite(*observed_number))) return cycle;

        // Integer and floating-point Scalars are both numeric evidence. Other
        // variants remain categorical and are never silently coerced.
        double error = scalar_equivalent(prediction_it->second.predicted, actual) ? 0.0 : 1.0;
        if (predicted_number.has_value() && observed_number.has_value()) {
            error = normalized_prediction_error(*predicted_number, *observed_number);
        }

        const auto now_ns = []() noexcept {
            return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count());
        };
        const double bounded_fitness = std::clamp(fitness, -1.0, 1.0);
        Event outcome{0, now_ns(), "brain", "prediction_outcome",
                      {{"key", key}, {"learning_key", learning_key},
                       {"actual", actual}, {"error", error},
                       {"fitness", bounded_fitness}}};
        outcome.sequence = memory_.append(outcome);
        if (outcome.sequence == 0) return cycle;
        prediction_it->second.resolved = true;
        prediction_it->second.error = error;
        record_prediction_error(learning_key, error);
        ++state_.events_seen;
        state_.cycle = outcome.sequence;

        if (predicted_number.has_value() && observed_number.has_value()) {
            cycle = learning_loop_.process(
                LearningFeedback{learning_key, *predicted_number, *observed_number, bounded_fitness},
                adaptation_, evolution_);
        } else {
            // Categorical predictions cannot update the numeric adaptive estimator,
            // but their explicitly supplied fitness still belongs to the evolution
            // model. The same value is journaled above and replayed on restart.
            evolution_.observe_fitness(learning_key, bounded_fitness);
            cycle.proposals = evolution_.propose();
        }

        sync_self_state();
        return cycle;
    }
    std::vector<Belief> beliefs() const;
    Prediction predict(std::string key, Scalar value, double confidence);
    Prediction predict(std::string key, Scalar value, double confidence,
                       std::string learning_key);
    bool resolve_prediction(const std::string& key, const Scalar& actual);
    std::vector<std::pair<std::string, Scalar>> simulate(const std::vector<Belief>& assumptions) const;
    SimulationResult simulate(const std::vector<Belief>& assumptions, std::size_t horizon) const;
    std::vector<Association> associations() const;
    std::vector<Association> associated_with(const std::string& key, double minimum_strength = 0.5) const;
    std::vector<CausalLink> causal_links() const;

    std::vector<Decision> choose(const std::vector<CandidateAction>& actions) const;

    Plan plan(const std::vector<CandidateAction>& actions, std::size_t horizon) const;
    Plan plan(const std::vector<CandidateAction>& actions, std::size_t horizon,
              const PlanningContext& context) const;
    std::vector<ActionAssessment> assess_actions(const std::vector<Decision>& decisions,
                                                  ActionConstraints constraints = {}) const;
    std::vector<CapabilityCandidate> evaluate_capabilities(
        const std::vector<CapabilityDescriptor>& capabilities,
        CapabilityConstraints constraints = {}) const;
    CapabilityExecutionResult execute_capability(
        const CapabilityDescriptor& capability,
        std::string input,
        std::vector<std::string> granted_permissions = {},
        double maximum_risk = 1.0,
        CapabilityProvider provider = {});
    ActionExecutionResult execute_action(const ActionAssessment& assessment,
                                          std::function<bool(const CandidateAction&)> execute,
                                          std::function<bool(const CandidateAction&)> verify,
                                          std::function<bool(const CandidateAction&)> rollback = {},
                                          ActionAuthorizationContext authorization = {},
                                          bool record_execution_feedback = true) {
        ActionExecutionRequest request{assessment, std::move(execute), std::move(verify), std::move(rollback), std::move(authorization)};
        const auto result = ActionExecutor{}.run(request);
        const double reliability = result.status == ActionExecutionStatus::verified ? 1.0 :
                                   result.status == ActionExecutionStatus::rolled_back ? 0.25 : 0.5;
        if (record_execution_feedback && !result.action.name.empty()) {
            learn(Evidence{"action_executor", "action." + result.action.name,
                           std::string(result.reason), reliability});
        }
        return result;
    }
    Reflection reflect() const;
    const KnowledgeMetric* knowledge_source(const std::string& source) const noexcept;
    const AdaptiveMetric* learning_metric(const std::string& key) const noexcept;
    double learning_confidence(const std::string& key) const noexcept;
    // Empirical error complement for reusing feedback across related predictions;
    // this is not a calibrated probability. No observations are treated neutrally.
    double prediction_reliability(const std::string& key) const noexcept;
    const StrategyParameter* evolution_parameter(const std::string& key) const noexcept {
        std::shared_lock lock(mutex_);
        return evolution_.parameter(key);
    }
    AttentionSignal attention() const;
    std::vector<AttentionContext> attention_focus(std::size_t limit = 8) const;
    AttentionPolicy attention_policy() const;
    bool feedback_attention(std::uint64_t observation_sequence, double reward);
    bool record_action_outcome(const std::string& action, double reward);
    bool record_action_outcome(const std::string& action, double reward,
                               const Attributes& context);
    double action_outcome_bias(const std::string& action) const noexcept;
    double action_outcome_bias(const std::string& action,
                               const Attributes& context) const noexcept;
    ContextualActionValueEstimate action_value_estimate(
        const std::string& action, const Attributes& context) const noexcept;
    ThreatAssessment threat() const;
    Intent intent() const {
        std::shared_lock lock(mutex_);
        return intent_model_.select(goals_model_.eligible(state_.cycle), threat_state_.score,
                                    self_state_model_.snapshot().uncertainty, state_.cycle);
    }
    StrategyContext strategy() const {
        std::shared_lock lock(mutex_);
        const auto self = self_state_model_.snapshot();
        const auto current_intent = intent_model_.select(goals_model_.eligible(state_.cycle),
                                                         threat_state_.score, self.uncertainty,
                                                         state_.cycle);
        return strategy_model_.formulate(current_intent, attention_state_,
                                         threat_state_.score, self.uncertainty);
    }
    std::vector<RecoveryPlan> recovery_options() const;
    bool isolate(const std::string& component);
    bool recover(const std::string& component, double restored_health);
    SelfTestReport self_test() const {
        std::shared_lock lock(mutex_);
        const auto history = memory_.all();
        std::vector<DiagnosticCheck> checks;
        checks.push_back(DiagnosticCheck{"journal", "sequence-monotonic", [history] {
            std::uint64_t previous = 0;
            for (const auto& event : history) {
                if (event.sequence == 0 || (previous != 0 && event.sequence <= previous)) return false;
                previous = event.sequence;
            }
            return true;
        }});
        checks.push_back(DiagnosticCheck{"journal", "state-event-count", [this, history] {
            return state_.events_seen == history.size();
        }});
        checks.push_back(DiagnosticCheck{"beliefs", "confidence-bounds", [this] {
            for (const auto& [_, belief] : beliefs_)
                if (!std::isfinite(belief.confidence) || belief.confidence < 0.0 || belief.confidence > 1.0) return false;
            return true;
        }});
        checks.push_back(DiagnosticCheck{"predictions", "prediction-consistency", [this] {
            for (const auto& [key, prediction] : predictions_)
                if (key.empty() || prediction.key != key || !std::isfinite(prediction.confidence) ||
                    prediction.confidence < 0.0 || prediction.confidence > 1.0 ||
                    (prediction.resolved && (prediction.error < 0.0 || prediction.error > 1.0))) return false;
            return true;
        }});
        checks.push_back(DiagnosticCheck{"self-model", "health-bounds", [this] {
            const auto health = self_model_.health();
            return std::isfinite(health.overall) && health.overall >= 0.0 && health.overall <= 1.0;
        }});
        checks.push_back(DiagnosticCheck{"cognition", "state-finiteness", [this] {
            return std::isfinite(state_.novelty) && std::isfinite(state_.attention) && std::isfinite(state_.threat);
        }});
        return self_testing_model_.run(checks);
    }
    SelfHealingResult self_heal(const std::string& component,
                                std::function<bool(const std::string&)> repair,
                                std::function<bool(const std::string&)> verify) {
        if (component.empty() || !repair || !verify) {
            return SelfHealingResult{component, HealingState::RecoveryFailed, "component and repair/verify callbacks are required"};
        }
        if (!isolate(component)) {
            return SelfHealingResult{component, HealingState::RecoveryFailed, "component could not be isolated"};
        }
        const auto result = self_testing_model_.heal(
            component,
            [&] { return repair(component); },
            [&] { return verify(component); });
        if (result.state != HealingState::Recovered) return result;
        if (!recover(component, 1.0)) {
            return SelfHealingResult{component, HealingState::RecoveryFailed, "repair verified but recovery state could not be restored"};
        }
        return result;
    }
    void register_evolution_parameter(std::string key, double initial);
    void observe_evolution_fitness(const std::string& key, double fitness);
    std::vector<EvolutionProposal> evolution_options() const;
    bool adopt_evolution(const EvolutionProposal& proposal);
    bool rollback_evolution(const std::string& key);
    bool adopt_evolution_experiment(EvolutionExperiment& experiment);
    CanaryDecision observe_evolution_canary(const std::string& parameter_key,
                                            const std::string& experiment_id,
                                            CanaryObservation observation);
    std::vector<EvolutionHistoryRecord> evolution_history() const;
    void observe_capability(std::string name, double availability, double performance);
    bool isolate_capability(const std::string& name);
    bool restore_capability(const std::string& name, double availability, double performance);

    bool create_goal(Goal goal);
    bool activate_goal(const std::string& id);
    bool update_goal_progress(const std::string& id, double progress);
    bool complete_goal(const std::string& id);
    bool abandon_goal(const std::string& id);
    bool set_goal_priority(const std::string& id, double priority);
    const Goal* goal(const std::string& id) const noexcept;
    std::vector<Goal> goals() const;
    std::vector<Goal> eligible_goals() const;

    const DecisionEngine& decision_engine() const noexcept { return decision_; }
    const ActionModel& action_model() const noexcept { return action_model_; }
    const SelfModel& self_model() const noexcept { return self_model_; }
    const SelfStateModel& self_state_model() const noexcept { return self_state_model_; }
    const WorldModel& world() const noexcept { return world_; }
    const Memory& memory() const noexcept { return memory_; }
    std::optional<PerceptualRepresentation> latest_perception() const;
    BrainSnapshot snapshot() const;
    BrainState state() const;

    // Reconstruct an isolated Brain from a consistent journal checkpoint.
    // All evaluation mutations are confined to the returned instance.
    std::unique_ptr<Brain> fork_for_evaluation(std::filesystem::path checkpoint_path) const;

private:
    struct PredictionReliabilityMetric {
        std::uint64_t observations{0};
        double mean_error{0.0};
    };

    static double compute_novelty(const Event& event, const std::vector<Event>& history);
    void replay(const Event& event);
    void record_prediction_error(const std::string& key, double error);
    void sync_self_state();
    bool append_goal_event(const Event& event);

    mutable std::shared_mutex mutex_;
    BrainState state_{};
    WorldModel world_{};
    Memory memory_;
    std::unordered_map<std::string, Event> last_observations_by_source_;
    std::unordered_map<std::string, Belief> beliefs_;
    std::unordered_map<std::string, Prediction> predictions_;
    std::unordered_map<std::string, PredictionReliabilityMetric> prediction_reliability_;
    AssociationModel association_{};
    CausalModel causal_{};
    DecisionEngine decision_{};
    ActionModel action_model_{};
    AdaptationModel adaptation_{};
    ContextualActionValueModel contextual_action_values_{};
    LearningLoop learning_loop_{};
    AttentionModel attention_model_{};
    ThreatModel threat_model_{};
    ResilienceModel resilience_{};
    EvolutionModel evolution_{};
    EvolutionHistory evolution_history_{};
    EvolutionController evolution_controller_;
    Planner planner_{};
    ReflectionModel reflection_model_{};
    KnowledgeModel knowledge_{};
    SelfModel self_model_{};
    SelfStateModel self_state_model_{};
    SelfTestingModel self_testing_model_{};
    GoalModel goals_model_{};
    IntentModel intent_model_{};
    StrategyModel strategy_model_{};
    AttentionSignal attention_state_{};
    AttentionState attention_focus_{};
    std::uint64_t attention_sequence_{0};
    std::unordered_set<std::uint64_t> attention_feedback_sequences_;
    ThreatAssessment threat_state_{};
};

} // namespace jarvis::core
