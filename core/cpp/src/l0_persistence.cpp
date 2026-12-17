#include "l0_persistence.hpp"
#include "l0_journal.hpp"
#include <fstream>
#include <sstream>

namespace jarvis::l0 {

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