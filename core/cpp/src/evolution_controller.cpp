#include "jarvis/core/evolution_controller.hpp"
#include "jarvis/core/evolution_rollback.hpp"

#include <cmath>


namespace jarvis::core {
namespace {
bool matches_evaluation(const EvolutionHistoryRecord& record,
                        const EvolutionExperiment& experiment) noexcept {
    return record.action == EvolutionRecordAction::Evaluated &&
           record.experiment_id == experiment.id &&
           record.parameter_key == experiment.proposal.key &&
           record.outcome == experiment.outcome &&
           record.baseline_fitness == experiment.baseline_fitness &&
           record.candidate_fitness == experiment.candidate_fitness &&
           record.confidence == experiment.confidence &&
           record.proposal_current == experiment.proposal.current &&
           record.proposal_value == experiment.proposal.proposed &&
           record.expected_gain == experiment.proposal.expected_gain &&
           record.minimum_improvement == experiment.minimum_improvement &&
           record.proposal_confidence == experiment.proposal.confidence;
}
}

EvolutionController::EvolutionController(EvolutionModel& model, EvolutionHistory& history,
                                         EvolutionSafetyPolicy policy)
    : model_(model), history_(history), policy_(policy), canary_{}, adoption_journal_{} {}

bool EvolutionController::record_evaluation(const EvolutionExperiment& experiment) {
    if (experiment.id.empty() || experiment.proposal.key.empty() || !experiment.candidate_executed ||
        experiment.outcome == ExperimentOutcome::Pending || experiment.outcome == ExperimentOutcome::Invalid ||
        !std::isfinite(experiment.baseline_fitness) || !std::isfinite(experiment.candidate_fitness) ||
        !std::isfinite(experiment.confidence) || experiment.confidence < 0.0 || experiment.confidence > 1.0 ||
        !std::isfinite(experiment.proposal.current) || !std::isfinite(experiment.proposal.proposed) ||
        !std::isfinite(experiment.proposal.expected_gain) ||
        !std::isfinite(experiment.proposal.confidence) || experiment.proposal.confidence < 0.0 ||
        experiment.proposal.confidence > 1.0 ||
        !std::isfinite(experiment.minimum_improvement) || experiment.minimum_improvement < 0.0) return false;

    EvolutionExperiment verified = experiment;
    if (EvolutionExperimentEngine::evaluate(verified) != experiment.outcome) return false;

    const auto existing = history_.for_experiment(experiment.id);
    if (!existing.empty()) return existing.size() == 1 && matches_evaluation(existing.front(), experiment);
    if (!adoption_journal_.stage(experiment)) return false;
    const bool recorded = history_.append(EvolutionHistoryRecord{
        experiment.id, experiment.proposal.key, EvolutionRecordAction::Evaluated,
        experiment.outcome, experiment.baseline_fitness, experiment.candidate_fitness,
        experiment.confidence, 0, "evaluation", {}, experiment.proposal.current,
        experiment.proposal.proposed, experiment.proposal.expected_gain,
        experiment.minimum_improvement, experiment.proposal.confidence});
    if (!recorded) adoption_journal_.reject(experiment.id, "evaluation_history_failed");
    return recorded;
}

bool EvolutionController::adopt(EvolutionExperiment& experiment) {
    if (!experiment.candidate_executed) return false;
    EvolutionExperiment verified = experiment;
    if (EvolutionExperimentEngine::evaluate(verified) != experiment.outcome) return false;
    const auto evaluations = history_.for_experiment(experiment.id);
    if (evaluations.size() != 1 || !matches_evaluation(evaluations.front(), experiment)) return false;
    if (!adoption_journal_.stage(experiment)) return false;
    if (!EvolutionSafetyGate::approve(experiment, policy_)) {
        adoption_journal_.reject(experiment.id, "safety_gate_rejected");
        history_.append(EvolutionHistoryRecord{
            experiment.id, experiment.proposal.key, EvolutionRecordAction::Rejected,
            experiment.outcome, experiment.baseline_fitness, experiment.candidate_fitness,
            experiment.confidence, 0, "safety_gate_rejected", {}});
        return false;
    }
    if (!model_.adopt(experiment.proposal)) {
        adoption_journal_.reject(experiment.id, "model_adoption_failed");
        return false;
    }
    if (!adoption_journal_.commit(experiment.id, "adopted")) {
        model_.rollback(experiment.proposal.key);
        adoption_journal_.reject(experiment.id, "adoption_commit_failed");
        return false;
    }

    const bool recorded = history_.append(EvolutionHistoryRecord{
        experiment.id, experiment.proposal.key, EvolutionRecordAction::Adopted,
        experiment.outcome, experiment.baseline_fitness, experiment.candidate_fitness,
        experiment.confidence, 0, "adopted", {}});
    if (!recorded) {
        model_.rollback(experiment.proposal.key);
        adoption_journal_.rollback(experiment.id, "adoption_history_failed");
        return false;
    }

    canary_.reset();
    canary_.observe(CanaryObservation{experiment.baseline_fitness, experiment.candidate_fitness});
    return true;
}

CanaryDecision EvolutionController::observe_canary(const std::string& parameter_key,
                                                   const std::string& experiment_id,
                                                   const CanaryObservation& observation) {
    const auto decision = canary_.observe(observation);
    if (EvolutionRollback::should_rollback(decision)) {
        rollback(parameter_key, experiment_id, decision.reason, decision.mean_delta);
    }
    return decision;
}

bool EvolutionController::rollback(const std::string& parameter_key,
                                    const std::string& experiment_id,
                                    const std::string& reason,
                                    double observed_delta) {
    if (parameter_key.empty() || experiment_id.empty() || !std::isfinite(observed_delta)) return false;
    const auto adoption = adoption_journal_.get(experiment_id);
    if (!adoption.has_value() || adoption->state != AdoptionState::Adopted ||
        adoption->parameter_key != parameter_key) return false;
    if (!model_.rollback(parameter_key)) return false;
    const bool journaled = adoption_journal_.rollback(experiment_id, reason);
    const bool recorded = history_.append(EvolutionHistoryRecord{
        experiment_id, parameter_key, EvolutionRecordAction::RolledBack,
        ExperimentOutcome::Degraded, 0.0, observed_delta, 0.0, 0,
        reason, experiment_id});
    return journaled && recorded;
}

} // namespace jarvis::core
