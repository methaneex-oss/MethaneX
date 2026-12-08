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
    return 0;
}
