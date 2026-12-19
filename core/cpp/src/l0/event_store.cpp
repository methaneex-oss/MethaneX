#include "jarvis/core/l0/event_store.hpp"

// EventStore implementation — base class for event-sourced persistence.
// Blueprint §5: L0 substrate = events/journal/concurrency/registry/persistence.
// Model identity = provenance metadata only — never role labels.

namespace jarvis::l0 {

// EventStore is abstract; concrete implementations live in Journal.
// This file provides shared utility if needed in future.
std::uint64_t EventStore::size() const noexcept {
    return 0;  // placeholder; Journal overrides
}

}  // namespace jarvis::l0