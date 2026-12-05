#include "jarvis/core/brain.hpp"

#include <cassert>
#include <filesystem>
#include <string>

using namespace jarvis::core;

int main() {
    const auto path = std::filesystem::temp_directory_path() / "jarvis_brain_contract.bin";
    std::error_code ec;
    std::filesystem::remove(path, ec);

    {
        Brain brain(path);
        Event event{0, 0, "test", "observation", {{"health", Scalar{0.9}}, {"mode", Scalar{std::string("nominal")}}}};
        const auto observation = brain.observe(event);
        assert(observation.event.sequence == 1);
        assert(observation.event.timestamp_ns != 0);
        assert(observation.novelty >= 0.0 && observation.novelty <= 1.0);
        assert(brain.beliefs().size() == 2);

        const auto prediction = brain.predict("test.value", Scalar{0.9}, 0.8);
        assert(prediction.key == "test.value");
        assert(brain.resolve_prediction("test.value", Scalar{0.9}));

        brain.register_evolution_parameter("strategy.rate", 0.5);
        brain.observe_evolution_fitness("strategy.rate", 0.8);
        brain.observe_evolution_fitness("strategy.rate", 0.9);
        const auto proposals = brain.evolution_options();
        assert(!proposals.empty());
        assert(!brain.adopt_evolution(proposals.front()));
        const auto* unchanged = brain.evolution_parameter("strategy.rate");
        assert(unchanged != nullptr && unchanged->value == unchanged->baseline);
        assert(!brain.rollback_evolution("strategy.rate"));

        const auto reflection = brain.reflect();
        assert(reflection.prediction_accuracy >= 0.0 && reflection.prediction_accuracy <= 1.0);
        assert(reflection.coherence >= 0.0 && reflection.coherence <= 1.0);
    }

    {
        Brain restored(path);
        // Proposal-only adoption is intentionally fail-closed and therefore
        // must not append an adoption event to the durable journal.
        assert(restored.state().events_seen == 6);
        assert(restored.state().cycle == 6);
        assert(restored.beliefs().size() == 2);
        assert(restored.memory().size() == 6);
        const auto snapshot = restored.snapshot();
        assert(snapshot.state.events_seen == 6);
        assert(snapshot.predictions.size() == 1);
        assert(snapshot.predictions.front().resolved);
        assert(!restored.evolution_options().empty());
    }

    std::filesystem::remove(path, ec);
    return 0;
}
