#include "jarvis/core/memory.hpp"

#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

using namespace jarvis::core;

int main() {
    const auto root = std::filesystem::temp_directory_path();
    const auto blocker = root / "jarvis_memory_failure_injection_blocker";
    const auto journal = blocker;
    std::error_code ignored;
    std::filesystem::remove_all(blocker, ignored);
    std::filesystem::create_directory(blocker, ignored);
    assert(!ignored);
    {
        // A directory at the journal-file path deterministically injects a
        // persistence failure after exclusive ownership has been acquired.
        Memory memory(32, journal);
        Event event{0, 1, "failure-injection", "action_outcome",
                    {{"action", std::string("adapt_power")}, {"reward", 1.0}}};
        assert(memory.append(event) == 0);
        assert(memory.size() == 0);
        assert(memory.next_sequence() == 1);
        assert(std::filesystem::is_directory(journal));
    }

    // Remove the injected fault and verify the same Memory contract recovers:
    // failed persistence must not consume sequence numbers or mutate memory.
    std::filesystem::remove_all(blocker, ignored);
    ignored.clear();
    {
        Memory memory(32, journal);
        Event event{0, 2, "failure-injection", "action_outcome",
                    {{"action", std::string("adapt_power")}, {"reward", 1.0}}};
        const auto sequence = memory.append(event);
        assert(sequence == 1);
        assert(memory.size() == 1);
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
        assert(recovered.size() == 1);
        assert(std::filesystem::file_size(journal) == valid_size);
        Event event{0, 3, "failure-injection", "action_outcome",
                    {{"action", std::string("adapt_power")}, {"reward", 0.5}}};
        assert(recovered.append(event) == 2);
        assert(recovered.size() == 2);
    }
    {
        Memory reopened(32, journal);
        assert(reopened.size() == 2);
        assert(reopened.next_sequence() == 3);
    }

    std::filesystem::remove_all(blocker, ignored);
    ignored.clear();
    std::filesystem::remove(blocker.string() + ".lock", ignored);
    ignored.clear();

    // Force metadata snapshot publication to fail at the final rename step:
    // the temporary snapshot can be written, but the destination is a directory.
    const auto metadata_journal = root / "jarvis_memory_metadata_rename_failure.bin";
    const auto metadata_path = std::filesystem::path(metadata_journal.string() + ".meta");
    const auto temporary_metadata = std::filesystem::path(metadata_path.string() + ".tmp");
    std::filesystem::remove(metadata_journal, ignored);
    ignored.clear();
    std::filesystem::remove_all(metadata_path, ignored);
    ignored.clear();
    std::filesystem::remove(temporary_metadata, ignored);

    {
        Memory memory(32, metadata_journal);
        Event event{0, 10, "metadata-failure-injection", "metadata_rename_outcome",
                    {{"salience", 0.7}, {"reliability", 0.8}}};
        assert(memory.append(event) == 1);

        std::filesystem::create_directory(metadata_path, ignored);
        assert(!ignored);
        assert(!memory.promote(1, MemoryTier::Semantic, 0.9, 0.95));
        assert(memory.tier_of(event) == MemoryTier::Episodic);
        assert(memory.salient(1, MemoryTier::Semantic).empty());
        assert(!std::filesystem::exists(temporary_metadata));

        // Once the destination obstruction is removed, publication succeeds.
        std::filesystem::remove(metadata_path, ignored);
        assert(!ignored);
        assert(memory.promote(1, MemoryTier::Semantic, 0.9, 0.95));
        const auto promoted = memory.salient(1, MemoryTier::Semantic);
        assert(promoted.size() == 1);
        assert(promoted.front().event.sequence == 1);
        assert(promoted.front().salience == 0.9);
        assert(promoted.front().confidence == 0.95);
    }

    {
        Memory reopened(32, metadata_journal);
        const Event event{0, 10, "metadata-failure-injection", "metadata_rename_outcome",
                          {{"salience", 0.7}, {"reliability", 0.8}}};
        assert(reopened.tier_of(event) == MemoryTier::Semantic);
        const auto promoted = reopened.salient(1, MemoryTier::Semantic);
        assert(promoted.size() == 1);
        assert(promoted.front().salience == 0.9);
        assert(promoted.front().confidence == 0.95);
    }

    std::filesystem::remove(metadata_journal, ignored);
    ignored.clear();
    std::filesystem::remove(metadata_path, ignored);
    ignored.clear();
    std::filesystem::remove(temporary_metadata, ignored);
    ignored.clear();
    std::filesystem::remove(metadata_journal.string() + ".lock", ignored);
    ignored.clear();

    // A snapshot stores one final metadata state per sequence. Repeated
    // promotions must therefore produce the same learned-tier decision before
    // and after restart, rather than accumulating phantom historical counts.
    const auto repeated_promotion_journal =
        root / "jarvis_memory_repeated_promotion_replay.bin";
    const auto repeated_promotion_metadata =
        std::filesystem::path(repeated_promotion_journal.string() + ".meta");
    const auto repeated_promotion_lock =
        std::filesystem::path(repeated_promotion_journal.string() + ".lock");
    std::filesystem::remove(repeated_promotion_journal, ignored);
    ignored.clear();
    std::filesystem::remove(repeated_promotion_metadata, ignored);
    ignored.clear();
    std::filesystem::remove(repeated_promotion_lock, ignored);
    {
        Memory memory(32, repeated_promotion_journal);
        Event event{0, 11, "promotion-replay", "same_kind",
                    {{"salience", 0.5}, {"reliability", 0.5}}};
        assert(memory.append(event) == 1);
        assert(memory.promote(1, MemoryTier::Semantic, 0.8, 0.8));
        assert(memory.tier_of(event) == MemoryTier::Semantic);
        assert(memory.promote(1, MemoryTier::Procedural, 0.9, 0.9));
        assert(memory.tier_of(event) == MemoryTier::Procedural);
    }
    {
        Memory reopened(32, repeated_promotion_journal);
        Event event{0, 12, "promotion-replay", "same_kind",
                    {{"salience", 0.5}, {"reliability", 0.5}}};
        assert(reopened.tier_of(event) == MemoryTier::Procedural);
        const auto semantic = reopened.salient(4, MemoryTier::Semantic);
        const auto procedural = reopened.salient(4, MemoryTier::Procedural);
        assert(semantic.empty());
        assert(procedural.size() == 1);
        assert(procedural.front().event.sequence == 1);
        assert(procedural.front().salience == 0.9);
        assert(procedural.front().confidence == 0.9);
    }
    std::filesystem::remove(repeated_promotion_journal, ignored);
    ignored.clear();
    std::filesystem::remove(repeated_promotion_metadata, ignored);
    ignored.clear();
    std::filesystem::remove(repeated_promotion_lock, ignored);
    ignored.clear();

    // Mixed records of one kind must reconstruct the same aggregate evidence.
    // Two procedural records outweigh one explicitly promoted episodic record;
    // an untouched default episodic record must not dilute learned evidence.
    const auto mixed_journal = root / "jarvis_memory_mixed_promotion_replay.bin";
    const auto mixed_metadata = std::filesystem::path(mixed_journal.string() + ".meta");
    const auto mixed_lock = std::filesystem::path(mixed_journal.string() + ".lock");
    std::filesystem::remove(mixed_journal, ignored);
    ignored.clear();
    std::filesystem::remove(mixed_metadata, ignored);
    ignored.clear();
    std::filesystem::remove(mixed_lock, ignored);
    {
        Memory memory(32, mixed_journal);
        Event first{0, 20, "promotion-replay", "mixed_kind", {{"salience", 0.5}, {"reliability", 0.5}}};
        Event second{0, 21, "promotion-replay", "mixed_kind", {{"salience", 0.5}, {"reliability", 0.5}}};
        Event untouched{0, 22, "promotion-replay", "mixed_kind", {{"salience", 0.5}, {"reliability", 0.5}}};
        assert(memory.append(first) == 1);
        assert(memory.append(second) == 2);
        assert(memory.append(untouched) == 3);
        assert(memory.promote(1, MemoryTier::Semantic, 0.8, 0.8));
        assert(memory.promote(1, MemoryTier::Procedural, 0.9, 0.9));
        assert(memory.promote(2, MemoryTier::Procedural, 0.85, 0.85));
        assert(memory.promote(3, MemoryTier::Episodic, 0.7, 0.8));
        assert(memory.tier_of(first) == MemoryTier::Procedural);
    }
    {
        Memory reopened(32, mixed_journal);
        Event query{0, 23, "promotion-replay", "mixed_kind", {}};
        assert(reopened.tier_of(query) == MemoryTier::Procedural);
        const auto episodic = reopened.salient(8, MemoryTier::Episodic);
        const auto procedural = reopened.salient(8, MemoryTier::Procedural);
        const auto semantic = reopened.salient(8, MemoryTier::Semantic);
        assert(episodic.size() == 1);
        assert(episodic.front().event.sequence == 3);
        assert(episodic.front().salience == 0.7);
        assert(episodic.front().confidence == 0.8);
        assert(procedural.size() == 2);
        assert(semantic.empty());
    }
    std::filesystem::remove(mixed_journal, ignored);
    ignored.clear();
    std::filesystem::remove(mixed_metadata, ignored);
    ignored.clear();
    std::filesystem::remove(mixed_lock, ignored);
    ignored.clear();

    // Two independent instances may coexist, but every mutation reloads the
    // latest journal under the OS lock before allocating a sequence or snapshot.
    const auto ownership_journal = root / "jarvis_memory_exclusive_ownership.bin";
    const auto ownership_lock = std::filesystem::path(ownership_journal.string() + ".lock");
    std::filesystem::remove(ownership_journal, ignored);
    ignored.clear();
#ifndef _WIN32
    std::filesystem::remove(std::filesystem::path(ownership_journal.string() + ".symlink"), ignored);
    ignored.clear();
#endif
    std::filesystem::remove(ownership_lock, ignored);
    {
        const auto alias_path = ownership_journal.parent_path() / "." / ownership_journal.filename();
        Memory first_owner(32, ownership_journal);
        Memory stale_owner(32, alias_path);
        Event first{0, 10, "ownership-test", "action_outcome",
                    {{"action", std::string("first")}, {"reward", 1.0}}};
        Event second{0, 11, "ownership-test", "action_outcome",
                     {{"action", std::string("second")}, {"reward", 0.5}}};
        Event third{0, 12, "ownership-test", "action_outcome",
                    {{"action", std::string("third")}, {"reward", 0.25}}};
        Event fourth{0, 13, "ownership-test", "action_outcome",
                     {{"action", std::string("fourth")}, {"reward", 0.75}}};
        assert(first_owner.append(first) == 1);
        // stale_owner was constructed before the first append and still has
        // an empty local snapshot; it must reload under lock and allocate 2.
        assert(stale_owner.append(second) == 2);
        // The first instance is stale now too and must allocate 3, not 2.
        assert(first_owner.append(third) == 3);
        assert(first_owner.promote(1, MemoryTier::Semantic, 0.9, 0.95));
        // Appending from a stale instance must refresh metadata too: the new
        // event's tier is derived from the latest persisted learned evidence.
        assert(stale_owner.append(fourth) == 4);
        assert(stale_owner.tier_of(fourth) == MemoryTier::Semantic);
        // A stale metadata snapshot must not erase the first owner's promotion.
        assert(stale_owner.promote(2, MemoryTier::Procedural, 0.8, 0.85));
    }
    std::size_t expected_ownership_events = 4;
#ifndef _WIN32
    // A symlink alias must resolve both journal and metadata paths, not just
    // the lock path; otherwise promotions can silently split across sidecars.
    const auto symlink_journal = std::filesystem::path(ownership_journal.string() + ".symlink");
    std::filesystem::remove(symlink_journal, ignored);
    ignored.clear();
    std::filesystem::create_symlink(ownership_journal, symlink_journal, ignored);
    if (!ignored) {
        Memory symlink_owner(32, symlink_journal);
        Event fifth{0, 14, "ownership-test", "action_outcome",
                    {{"action", std::string("fifth")}, {"reward", 0.6}}};
        assert(symlink_owner.append(fifth) == 5);
        assert(symlink_owner.tier_of(fifth) == MemoryTier::Semantic);
        const auto symlink_semantic = symlink_owner.salient(8, MemoryTier::Semantic);
        assert(std::any_of(symlink_semantic.begin(), symlink_semantic.end(),
            [](const MemoryRecord& record) { return record.event.sequence == 5; }));
        expected_ownership_events = 5;
    }
    ignored.clear();
#endif
    {
        Memory reopened(32, ownership_journal);
        const auto events = reopened.all();
        assert(events.size() == expected_ownership_events);
        assert(events[0].sequence == 1);
        assert(events[1].sequence == 2);
        assert(events[2].sequence == 3);
        assert(events[3].sequence == 4);
        if (expected_ownership_events == 5) assert(events[4].sequence == 5);
        assert(reopened.next_sequence() == expected_ownership_events + 1);
        const auto semantic = reopened.salient(8, MemoryTier::Semantic);
        const auto procedural = reopened.salient(8, MemoryTier::Procedural);
        // Automatic tier inference is held in the live metadata view; this
        // suite's existing persistence contract snapshots metadata on promote.
        // Only explicit promotions are persisted in the metadata snapshot;
        // append-time inferred tiers remain live-view metadata until promoted.
        assert(semantic.size() == 1);
        assert(semantic.front().event.sequence == 1);
        assert(procedural.size() == 1 && procedural.front().event.sequence == 2);
    }
    std::filesystem::remove(ownership_journal, ignored);
    ignored.clear();
    std::filesystem::remove(ownership_lock, ignored);


    // Concurrent writes through two independent instances must serialize at
    // the filesystem lock and allocate one contiguous, non-duplicated sequence.
    const auto concurrent_journal = root / "jarvis_memory_two_instance_concurrency.bin";
    const auto concurrent_lock = std::filesystem::path(concurrent_journal.string() + ".lock");
    std::filesystem::remove(concurrent_journal, ignored);
    ignored.clear();
    std::filesystem::remove(concurrent_lock, ignored);
    {
        Memory writer_a(32, concurrent_journal);
        Memory writer_b(32, concurrent_journal);
        std::vector<std::uint64_t> sequences(64, 0);
        std::thread a([&] {
            for (std::size_t i = 0; i < 32; ++i) {
                Event event{0, static_cast<std::uint64_t>(i), "two-instance", "action_outcome",
                            {{"writer", std::string("a")}, {"index", static_cast<std::int64_t>(i)}}};
                sequences[i] = writer_a.append(std::move(event));
            }
        });
        std::thread b([&] {
            for (std::size_t i = 0; i < 32; ++i) {
                Event event{0, static_cast<std::int64_t>(i), "two-instance", "action_outcome",
                            {{"writer", std::string("b")}, {"index", static_cast<std::int64_t>(i)}}};
                sequences[32 + i] = writer_b.append(std::move(event));
            }
        });
        a.join();
        b.join();
        assert(std::all_of(sequences.begin(), sequences.end(), [](std::uint64_t value) { return value != 0; }));
        std::sort(sequences.begin(), sequences.end());
        for (std::size_t i = 0; i < sequences.size(); ++i)
            assert(sequences[i] == static_cast<std::uint64_t>(i + 1));
    }
    {
        Memory reopened(32, concurrent_journal);
        assert(reopened.size() == 64);
        assert(reopened.next_sequence() == 65);
    }
    std::filesystem::remove(concurrent_journal, ignored);
    ignored.clear();
    std::filesystem::remove(concurrent_lock, ignored);

    return 0;
}
