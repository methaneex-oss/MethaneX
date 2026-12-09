#include "jarvis/core/attention_state.hpp"

#include <algorithm>
#include <utility>

namespace jarvis::core {
namespace {
constexpr std::size_t kMaxAttentionContexts = 256;

double focus_score(const AttentionContext& context, std::uint64_t current_cycle) {
    const auto age = current_cycle >= context.last_seen
        ? current_cycle - context.last_seen : 0;
    return (context.salience + context.priority) /
        (1.0 + static_cast<double>(age));
}
} // namespace

void AttentionState::ingest(const AttentionSignal& signal, std::uint64_t cycle) {
    if (signal.key.empty()) return;
    current_cycle_ = std::max(current_cycle_, cycle);
    if (!contexts_.contains(signal.key) &&
        contexts_.size() >= kMaxAttentionContexts) {
        const auto victim = std::min_element(
            contexts_.begin(), contexts_.end(),
            [&](const auto& a, const auto& b) {
                return focus_score(a.second, current_cycle_) <
                       focus_score(b.second, current_cycle_);
            });
        if (victim != contexts_.end()) contexts_.erase(victim);
    }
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
        return focus_score(a, current_cycle_) > focus_score(b, current_cycle_);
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
