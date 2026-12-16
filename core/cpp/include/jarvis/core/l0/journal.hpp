#ifndef JARVIS_L0_JOURNAL_HPP
#define JARVIS_L0_JOURNAL_HPP

#include "event_store.hpp"
#include <filesystem>
#include <string>
#include <cstdint>

namespace jarvis::l0 {

// Journal: durable event-sourced persistence layer.
// Lifecycle + persistence verified per L0 15-check matrix.
// Persistent cognitive event journal: restart reconstructs state from journal (not blank mind).
class Journal : public EventStore {
public:
    explicit Journal(const std::filesystem::path& journal_path);
    ~Journal() override;

    // Append an event atomically. Returns assigned sequence number.
    std::uint64_t append(const Event& event) override;

    // Read event at sequence number.
    std::unique_ptr<Event> read(std::uint64_t sequence) const override;

    // Read all events from start_sequence to end_sequence (exclusive).
    std::vector<std::unique_ptr<Event>> read_range(std::uint64_t start_sequence,
                                                   std::uint64_t end_sequence) const override;

    // Total number of events appended.
    std::uint64_t size() const noexcept override;

    // Flush all pending writes to durable storage.
    void flush() override;

    // Reconstruct state by replaying all events (restart reconstruction).
    void replay_all() override;

    // Recover from tail: recover last N events if journal corruption detected.
    // M11 stale-state/TOCTOU: detect and recover from partial writes.
    void recover_tail(std::uint64_t last_n_events);

    // Compact journal: remove superseded/disputed events per retention policy.
    void compact(std::uint64_t retain_from_sequence);

private:
    std::filesystem::path journal_path_;
    std::uint64_t next_sequence_ = 0;

    // Serialize event to durable line format.
    std::string serialize_event(const Event& event) const;

    // Deserialize event from durable line format.
    std::unique_ptr<Event> deserialize_event(const std::string& line) const;

    // Initialize journal file if not present.
    void init_journal();

    // Recover next_sequence from journal tail.
    void recover_sequence();
};

}  // namespace jarvis::l0

#endif  // JARVIS_L0_JOURNAL_HPP