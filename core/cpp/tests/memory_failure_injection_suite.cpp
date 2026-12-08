#include "jarvis/core/memory.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <system_error>

using namespace jarvis::core;

int main() {
    const auto root = std::filesystem::temp_directory_path();
    const auto blocker = root / "jarvis_memory_failure_injection_blocker";
    const auto journal = blocker / "journal.bin";
    std::error_code ignored;
    std::filesystem::remove_all(blocker, ignored);
    {
        // A regular file where the journal directory must exist deterministically
        // injects a filesystem persistence failure without production test hooks.
        std::ofstream obstruction(blocker, std::ios::binary);
        obstruction << "not-a-directory";
    }

    {
        Memory memory(32, journal);
        Event event{0, 1, "failure-injection", "action_outcome",
                    {{"action", std::string("adapt_power")}, {"reward", 1.0}}};
        assert(memory.append(event) == 0);
        assert(memory.size() == 0);
        assert(memory.next_sequence() == 1);
        assert(!std::filesystem::exists(journal));
    }

    // Remove the injected fault and verify the same Memory contract recovers:
    // failed persistence must not consume sequence numbers or mutate memory.
    std::filesystem::remove(blocker, ignored);
    ignored.clear();
    std::filesystem::create_directories(blocker, ignored);
    assert(!ignored);
    {
        Memory memory(32, journal);
        Event event{0, 2, "failure-injection", "action_outcome",
                    {{"action", std::string("adapt_power")}, {"reward", 1.0}}};
        const auto sequence = memory.append(event);
        assert(sequence == 1);
        assert(memory.size() == 1);
    }

    // A second independent instance must fail closed while the first owns
    // the journal. Kernel locks are released automatically after process exit,
    // so no stale lock-file deletion protocol is needed.
    {
        Memory owner(32, journal);
        assert(owner.storage_available());
        Memory contender(32, journal);
        assert(!contender.storage_available());
        Event rejected{0, 25, "cross-instance", "action_outcome",
                       {{"action", std::string("must_not_append")}, {"reward", 1.0}}};
        assert(contender.append(rejected) == 0);
        assert(contender.size() == 0);
        assert(!contender.promote(1, MemoryTier::Semantic, 0.9, 0.9));
        assert(!contender.forget_working());
        assert(!contender.copy_checkpoint_to(journal.string() + ".rejected-copy"));
        Event accepted{0, 26, "cross-instance", "action_outcome",
                       {{"action", std::string("owner_append")}, {"reward", 1.0}}};
        assert(owner.append(accepted) == 2);
    }
    // The persistent lock file is deliberately left in place. A subsequent
    // owner must acquire the kernel lock rather than mistake the file for a
    // stale ownership marker requiring unsafe deletion.
    assert(std::filesystem::exists(journal.string() + ".lock"));
    {
        Memory reopened_after_owner(32, journal);
        assert(reopened_after_owner.storage_available());
        assert(reopened_after_owner.size() == 2);
        assert(reopened_after_owner.next_sequence() == 3);
        assert(reopened_after_owner.all()[0].sequence == 1);
        assert(reopened_after_owner.all()[1].sequence == 2);
    }

    // Inject a torn trailing record. Recovery must retain the valid prefix,
    // truncate the invalid tail, and permit a subsequent append.
    const auto valid_size = std::filesystem::file_size(journal);
    {
        std::ofstream tail(journal, std::ios::binary | std::ios::app);
        const char partial[] = {0x01, 0x02, 0x03, 0x04, 0x05};
        tail.write(partial, sizeof(partial));
    }
    assert(std::filesystem::file_size(journal) > valid_size);
    {
        Memory recovered(32, journal);
        assert(recovered.size() == 2);
        assert(std::filesystem::file_size(journal) == valid_size);
        Event event{0, 3, "failure-injection", "action_outcome",
                    {{"action", std::string("adapt_power")}, {"reward", 0.5}}};
        assert(recovered.append(event) == 3);
        assert(recovered.size() == 3);
    }
    {
        Memory reopened(32, journal);
        assert(reopened.size() == 3);
        assert(reopened.next_sequence() == 4);
    }

    std::filesystem::remove_all(blocker, ignored);
    return 0;
}
