#include "l3_world_model.hpp"
#include <chrono>

namespace jarvis::l3 {

WorldModel::WorldModel() {}

void WorldModel::add_fact(const WorldFact& fact) {
    std::lock_guard<std::mutex> lock(model_mutex_);
    auto f = fact;
    f.fact_id = next_fact_id();
    f.created_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    f.last_updated_ms = f.created_at_ms;
    facts_[f.fact_id] = f;
}

std::vector<WorldFact> WorldModel::facts_for_entity(const std::string& entity_id) const {
    std::lock_guard<std::mutex> lock(model_mutex_);
    std::vector<WorldFact> result;
    for (const auto& [id, fact] : facts_) {
        for (const auto& e : fact.entities_involved) {
            if (e == entity_id) {
                result.push_back(fact);
                break;
            }
        }
    }
    return result;
}

std::vector<WorldFact> WorldModel::facts_by_validity(ValidityStatus status) const {
    std::lock_guard<std::mutex> lock(model_mutex_);
    std::vector<WorldFact> result;
    for (const auto& [id, fact] : facts_) {
        if (fact.validity == status) {
            result.push_back(fact);
        }
    }
    return result;
}

void WorldModel::mark_contradicted(const std::string& fact_id, const std::string& contradicting_fact_id) {
    std::lock_guard<std::mutex> lock(model_mutex_);
    auto it = facts_.find(fact_id);
    if (it != facts_.end()) {
        it->second.validity = ValidityStatus::CONTRADICTED;
        it->second.contradicted_by.push_back(contradicting_fact_id);
        // Also mark the contradicting fact
        auto it2 = facts_.find(contradicting_fact_id);
        if (it2 != facts_.end()) {
            it2->second.validity = ValidityStatus::CONTRADICTED;
            it2->second.contradicted_by.push_back(fact_id);
        }
    }
}

void WorldModel::resolve_contradiction(const std::string& fact_id_a, const std::string& fact_id_b) {
    std::lock_guard<std::mutex> lock(model_mutex_);
    // Keep both as disputed (per Phase 4: conflicting facts AND relations retained as disputed)
    auto it_a = facts_.find(fact_id_a);
    auto it_b = facts_.find(fact_id_b);
    if (it_a != facts_.end()) it_a->second.validity = ValidityStatus::CONTRADICTED;
    if (it_b != facts_.end()) it_b->second.validity = ValidityStatus::CONTRADICTED;
    // Do NOT discard either — both retained as disputed
}

void WorldModel::mark_stale_facts(std::uint64_t max_age_ms) {
    std::lock_guard<std::mutex> lock(model_mutex_);
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    for (auto& [id, fact] : facts_) {
        if (now - fact.last_updated_ms > max_age_ms) {
            fact.validity = ValidityStatus::STALE;
        }
    }
}

void WorldModel::add_transition(const StateTransition& transition) {
    std::lock_guard<std::mutex> lock(model_mutex_);
    auto t = transition;
    t.transition_id = next_transition_id();
    t.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    transitions_[t.transition_id] = t;
}

std::vector<StateTransition> WorldModel::transitions_for_entity(const std::string& entity_id) const {
    std::lock_guard<std::mutex> lock(model_mutex_);
    std::vector<StateTransition> result;
    // Find facts involving this entity, then get transitions
    for (const auto& [id, fact] : facts_) {
        for (const auto& e : fact.entities_involved) {
            if (e == entity_id) {
                // Could add transitions linked to this fact
            }
        }
    }
    return result;
}

void WorldModel::add_environment(const Environment& env) {
    std::lock_guard<std::mutex> lock(model_mutex_);
    auto e = env;
    e.environment_id = next_env_id();
    e.created_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    e.last_modified_ms = e.created_at_ms;
    environments_[e.environment_id] = e;
}

std::optional<Environment> WorldModel::get_environment(const std::string& env_id) const {
    std::lock_guard<std::mutex> lock(model_mutex_);
    auto it = environments_.find(env_id);
    if (it != environments_.end()) {
        return it->second;
    }
    return std::nullopt;
}

void WorldModel::update_env_state(
    const std::string& env_id,
    const std::string& key,
    const std::string& value
) {
    std::lock_guard<std::mutex> lock(model_mutex_);
    auto it = environments_.find(env_id);
    if (it != environments_.end()) {
        it->second.state_variables[key] = value;
        it->second.last_modified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
}

std::vector<WorldFact> WorldModel::all_facts() const {
    std::lock_guard<std::mutex> lock(model_mutex_);
    std::vector<WorldFact> result;
    for (const auto& [id, fact] : facts_) {
        result.push_back(fact);
    }
    return result;
}

void WorldModel::compact() {
    std::lock_guard<std::mutex> lock(model_mutex_);
    // Remove superseded facts, keep contradictory as disputed
    std::vector<std::string> to_remove;
    for (auto& [id, fact] : facts_) {
        if (fact.validity == ValidityStatus::SUPERSEDED) {
            to_remove.push_back(id);
        }
    }
    for (const auto& id : to_remove) {
        facts_.erase(id);
    }
}

double WorldModel::coherence_score() const {
    std::lock_guard<std::mutex> lock(model_mutex_);
    if (facts_.empty()) return 1.0;
    int contradictory = 0;
    for (const auto& [id, fact] : facts_) {
        if (fact.validity == ValidityStatus::CONTRADICTED) contradictory++;
    }
    return 1.0 - static_cast<double>(contradictory) / facts_.size();
}

bool WorldModel::facts_contradict(const WorldFact& a, const WorldFact& b) const {
    // Simple contradiction: same entities, mutually exclusive propositions
    if (a.proposition == b.proposition) return false;
    bool shared_entity = false;
    for (const auto& ea : a.entities_involved) {
        for (const auto& eb : b.entities_involved) {
            if (ea == eb) { shared_entity = true; break; }
        }
        if (shared_entity) break;
    }
    return shared_entity && a.confidence > 0.5 && b.confidence > 0.5;
}

std::string WorldModel::next_fact_id() {
    return "fact-" + std::to_string(next_fact_id_++);
}

std::string WorldModel::next_transition_id() {
    return "trans-" + std::to_string(next_transition_id_++);
}

std::string WorldModel::next_env_id() {
    return "env-" + std::to_string(next_env_id_++);
}

}  // namespace jarvis::l3