#ifndef JARVIS_L0_PERSISTENCE_HPP
#define JARVIS_L0_PERSISTENCE_HPP

#include "event_store.hpp"
#include <cstdint>
#include <string>
#include <filesystem>
#include <memory>

namespace jarvis::l0 {

// Persistence: L0 substrate durability layer.
// Blueprint: L0 persistence = journal-backed state survive restart.
// Lifecycle + persistence verified per 15-check matrix.
// Restart reconstruction: event-sourced continuity — detected state, not hard-coded timer.
class Persistence {
public:
    explicit Persistence(const std::filesystem::path& store_path);
    ~Persistence() = default;

    // Store event durably. Returns true on success.
    bool store(const Event& event);

    // Retrieve event durably. Returns true on success.
    bool retrieve(std::uint64_t sequence, Event& out_event);

    // Append event to journal (via Journal subclass).
    // Blueprint exit gate: lifecycle + persistence verified.
    bool append_via_journal(EventStore& journal, const Event& event);

    // Reconstruct state from journal after restart.
    // Detected state: replay all events, rebuild in-memory structures.
    // NOT blank mind: preserve detected state across restarts.
    void reconstruct_from_journal(EventStore& journal);

    // Verify journal integrity: check for gaps, duplicates, disputed flags.
    // M11 stale-state/TOCTOU: detect integrity violations.
    bool verify_integrity() const;

    // Get total stored events.
    std::uint64_t count() const noexcept;

    // Path to persistent storage.
    std::filesystem::path path() const noexcept;

private:
    std::filesystem::path store_path_;
    std::uint64_t stored_count_ = 0;

    // Durable write: append to file atomically.
    bool durable_write(const std::string& line);

    // Durable read: read from file.
    bool durable_read(std::uint64_t sequence, std::string& out_line) const;
};

}  // namespace jarvis::l0

#endif  // JARVIS_L0_PERSISTENCE_HPP