#include "jarvis/core/brain.hpp"

#include <system_error>

namespace jarvis::core {

std::unique_ptr<Brain> Brain::fork_for_evaluation(
    std::filesystem::path checkpoint_path) const {
    if (checkpoint_path.empty()) return {};

    // Every Brain mutation takes this mutex exclusively. Holding a shared lock
    // across the two-file Memory checkpoint copy prevents the journal and its
    // metadata sidecar from representing different Brain moments.
    std::shared_lock lock(mutex_);
    if (!memory_.copy_checkpoint_to(checkpoint_path)) return {};

    try {
        return std::make_unique<Brain>(checkpoint_path);
    } catch (...) {
        std::error_code ignored;
        std::filesystem::remove(checkpoint_path, ignored);
        ignored.clear();
        std::filesystem::remove(checkpoint_path.string() + ".meta", ignored);
        ignored.clear();
        std::filesystem::remove(checkpoint_path.string() + ".lock", ignored);
        return {};
    }
}

} // namespace jarvis::core
