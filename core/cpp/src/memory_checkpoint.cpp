#include "jarvis/core/memory.hpp"

#include <filesystem>
#include <mutex>

namespace jarvis::core {

bool Memory::copy_checkpoint_to(const std::filesystem::path& destination) const {
    if (destination.empty()) return false;
    std::shared_lock lock(mutex_);

    const auto source = std::filesystem::absolute(journal_path_).lexically_normal();
    const auto target = std::filesystem::absolute(destination).lexically_normal();
    if (source == target) return false;

    const std::filesystem::path source_metadata(metadata_path_);
    const std::filesystem::path target_metadata(target.string() + ".meta");
    const std::filesystem::path staged(target.string() + ".snapshot.tmp");
    const std::filesystem::path staged_metadata(target_metadata.string() + ".snapshot.tmp");

    std::error_code error;
    if (std::filesystem::exists(target, error) || error) return false;
    if (std::filesystem::exists(target_metadata, error) || error) return false;
    if (std::filesystem::exists(staged, error) || error) return false;
    if (std::filesystem::exists(staged_metadata, error) || error) return false;

    if (!target.parent_path().empty()) {
        std::filesystem::create_directories(target.parent_path(), error);
        if (error) return false;
    }

    bool staged_journal = false;
    bool staged_meta = false;
    const auto cleanup = [&] {
        std::error_code ignored;
        std::filesystem::remove(staged, ignored);
        ignored.clear();
        std::filesystem::remove(staged_metadata, ignored);
        ignored.clear();
        std::filesystem::remove(target, ignored);
        ignored.clear();
        std::filesystem::remove(target_metadata, ignored);
    };

    const bool has_journal = std::filesystem::exists(source, error);
    if (error) return false;
    if (has_journal) {
        std::filesystem::copy_file(source, staged, std::filesystem::copy_options::none, error);
        if (error) { cleanup(); return false; }
        staged_journal = true;
    }

    const bool has_metadata = std::filesystem::exists(source_metadata, error);
    if (error) { cleanup(); return false; }
    if (has_metadata && !has_journal) { cleanup(); return false; }
    if (has_metadata) {
        std::filesystem::copy_file(source_metadata, staged_metadata,
                                   std::filesystem::copy_options::none, error);
        if (error) { cleanup(); return false; }
        staged_meta = true;
    }

    // Publish metadata first and the journal last. The destination is required
    // to be new, so a failed second rename can safely roll back the first.
    if (staged_meta) {
        std::filesystem::rename(staged_metadata, target_metadata, error);
        if (error) { cleanup(); return false; }
        staged_meta = false;
    }
    if (staged_journal) {
        std::filesystem::rename(staged, target, error);
        if (error) { cleanup(); return false; }
        staged_journal = false;
    }
    return true;
}

} // namespace jarvis::core
