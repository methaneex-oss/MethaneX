#include "jarvis/core/memory.hpp"

#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>
#include <system_error>

using namespace jarvis::core;

int main() {
    constexpr std::size_t writer_count = 8;
    constexpr std::size_t events_per_writer = 250;
    constexpr std::size_t expected = writer_count * events_per_writer;

    const auto journal = std::filesystem::temp_directory_path() /
                         "jarvis_memory_concurrency_stress.bin";
    std::error_code ignored;
    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);

    {
        Memory memory(64, journal);
        std::atomic<bool> start{false};
        std::atomic<std::size_t> readers_ready{0};
        std::atomic<std::size_t> reader_observations{0};
        std::mutex sequences_mutex;
        std::vector<std::uint64_t> sequences;
        sequences.reserve(expected);

        std::vector<std::thread> readers;
        for (std::size_t reader = 0; reader < 4; ++reader) {
            readers.emplace_back([&] {
                while (!start.load(std::memory_order_acquire)) std::this_thread::yield();
                readers_ready.fetch_add(1, std::memory_order_release);
                for (std::size_t i = 0; i < 256; ++i) {
                    const auto current_size = memory.size();
                    const auto tail = memory.recent(16);
                    const auto outcomes = memory.by_kind("concurrent_outcome");
                    assert(current_size <= expected);
                    assert(tail.size() <= 16);
                    // Each API call is individually synchronized, but these
                    // separate snapshots may legitimately observe different
                    // points while writers are active.
                    assert(outcomes.size() <= expected);
                    (void)memory.latest();
                    reader_observations.fetch_add(1, std::memory_order_relaxed);
                }
            });
        }

        std::vector<std::thread> writers;
        for (std::size_t writer = 0; writer < writer_count; ++writer) {
            writers.emplace_back([&, writer] {
                while (!start.load(std::memory_order_acquire)) std::this_thread::yield();
                while (readers_ready.load(std::memory_order_acquire) != 4) {
                    std::this_thread::yield();
                }
                std::vector<std::uint64_t> local;
                local.reserve(events_per_writer);
                for (std::size_t i = 0; i < events_per_writer; ++i) {
                    Event event{0, static_cast<std::int64_t>(writer * events_per_writer + i + 1),
                                "concurrency-stress", "concurrent_outcome",
                                {{"writer", static_cast<std::int64_t>(writer)},
                                 {"ordinal", static_cast<std::int64_t>(i)}}};
                    const auto sequence = memory.append(std::move(event));
                    assert(sequence != 0);
                    local.push_back(sequence);
                }
                std::lock_guard lock(sequences_mutex);
                sequences.insert(sequences.end(), local.begin(), local.end());
            });
        }

        start.store(true, std::memory_order_release);
        for (auto& writer : writers) writer.join();
        for (auto& reader : readers) reader.join();

        assert(reader_observations.load(std::memory_order_relaxed) == 4 * 256);
        assert(memory.size() == expected);
        assert(memory.next_sequence() == expected + 1);
        assert(sequences.size() == expected);
        std::sort(sequences.begin(), sequences.end());
        for (std::size_t i = 0; i < expected; ++i) {
            assert(sequences[i] == i + 1);
        }

        const auto all = memory.all();
        assert(all.size() == expected);
        for (std::size_t i = 0; i < all.size(); ++i) {
            assert(all[i].sequence == i + 1);
        }
    }

    {
        Memory reopened(64, journal);
        assert(reopened.size() == expected);
        assert(reopened.next_sequence() == expected + 1);
        const auto all = reopened.all();
        assert(all.size() == expected);
        for (std::size_t i = 0; i < all.size(); ++i) {
            assert(all[i].sequence == i + 1);
        }
    }

    const auto tier_journal = std::filesystem::temp_directory_path() /
                              "jarvis_memory_tier_lookup_stress.bin";
    ignored.clear();
    std::filesystem::remove(tier_journal, ignored);
    ignored.clear();
    std::filesystem::remove(tier_journal.string() + ".meta", ignored);
    {
        Memory memory(16, tier_journal);
        Event event{0, 1, "tier-concurrency", "tier_lookup_stress", {}};
        assert(memory.append(event) == 1);

        std::atomic<bool> start{false};
        std::atomic<std::size_t> readers_ready{0};
        std::vector<std::thread> tier_readers;
        for (std::size_t reader = 0; reader < 4; ++reader) {
            tier_readers.emplace_back([&] {
                while (!start.load(std::memory_order_acquire)) std::this_thread::yield();
                readers_ready.fetch_add(1, std::memory_order_release);
                for (std::size_t i = 0; i < 256; ++i) {
                    const auto tier = memory.tier_of(event);
                    assert(static_cast<std::uint8_t>(tier) <=
                           static_cast<std::uint8_t>(MemoryTier::Procedural));
                }
            });
        }
        std::thread promoter([&] {
            while (!start.load(std::memory_order_acquire)) std::this_thread::yield();
            while (readers_ready.load(std::memory_order_acquire) != 4) {
                std::this_thread::yield();
            }
            for (std::size_t i = 0; i < 32; ++i) {
                const auto tier = (i % 2 == 0) ? MemoryTier::Semantic
                                               : MemoryTier::Procedural;
                assert(memory.promote(1, tier, 0.8, 0.9));
            }
        });
        start.store(true, std::memory_order_release);
        promoter.join();
        for (auto& reader : tier_readers) reader.join();
        assert(memory.size() == 1);
    }
    {
        Memory recovered(16, tier_journal);
        const Event event{0, 1, "tier-concurrency", "tier_lookup_stress", {}};
        assert(static_cast<std::uint8_t>(recovered.tier_of(event)) <=
               static_cast<std::uint8_t>(MemoryTier::Procedural));
    }

    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);
    ignored.clear();
    std::filesystem::remove(tier_journal, ignored);
    ignored.clear();
    std::filesystem::remove(tier_journal.string() + ".meta", ignored);
    return 0;
}
