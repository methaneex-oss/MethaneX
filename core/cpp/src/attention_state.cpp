#include "jarvis/core/attention_state.hpp"

#include <algorithm>
#include <utility>

namespace jarvis::core {

void AttentionState::ingest(const AttentionSignal& signal, std::uint64_t cycle) {
    if (signal.key.empty()) return;
    current_cycle_ = std::max(current_cycle_, cycle);
    auto& context = contexts_[signal.key];
    context.key = signal.key;
    const double incoming = std::clamp(signal.salience, 0.0, 1.0);
    const double previous_observations = static_cast<double>(context.observations);
    const double next_observations = previous_observations + 1.0;
    context.salience = std::clamp(
        (context.salience * previous_observations + incoming) / next_observations, 0.0, 1.0);
    const double priority_sample = std::clamp(
        (incoming + std::clamp(signal.urgency, 0.0, 1.0)) / 2.0, 0.0, 1.0);
    context.priority = std::clamp(
        (context.priority * previous_observations + priority_sample) / next_observations, 0.0, 1.0);
    context.last_seen = cycle;
    ++context.observations;
}

void AttentionState::reinforce(const std::string& key, double reward) {
    if (key.empty()) return;
    auto it = contexts_.find(key);
    if (it == contexts_.end()) return;
    const double r = std::clamp(reward, 0.0, 1.0);
    it->second.priority = std::clamp(it->second.priority + r, 0.0, 1.0);
    it->second.salience = std::clamp(it->second.salience + r, 0.0, 1.0);
}

void AttentionState::suppress(const std::string& key, double penalty) {
    if (key.empty()) return;
    auto it = contexts_.find(key);
    if (it == contexts_.end()) return;
    const double p = std::clamp(penalty, 0.0, 1.0);
    it->second.priority = std::clamp(it->second.priority - p, 0.0, 1.0);
    it->second.salience = std::clamp(it->second.salience - p, 0.0, 1.0);
}

std::vector<AttentionContext> AttentionState::focus(std::size_t limit) const {
    std::vector<AttentionContext> result;
    result.reserve(contexts_.size());
    for (const auto& [_, context] : contexts_) result.push_back(context);
    std::sort(result.begin(), result.end(), [&](const auto& a, const auto& b) {
        const auto age_a = current_cycle_ >= a.last_seen
            ? current_cycle_ - a.last_seen : 0;
        const auto age_b = current_cycle_ >= b.last_seen
            ? current_cycle_ - b.last_seen : 0;
        const double as = (a.salience + a.priority) /
            (1.0 + static_cast<double>(age_a));
        const double bs = (b.salience + b.priority) /
            (1.0 + static_cast<double>(age_b));
        return as > bs;
    });
    if (result.size() > limit) result.resize(limit);
    for (auto& context : result) context.focused = true;
    return result;
}

const AttentionContext* AttentionState::get(const std::string& key) const noexcept {
    const auto it = contexts_.find(key);
    return it == contexts_.end() ? nullptr : &it->second;
}

void AttentionState::clear() {
    contexts_.clear();
    current_cycle_ = 0;
}

} // namespace jarvis::core
