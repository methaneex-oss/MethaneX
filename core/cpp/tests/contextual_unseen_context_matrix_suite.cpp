#include "jarvis/core/brain.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <system_error>

using namespace jarvis::core;

int main() {
    const auto journal = std::filesystem::temp_directory_path() /
                         "jarvis_unseen_context_matrix.bin";
    std::error_code ignored;
    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);

    const Attributes training{{"load", 0.20}, {"mode", std::string("eco")},
                              {"region", std::string("west")}};
    {
        Brain brain(journal);
        for (int i = 0; i < 6; ++i) {
            assert(brain.record_action_outcome("adapt_power", 1.0, training));
        }

        // All of these contexts are held out: none is ever used to update the
        // Brain. The matrix probes numeric drift, missing dimensions, added
        // dimensions, categorical conflict, and entirely unrelated features.
        const Attributes near_numeric{{"load", 0.25}, {"mode", std::string("eco")},
                                      {"region", std::string("west")}};
        const Attributes missing_feature{{"load", 0.20}, {"mode", std::string("eco")}};
        const Attributes added_feature{{"load", 0.20}, {"mode", std::string("eco")},
                                       {"region", std::string("west")}, {"humidity", 0.5}};
        const Attributes categorical_conflict{{"load", 0.20}, {"mode", std::string("turbo")},
                                               {"region", std::string("west")}};
        const Attributes unrelated{{"device", std::string("tablet")},
                                   {"network", std::string("satellite")}};

        const auto near_estimate = brain.action_value_estimate("adapt_power", near_numeric);
        const auto missing_estimate = brain.action_value_estimate("adapt_power", missing_feature);
        const auto added_estimate = brain.action_value_estimate("adapt_power", added_feature);
        const auto conflict_estimate = brain.action_value_estimate("adapt_power", categorical_conflict);
        const auto unrelated_estimate = brain.action_value_estimate("adapt_power", unrelated);

        assert(near_estimate.observations == 6);
        assert(near_estimate.value > 0.60);
        assert(near_estimate.confidence > 0.60);

        // Missing/added dimensions and categorical disagreement must reduce
        // support rather than silently treating absent features as matches.
        assert(missing_estimate.observations == 6);
        assert(missing_estimate.confidence < near_estimate.confidence);
        assert(added_estimate.observations == 6);
        assert(added_estimate.confidence < near_estimate.confidence);
        assert(conflict_estimate.observations == 6);
        assert(conflict_estimate.confidence < near_estimate.confidence);

        // A context with no shared feature identity receives no contextual
        // reward, even though the action has a strong positive global history.
        assert(unrelated_estimate.observations == 0);
        assert(unrelated_estimate.effective_support == 0.0);
        assert(std::abs(unrelated_estimate.value) < 1e-12);
        assert(unrelated_estimate.confidence == 0.0);

        assert(brain.memory().by_kind("action_outcome").size() == 6);

        // Contradictory outcomes in two categorical contexts must preserve
        // context-specific reward direction instead of collapsing to the
        // global mean. Queries are numerically shifted from training.
        const Attributes eco_training{{"load", 0.20}, {"mode", std::string("eco")}};
        const Attributes turbo_training{{"load", 0.20}, {"mode", std::string("turbo")}};
        for (int i = 0; i < 6; ++i) {
            assert(brain.record_action_outcome("mode_sensitive_action", 1.0, eco_training));
            assert(brain.record_action_outcome("mode_sensitive_action", -1.0, turbo_training));
        }
        const Attributes eco_held_out{{"load", 0.22}, {"mode", std::string("eco")}};
        const Attributes turbo_held_out{{"load", 0.22}, {"mode", std::string("turbo")}};
        const auto eco_value = brain.action_value_estimate("mode_sensitive_action", eco_held_out);
        const auto turbo_value = brain.action_value_estimate("mode_sensitive_action", turbo_held_out);
        assert(eco_value.observations == 12);
        assert(turbo_value.observations == 12);
        assert(eco_value.value > 0.0);
        assert(turbo_value.value < 0.0);
        assert(eco_value.confidence > 0.0);
        assert(turbo_value.confidence > 0.0);
        assert(eco_value.value - turbo_value.value > 0.5);

        assert(brain.self_test().healthy());
    }

    {
        Brain recovered(journal);
        const Attributes near_numeric{{"load", 0.25}, {"mode", std::string("eco")},
                                      {"region", std::string("west")}};
        const auto estimate = recovered.action_value_estimate("adapt_power", near_numeric);
        assert(estimate.observations == 6);
        assert(estimate.value > 0.60);
        assert(recovered.self_test().healthy());
    }

    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);
    return 0;
}
