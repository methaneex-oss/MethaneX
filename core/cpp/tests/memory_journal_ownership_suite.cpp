#include "jarvis/core/memory.hpp"

#include <cassert>
#include <filesystem>
#include <system_error>

#ifndef _WIN32
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

using namespace jarvis::core;

int main() {
    const auto journal = std::filesystem::temp_directory_path() /
                         "jarvis_memory_exclusive_ownership.bin";
    const auto lock_path = std::filesystem::path(journal.string() + ".lock");
    std::error_code ignored;
    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);

    {
        Memory owner(16, journal);
        assert(owner.available());
        assert(owner.append(Event{0, 1, "ownership", "first", {}}) == 1);

        // A second independent object must fail closed instead of loading a
        // stale sequence counter and appending a duplicate sequence.
        Memory contender(16, journal);
        assert(!contender.available());
        assert(contender.size() == 0);
        assert(contender.append(Event{0, 2, "ownership", "rejected", {}}) == 0);
        assert(!contender.promote(1, MemoryTier::Semantic, 0.9, 0.9));
        assert(owner.size() == 1);
    }

    // Lock release is tied to the OS handle lifetime, not a removable stale
    // lock-file convention. A new owner can recover after normal destruction.
    {
        Memory successor(16, journal);
        assert(successor.available());
        assert(successor.size() == 1);
        assert(successor.append(Event{0, 2, "ownership", "second", {}}) == 2);
    }

#ifndef _WIN32
    // Verify that a separate process cannot open a competing writer while
    // this process owns the journal. The child uses a fresh file descriptor.
    {
        Memory owner(16, journal);
        assert(owner.available());
        const pid_t child = ::fork();
        assert(child >= 0);
        if (child == 0) {
            Memory contender(16, journal);
            const bool rejected = !contender.available() &&
                contender.append(Event{0, 3, "ownership", "child-rejected", {}}) == 0;
            _exit(rejected ? 0 : 1);
        }
        int status = 0;
        assert(::waitpid(child, &status, 0) == child);
        assert(WIFEXITED(status) && WEXITSTATUS(status) == 0);
        assert(owner.size() == 2);
    }
#endif

    {
        Memory recovered(16, journal);
        assert(recovered.available());
        assert(recovered.size() == 2);
        const auto all = recovered.all();
        assert(all.size() == 2);
        assert(all[0].sequence == 1);
        assert(all[1].sequence == 2);
    }

    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);
    ignored.clear();
    std::filesystem::remove(lock_path, ignored);
    return 0;
}
