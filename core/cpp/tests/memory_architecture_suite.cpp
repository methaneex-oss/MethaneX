#include "jarvis/core/memory.hpp"

#include <atomic>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>

using namespace jarvis::core;

int main() {
    const auto path = std::filesystem::temp_directory_path() / "jarvis_memory_phase4.bin";
    const auto metadata_path = std::filesystem::path(path.string() + ".meta");
    std::error_code ec;
    std::filesystem::remove(path, ec);
    std::filesystem::remove(metadata_path, ec);

    Memory memory(3, path);
    const auto a = memory.append(Event{0, 1, "sensor", "observation", {{"topic", std::string("temperature")}}});
    const auto b = memory.append(Event{0, 2, "brain", "learning", {{"topic", std::string("physics")}, {"reliability", 0.9}}});
    const auto c = memory.append(Event{0, 3, "agent", "action", {{"topic", std::string("navigation")}}});
    assert(a == 1 && b == 2 && c == 3);
    assert(memory.size() == 3);

    const auto ranked = memory.recall_ranked({{"topic", std::string("physics")}}, 2);
    assert(!ranked.empty());
    assert(ranked.front().event.sequence == b);
    assert(ranked.front().confidence > 0.8);

    assert(memory.promote(a, MemoryTier::Semantic, 0.95, 0.8));
    assert(memory.promote(b, MemoryTier::Semantic, 0.9, 0.9));
    assert(memory.promote(c, MemoryTier::Procedural, 0.8, 0.8));
    assert(memory.tier_of(Event{0, 0, "", "learning", {}}) == MemoryTier::Semantic);
    assert(memory.tier_of(Event{0, 0, "", "action", {}}) == MemoryTier::Procedural);
    assert(memory.salient(2, MemoryTier::Semantic).size() == 2);

    const auto working = memory.append(Event{0, 4, "sensor", "transient", {{"topic", std::string("noise")}}});
    assert(working == 4);
    assert(memory.promote(working, MemoryTier::Working, 0.4, 0.4));
    assert(memory.working_size() == 1);
    assert(memory.forget_working(0));
    assert(memory.working_size() == 0);

    Memory restored(3, path);
    assert(restored.size() == 4);
    assert(restored.next_sequence() == 5);
    assert(restored.recent(2).size() == 2);
    assert(restored.by_kind("learning", 1).size() == 1);

    const auto restored_semantic = restored.salient(2, MemoryTier::Semantic);
    assert(restored_semantic.size() == 2);
    assert(restored_semantic[0].event.sequence == a);
    assert(restored_semantic[0].salience == 0.95);
    assert(restored_semantic[0].confidence == 0.8);
    assert(restored.tier_of(Event{0, 0, "", "learning", {}}) == MemoryTier::Semantic);
    assert(restored.tier_of(Event{0, 0, "", "action", {}}) == MemoryTier::Procedural);
    assert(restored.working_size() == 0);

    std::filesystem::remove(path, ec);
    std::filesystem::remove(metadata_path, ec);

    // A truncated metadata snapshot must be rejected as a whole. Applying its
    // valid prefix would leave memory in a mixed, partially restored state.
    const auto corrupt_path = std::filesystem::temp_directory_path() / "jarvis_memory_corrupt_metadata.bin";
    const auto corrupt_metadata_path = std::filesystem::path(corrupt_path.string() + ".meta");
    std::filesystem::remove(corrupt_path, ec);
    std::filesystem::remove(corrupt_metadata_path, ec);
    {
        Memory writer(4, corrupt_path);
        assert(writer.append(Event{0, 1, "sensor", "observation", {{"topic", std::string("temperature")}}}) == 1);
        assert(writer.append(Event{0, 2, "brain", "learning", {{"topic", std::string("physics")}}}) == 2);
    }
    {
        std::ofstream out(corrupt_metadata_path, std::ios::binary | std::ios::trunc);
        const std::uint64_t magic = 0x4a41525649534d31ULL;
        const std::uint64_t count = 2;
        const std::uint64_t first_sequence = 1;
        const std::uint8_t semantic_tier = static_cast<std::uint8_t>(MemoryTier::Semantic);
        const double salience = 0.95;
        const double confidence = 0.8;
        const std::uint64_t truncated_second_sequence = 2;
        out.write(reinterpret_cast<const char*>(&magic), sizeof(magic));
        out.write(reinterpret_cast<const char*>(&count), sizeof(count));
        out.write(reinterpret_cast<const char*>(&first_sequence), sizeof(first_sequence));
        out.write(reinterpret_cast<const char*>(&semantic_tier), sizeof(semantic_tier));
        out.write(reinterpret_cast<const char*>(&salience), sizeof(salience));
        out.write(reinterpret_cast<const char*>(&confidence), sizeof(confidence));
        // Deliberately truncate the second record after its sequence field.
        out.write(reinterpret_cast<const char*>(&truncated_second_sequence), sizeof(truncated_second_sequence));
    }
    {
        Memory recovered(4, corrupt_path);
        assert(recovered.salient(1, MemoryTier::Semantic).empty());
        assert(recovered.tier_of(Event{0, 0, "sensor", "observation", {}}) == MemoryTier::Episodic);
    }
    std::filesystem::remove(corrupt_path, ec);
    std::filesystem::remove(corrupt_metadata_path, ec);
    // Public read access to learned tiers must be safe while another thread
    // promotes memory records and updates the learned-tier index.
    const auto concurrent_path = std::filesystem::temp_directory_path() / "jarvis_memory_tier_concurrency.bin";
    std::filesystem::remove(concurrent_path, ec);
    std::filesystem::remove(std::filesystem::path(concurrent_path.string() + ".meta"), ec);
    {
        Memory concurrent_memory(4, concurrent_path);
        const auto sequence = concurrent_memory.append(
            Event{0, 1, "sensor", "concurrent", {{"topic", std::string("thread-safety")}}});
        assert(sequence == 1);
        std::atomic<bool> start{false};
        std::atomic<std::uint64_t> reads{0};
        std::thread reader([&] {
            while (!start.load(std::memory_order_acquire)) std::this_thread::yield();
            for (int i = 0; i < 20000; ++i) {
                const auto tier = concurrent_memory.tier_of(Event{0, 0, "sensor", "concurrent", {}});
                reads.fetch_add(static_cast<std::uint64_t>(tier), std::memory_order_relaxed);
            }
        });
        std::thread writer([&] {
            start.store(true, std::memory_order_release);
            for (int i = 0; i < 50; ++i) {
                const auto tier = (i % 2 == 0) ? MemoryTier::Semantic : MemoryTier::Procedural;
                assert(concurrent_memory.promote(sequence, tier, 0.7, 0.8));
            }
        });
        reader.join();
        writer.join();
        assert(reads.load(std::memory_order_relaxed) > 0);
    }
    std::filesystem::remove(concurrent_path, ec);
    std::filesystem::remove(std::filesystem::path(concurrent_path.string() + ".meta"), ec);
    return 0;
}
