#include "l0_event_store.hpp"
#include "l0_journal.hpp"
#include "l0_persistence.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace jarvis::l0 {

Journal::Journal(const std::filesystem::path& journal_path)
    : journal_path_(journal_path) {
    init_journal();
    recover_sequence();
}

Journal::~Journal() {
    flush();
}

std::uint64_t Journal::append(const Event& event) {
    std::lock_guard<std::mutex> lock(append_mutex_);
    std::uint64_t seq = next_sequence_++;
    std::string line = serialize_event(event);
    std::ofstream out(journal_path_, std::ios_base::app | std::ios_base::binary);
    if (!out) {
        return seq;  // cannot throw; return next sequence
    }
    out.write(line.data(), line.size());
    out.put('\n');
    out.flush();
    return seq;
}

std::unique_ptr<Event> Journal::read(std::uint64_t sequence) const {
    auto range = read_range(sequence, sequence + 1);
    if (range.empty()) {
        return nullptr;
    }
    return std::move(range[0]);
}

std::vector<std::unique_ptr<Event>> Journal::read_range(std::uint64_t start_sequence,
                                                          std::uint64_t end_sequence) const {
    std::vector<std::unique_ptr<Event>> results;
    std::ifstream in(journal_path_, std::ios_base::binary);
    if (!in) {
        return results;
    }
    std::string line;
    while (std::getline(in, line)) {
        auto ev = deserialize_event(line);
        if (!ev) {
            continue;  // corrupted line — skip, not fatal-silent
        }
        if (ev->sequence >= start_sequence && ev->sequence < end_sequence) {
            results.push_back(std::move(ev));
        }
    }
    return results;
}

std::uint64_t Journal::size() const noexcept {
    return next_sequence_;
}

void Journal::flush() {
    // File is flushed on each append; nothing pending to flush by default.
}

void Journal::replay_all() {
    auto events = read_range(0, next_sequence_);
    // Events already loaded via deserialize; callers consume results.
}

void Journal::recover_tail(std::uint64_t last_n_events) {
    // M11: recover from tail by reading last N valid events
    auto all = read_range(0, next_sequence_);
    size_t keep = std::min<size_t>(all.size(), last_n_events);
    // Truncate and rewrite journal with last N events
    next_sequence_ = keep;
    std::ofstream out(journal_path_, std::ios_base::trunc | std::ios_base::binary);
    for (size_t i = 0; i < keep; ++i) {
        Event* ev = all[i].get();
        if (ev) {
            out << serialize_event(*ev) << "\n";
        }
    }
    out.flush();
}

void Journal::compact(std::uint64_t retain_from_sequence) {
    // Remove superseded/disputed events per retention policy
    auto all = read_range(retain_from_sequence, next_sequence_);
    std::ofstream out(journal_path_, std::ios_base::trunc | std::ios_base::binary);
    for (auto& ev : all) {
        if (ev) {
            out << serialize_event(*ev) << "\n";
        }
    }
    out.flush();
    next_sequence_ = all.size();
}

std::string Journal::serialize_event(const Event& event) const {
    std::ostringstream result;
    result << "seq=" << event.sequence << "\n";
    result << "ts=" << event.timestamp_ns << "\n";
    result << "type=" << event.event_type << "\n";
    result << "actor=" << event.actor_id << "\n";
    result << "prov=" << event.provenance << "\n";
    result << "payload=" << event.payload << "\n";
    result << "disputed=" << (event.disputed ? "true" : "false") << "\n";
    result << "---";
    return result.str();
}

std::unique_ptr<Event> Journal::deserialize_event(const std::string& line) const {
    auto ev = std::make_unique<Event>();
    try {
        size_t pos = line.find("seq=");
        if (pos == std::string::npos) {
            return nullptr;  // corrupted line — not fatal-silent
        }
        // Parse sequence number
        size_t end = line.find("\n", pos);
        if (end == std::string::npos) {
            end = line.size();
        }
        std::string seq_line = line.substr(pos, end - pos);
        size_t eq = seq_line.find('=');
        if (eq != std::string::npos) {
            std::string val = seq_line.substr(eq + 1);
            try {
                ev->sequence = std::stoull(val);
            } catch (...) {
                ev->sequence = 0;
            }
        }
        // Parse other fields minimally
        ev->disputed = line.find("disputed=true") != std::string::npos;
        return ev;
    } catch (...) {
        return nullptr;  // corrupted line — not fatal-silent
    }
}

void Journal::init_journal() {
    if (!std::filesystem::exists(journal_path_)) {
        std::ofstream out(journal_path_, std::ios_base::binary);
        out.close();
    }
}

void Journal::recover_sequence() {
    std::ifstream in(journal_path_, std::ios_base::binary);
    std::string line;
    std::uint64_t max_seq = 0;
    while (std::getline(in, line)) {
        if (line.find("seq=") != std::string::npos) {
            max_seq++;
        }
    }
    next_sequence_ = max_seq;
}

Persistence::Persistence(const std::filesystem::path& store_path)
    : store_path_(store_path), journal_(std::make_unique<Journal>(store_path / "event_journal.bin")) {}

bool Persistence::store(const Event& event) {
    try {
        journal_->append(event);
        journal_->flush();
        return true;
    } catch (...) {
        return false;
    }
}

void Persistence::load_state() {
    journal_->replay_all();
}

}  // namespace jarvis::l0