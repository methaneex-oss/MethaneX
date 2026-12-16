#ifndef JARVIS_L0_EVENT_STORE_HPP
#define JARVIS_L0_EVENT_STORE_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <mutex>
#include <memory>

namespace jarvis::l0 {

// Event: durable, immutable, typed record of an observation/action/outcome.
// Blueprint §5: L0 substrate = events/journal/concurrency/registry/persistence.
// Model identity = provenance metadata only (per terminology audit).
struct Event {
    std::uint64_t sequence = 0;          // monotonically increasing event index
    std::uint64_t timestamp_ns = 0;      // wall-clock monotonic timestamp
    std::string event_type;              // observation | action | outcome | learning | evolution
    std::string actor_id;                // provenance: originating capability/model/executor
    std::string provenance;              // provenance metadata (not role label)
    std::string payload;                 // serialized event content
    std::vector<std::uint64_t> references; // prior event sequences this event references
    bool disputed = false;               // M3: contradiction retention — mark conflicting facts
    std::vector<std::string> conflicting_with; // event sequences this contradicts
};

// EventStore: append-only durable event journal.
// Event-sourced continuity: restart reconstructs state from journal (not blank mind).
class EventStore {
public:
    virtual ~EventStore() = default;

    // Append an event atomically. Returns assigned sequence number.
    virtual std::uint64_t append(const Event& event) = 0;

    // Read event at sequence number. Returns nullopt if out of range.
    virtual std::unique_ptr<Event> read(std::uint64_t sequence) const = 0;

    // Read all events from start_sequence to end_sequence (exclusive).
    virtual std::vector<std::unique_ptr<Event>> read_range(std::uint64_t start_sequence,
                                                           std::uint64_t end_sequence) const = 0;

    // Total number of events appended.
    virtual std::uint64_t size() const noexcept = 0;

    // Flush all pending writes to durable storage.
    virtual void flush() = 0;

    // Reconstruct state by replaying all events (restart reconstruction).
    virtual void replay_all() = 0;

protected:
    mutable std::mutex append_mutex_;
};

}  // namespace jarvis::l0

#endif  // JARVIS_L0_EVENT_STORE_HPP