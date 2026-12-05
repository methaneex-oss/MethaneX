#include "jarvis/core/brain.hpp"

#include <cassert>
#include <filesystem>

using namespace jarvis::core;

int main() {
    const std::filesystem::path path = "evolution_brain_integration_test.bin";
    std::error_code ec;
    std::filesystem::remove(path, ec);

    {
        Brain brain(path);
        brain.register_evolution_parameter("planner.weight", 0.4);
        brain.observe_evolution_fitness("planner.weight", 0.9);
        brain.observe_evolution_fitness("planner.weight", 0.9);
        brain.observe(Event{0, 0, "test", "evolution_adopt",
                            {{"experiment_id", std::string("orphan-experiment")},
                             {"key", std::string("planner.weight")}, {"current", 0.4},
                             {"proposed", 0.95}, {"expected_gain", 0.55},
                             {"baseline", 0.70}, {"candidate", 0.95}, {"confidence", 0.99}}});
        const auto* unchanged = brain.evolution_parameter("planner.weight");
        assert(unchanged != nullptr && unchanged->value == unchanged->baseline);

        brain.observe(Event{0, 0, "test", "evolution_evaluated",
                            {{"experiment_id", std::string("forged-outcome")},
                             {"key", std::string("planner.weight")},
                             {"outcome", static_cast<std::int64_t>(ExperimentOutcome::Improved)},
                             {"baseline", 0.70}, {"candidate", 0.71}, {"confidence", 0.95},
                             {"proposal_current", 0.4}, {"proposal_value", 0.95},
                             {"expected_gain", 0.55}, {"minimum_improvement", 0.05},
                             {"proposal_confidence", 0.90}}});
        bool forged_evaluation_recorded = false;
        for (const auto& record : brain.evolution_history()) {
            if (record.experiment_id == "forged-outcome") forged_evaluation_recorded = true;
        }
        assert(!forged_evaluation_recorded);

        const auto event_count_before_invalid = brain.memory().all().size();
        EvolutionExperiment invalid_experiment{
            "brain-evolution-invalid",
            EvolutionProposal{"planner.weight", 0.4, 0.95, 0.55, 0.90},
            0.70, 0.71, 0.05, 0.95, ExperimentOutcome::Improved, true};
        assert(!brain.adopt_evolution_experiment(invalid_experiment));
        assert(brain.memory().all().size() == event_count_before_invalid);

        const auto proposals = brain.evolution_options();
        assert(!proposals.empty());

        EvolutionExperiment experiment{
            "brain-evolution-1", proposals.front(), 0.70, 0.90, 0.01, 0.95,
            ExperimentOutcome::Improved, true};
        assert(brain.adopt_evolution_experiment(experiment));
        const auto recorded = brain.evolution_history();
        assert(recorded.size() >= 2);
        assert(recorded.front().action == EvolutionRecordAction::Evaluated);
        assert(recorded.back().action == EvolutionRecordAction::Adopted);

        brain.observe_evolution_canary("planner.weight", "brain-evolution-1", {0.90, 0.89});
        brain.observe_evolution_canary("planner.weight", "brain-evolution-1", {0.90, 0.88});
        const auto decision = brain.observe_evolution_canary(
            "planner.weight", "brain-evolution-1", {0.90, 0.84});
        assert(decision.sufficient_evidence);
        assert(decision.rollback);
    }

    {
        Brain restarted(path);
        const auto* parameter = restarted.evolution_parameter("planner.weight");
        assert(parameter != nullptr);
        assert(parameter->value == parameter->baseline);
        const auto replayed_history = restarted.evolution_history();
        assert(!replayed_history.empty());
        assert(replayed_history.back().action == EvolutionRecordAction::RolledBack);
    }

    std::filesystem::remove(path, ec);
    std::filesystem::remove(path.string() + ".meta", ec);
    return 0;
}
