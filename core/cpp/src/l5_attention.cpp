// L5 Attention Implementation
#include "l5_attention.hpp"

namespace jarvis::l5 {

AttentionManager::AttentionManager(double total_budget)
    : total_budget_(total_budget) {}

void AttentionManager::add_candidate(const AttentionCandidate& candidate) {
    std::lock_guard<std::mutex> lock(mutex_);
    candidates_[candidate.candidate_id] = candidate;
}

std::vector<AttentionAllocation> AttentionManager::allocate() {
    std::lock_guard<std::mutex> lock(mutex_);
    decay_scores();

    // Compute scores for all candidates
    double total_score = 0.0;
    std::map<std::string, double> scores;
    for (const auto& [id, cand] : candidates_) {
        double score = compute_attention_score(cand);
        scores[id] = score;
        total_score += score;
    }

    // Allocate budget proportionally
    std::vector<AttentionAllocation> result;
    if (total_score <= 0.0) return result;

    for (const auto& [id, cand] : candidates_) {
        AttentionAllocation alloc;
        alloc.candidate_id = id;
        alloc.allocated_weight = scores[id] / total_score;
        alloc.cpu_budget_ms = alloc.allocated_weight * total_budget_ * 1000.0;
        alloc.memory_budget_kb = alloc.allocated_weight * 100000.0;
        alloc.active = alloc.allocated_weight > 0.05; // threshold
        allocations_[id] = alloc;
        result.push_back(alloc);
    }
    return result;
}

void AttentionManager::update_score(const std::string& candidate_id, const std::string& field, double value) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = candidates_.find(candidate_id);
    if (it == candidates_.end()) return;

    if (field == "relevance") it->second.relevance = value;
    else if (field == "urgency") it->second.urgency = value;
    else if (field == "novelty") it->second.novelty = value;
    else if (field == "risk") it->second.risk = value;
    else if (field == "goal_alignment") it->second.goal_alignment = value;
    else if (field == "uncertainty") it->second.uncertainty = value;
    else if (field == "context_score") it->second.context_score = value;
}

void AttentionManager::remove_candidate(const std::string& candidate_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    candidates_.erase(candidate_id);
    allocations_.erase(candidate_id);
}

std::vector<AttentionAllocation> AttentionManager::current_allocations() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<AttentionAllocation> result;
    for (const auto& [id, alloc] : allocations_) {
        result.push_back(alloc);
    }
    return result;
}

double AttentionManager::total_budget() const {
    return total_budget_;
}

double AttentionManager::compute_attention_score(const AttentionCandidate& c) const {
    // Weighted sum of attention factors
    double score = 0.25 * c.relevance +
                   0.20 * c.urgency +
                   0.15 * c.novelty +
                   0.15 * c.risk +
                   0.15 * c.goal_alignment +
                   0.10 * (1.0 - c.uncertainty) +
                   0.10 * c.context_score;
    return score;
}

void AttentionManager::decay_scores() {
    // Reduce scores of candidates over time to prioritize recent ones
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    for (auto& [id, cand] : candidates_) {
        double age_ms = static_cast<double>(now - cand.timestamp_ms);
        double decay_factor = std::exp(-attention_decay_rate_ * age_ms / 1000.0);
        cand.relevance *= decay_factor;
        cand.urgency *= decay_factor;
        cand.novelty *= decay_factor;
    }
}

}  // namespace jarvis::l5