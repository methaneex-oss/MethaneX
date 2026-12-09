#include "jarvis/core/brain.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <limits>
#include <system_error>

using namespace jarvis::core;

int main() {
    static_assert(ContextualActionValueModel::max_samples_per_action == 512);
    const auto journal = std::filesystem::temp_directory_path() /
                         "jarvis_contextual_value_bounded_replay.bin";
    const auto metadata = std::filesystem::path(journal.string() + ".meta");
    std::error_code ignored;
    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(metadata, ignored);

    const Attributes context{{"load", 0.2}, {"mode", std::string("eco")}};
    ContextualActionValueEstimate before_restart;
    double global_mean = 0.0;
    {
        Brain brain(journal);
        for (std::size_t index = 0; index < 520; ++index) {
            const double reward = index < 8 ? -1.0 : 1.0;
            assert(brain.record_action_outcome("bounded-action", reward, context));
        }
        for (std::size_t index = 0; index < 3; ++index) {
            assert(brain.record_action_outcome("independent-action", 0.5, context));
        }

        const auto journaled_outcomes = brain.memory().by_kind("action_outcome");
        assert(!journaled_outcomes.empty());
        const auto schema_it = journaled_outcomes.front().data.find("context_schema_version");
        assert(schema_it != journaled_outcomes.front().data.end());
        assert(std::get<std::int64_t>(schema_it->second) ==
               ContextualActionValueModel::context_schema_version);

        before_restart = brain.action_value_estimate("bounded-action", context);
        const auto independent = brain.action_value_estimate("independent-action", context);
        assert(before_restart.observations == ContextualActionValueModel::max_samples_per_action);
        assert(before_restart.value > 0.99);
        assert(before_restart.confidence > 0.99);
        assert(independent.observations == 3);
        assert(brain.action_outcome_bias("bounded-action") > 0.9);

        const auto size_before_invalid = brain.memory().size();
        assert(!brain.record_action_outcome(
            "bounded-action", std::numeric_limits<double>::quiet_NaN(), context));
        const Attributes nan_context{{"load", std::numeric_limits<double>::quiet_NaN()}};
        const Attributes infinite_context{{"load", std::numeric_limits<double>::infinity()}};
        assert(!brain.record_action_outcome("bounded-action", 0.5, nan_context));
        assert(!brain.record_action_outcome("bounded-action", 0.5, infinite_context));
        assert(brain.memory().size() == size_before_invalid);

        ContextualActionValueModel direct_model;
        direct_model.observe("invalid-context", 0.5, nan_context);
        assert(direct_model.observations("invalid-context") == 0);
        const Attributes extreme_finite{{"load", 1.0e308}};
        direct_model.observe("extreme-finite", 0.5, extreme_finite);
        assert(direct_model.observations("extreme-finite") == 1);
        const auto extreme_estimate =
            direct_model.estimate("extreme-finite", extreme_finite, 0.0);
        assert(extreme_estimate.value > 0.0);
        assert(std::isfinite(extreme_estimate.value));
        assert(brain.memory().size() == size_before_invalid);
        global_mean = brain.action_outcome_bias("bounded-action");
    }

    {
        Brain recovered(journal);
        const auto after_restart = recovered.action_value_estimate("bounded-action", context);
        assert(after_restart.observations == ContextualActionValueModel::max_samples_per_action);
        assert(std::abs(after_restart.value - before_restart.value) < 1e-12);
        assert(std::abs(after_restart.confidence - before_restart.confidence) < 1e-12);
        assert(std::abs(recovered.action_outcome_bias("bounded-action") - global_mean) < 1e-12);
        assert(recovered.action_value_estimate("independent-action", context).observations == 3);
        assert(recovered.self_test().healthy());
    }

    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(metadata, ignored);

    // Legacy v0 action-outcome events remain replayable without coercion.
    const auto legacy_journal = std::filesystem::temp_directory_path() /
                                "jarvis_contextual_value_legacy_schema.bin";
    std::filesystem::remove(legacy_journal, ignored);
    ignored.clear();
    std::filesystem::remove(legacy_journal.string() + ".meta", ignored);
    const Attributes legacy_context{{"load", 0.2}, {"mode", std::string("eco")}};
    {
        Memory legacy_memory(32, legacy_journal);
        Event legacy{0, 1, "legacy-test", "action_outcome",
                     {{"key", std::string("action_reward:legacy-action")},
                      {"action", std::string("legacy-action")},
                      {"predicted", 0.0}, {"reward", 0.75},
                      {"context.load", 0.2},
                      {"context.mode", std::string("eco")}}};
        assert(legacy_memory.append(legacy) != 0);
    }
    {
        Brain legacy(legacy_journal);
        const auto estimate = legacy.action_value_estimate("legacy-action", legacy_context);
        assert(estimate.observations == 1);
        assert(std::abs(estimate.value - 0.25) < 1e-12);
        assert(legacy.self_test().healthy());
    }
    std::filesystem::remove(legacy_journal, ignored);
    ignored.clear();
    std::filesystem::remove(legacy_journal.string() + ".meta", ignored);

    // A future schema is not interpreted as v1. The global reward stream is
    // still replayed, but context-conditioned learning fails closed.
    const auto future_journal = std::filesystem::temp_directory_path() /
                                "jarvis_contextual_value_future_schema.bin";
    std::filesystem::remove(future_journal, ignored);
    ignored.clear();
    std::filesystem::remove(future_journal.string() + ".meta", ignored);
    {
        Memory future_memory(32, future_journal);
        Event future{0, 1, "future-test", "action_outcome",
                     {{"key", std::string("action_reward:future-action")},
                      {"action", std::string("future-action")},
                      {"predicted", 0.0}, {"reward", 0.8},
                      {"context_schema_version",
                       ContextualActionValueModel::context_schema_version + 1},
                      {"context.load", 0.2},
                      {"context.mode", std::string("eco")}}};
        assert(future_memory.append(future) != 0);
    }
    {
        Brain future(future_journal);
        const auto estimate = future.action_value_estimate("future-action", legacy_context);
        assert(estimate.observations == 0);
        assert(estimate.confidence == 0.0);
        assert(future.action_outcome_bias("future-action") > 0.0);
        assert(future.self_test().healthy());
    }
    std::filesystem::remove(future_journal, ignored);
    ignored.clear();
    std::filesystem::remove(future_journal.string() + ".meta", ignored);
    return 0;
}
