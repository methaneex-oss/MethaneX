#include "jarvis/core/contextual_action_value.hpp"

#include "jarvis/core/adaptation.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace jarvis::core {

void ContextualActionValueModel::observe(const std::string& action, double reward,
                                         Attributes context) {
    if (action.empty() || !std::isfinite(reward) || reward < -1.0 || reward > 1.0) return;
    for (const auto& [feature, value] : context) {
        if (feature.empty()) return;
        const auto numeric = scalar_numeric_value(value);
        if (numeric.has_value() && !std::isfinite(*numeric)) return;
    }
    auto& action_samples = samples_[action];
    if (action_samples.size() >= max_samples_per_action) action_samples.pop_front();
    action_samples.push_back(Sample{std::move(context), reward});
}

double ContextualActionValueModel::similarity(const Attributes& left,
                                              const Attributes& right) noexcept {
    if (left.empty() || right.empty()) return 0.0;

    double total = 0.0;
    std::size_t dimensions = 0;
    for (const auto& [key, left_value] : left) {
        ++dimensions;
        const auto found = right.find(key);
        if (found == right.end()) continue;

        const auto left_number = scalar_numeric_value(left_value);
        const auto right_number = scalar_numeric_value(found->second);
        if (left_number.has_value() && right_number.has_value()) {
            if (!std::isfinite(*left_number) || !std::isfinite(*right_number)) continue;
            total += 1.0 - normalized_prediction_error(*left_number, *right_number);
        } else if (!left_number.has_value() && !right_number.has_value() &&
                   scalar_equivalent(left_value, found->second)) {
            total += 1.0;
        }
    }
    for (const auto& [key, _] : right) {
        if (!left.contains(key)) ++dimensions;
    }
    if (dimensions == 0) return 0.0;
    return std::clamp(total / static_cast<double>(dimensions), 0.0, 1.0);
}

ContextualActionValueEstimate ContextualActionValueModel::estimate(
    const std::string& action, const Attributes& context, double global_prior) const {
    ContextualActionValueEstimate result;
    const double prior = std::isfinite(global_prior)
        ? std::clamp(global_prior, -1.0, 1.0) : 0.0;
    result.value = prior;

    const auto found = samples_.find(action);
    // Context-free callers retain the global estimate. A non-empty but unseen
    // context must not inherit a potentially misleading global action reward.
    if (context.empty() || found == samples_.end()) return result;

    double weighted_reward = 0.0;
    for (const auto& sample : found->second) {
        const double closeness = similarity(context, sample.context);
        // A fourth-power kernel sharply discounts weakly related contexts while
        // retaining smooth similarity for nearby numeric and categorical states.
        const double weight = closeness * closeness * closeness * closeness;
        if (weight <= 0.0) continue;
        weighted_reward += weight * sample.reward;
        result.effective_support += weight;
        ++result.observations;
    }

    // Context-conditioned estimates shrink toward neutral utility, not the
    // global action mean. This prevents an unrelated/unseen state inheriting
    // reward from another context. Two effective observations establish full
    // support; the global prior remains available only to context-free callers.
    constexpr double prior_strength = 2.0;
    const double denominator = result.effective_support + prior_strength;
    result.value = std::clamp(weighted_reward / denominator, -1.0, 1.0);
    result.confidence = std::clamp(
        result.effective_support / denominator, 0.0, 1.0);
    return result;
}

std::size_t ContextualActionValueModel::observations(const std::string& action) const noexcept {
    const auto found = samples_.find(action);
    return found == samples_.end() ? 0 : found->second.size();
}

} // namespace jarvis::core
