#include "jarvis/core/attention.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace jarvis::core {

namespace {

double normalized_weight(double value) noexcept {
    return std::isfinite(value) ? std::max(0.0, value) : 0.0;
}

double finite_feature(double value, double fallback = 0.0) noexcept {
    return std::isfinite(value) ? std::clamp(value, 0.0, 1.0) : fallback;
}

bool finite_signal(const AttentionSignal& signal) noexcept {
    return std::isfinite(signal.novelty) &&
           std::isfinite(signal.uncertainty) &&
           std::isfinite(signal.urgency);
}

double saturating_add(double current, double increment) noexcept {
    const double maximum = std::numeric_limits<double>::max();
    return increment > maximum - current ? maximum : current + increment;
}

AttentionPolicy sanitized_policy(AttentionPolicy policy) noexcept {
    policy.novelty_weight = normalized_weight(policy.novelty_weight);
    policy.uncertainty_weight = normalized_weight(policy.uncertainty_weight);
    policy.urgency_weight = normalized_weight(policy.urgency_weight);
    return policy;
}

} // namespace

AttentionModel::AttentionModel(AttentionPolicy policy) noexcept
    : policy_(sanitized_policy(policy)) {}

AttentionSignal AttentionModel::score(const Event& event, double novelty,
                                      double strongest_belief) const {
    const double bounded_novelty = finite_feature(novelty);
    const double uncertainty = 1.0 - finite_feature(strongest_belief, 1.0);
    double urgency = 0.0;
    if (const auto it = event.data.find("urgency"); it != event.data.end()) {
        if (const auto p = std::get_if<double>(&it->second)) urgency = finite_feature(*p);
        else if (const auto p = std::get_if<std::int64_t>(&it->second))
            urgency = finite_feature(static_cast<double>(*p));
        else if (const auto p = std::get_if<bool>(&it->second)) urgency = *p ? 1.0 : 0.0;
    }

    // Scale weights before summing so even very large finite policy values
    // cannot overflow the normalization denominator.
    const double novelty_weight = normalized_weight(policy_.novelty_weight);
    const double uncertainty_weight = normalized_weight(policy_.uncertainty_weight);
    const double urgency_weight = normalized_weight(policy_.urgency_weight);
    const double scale = std::max({novelty_weight, uncertainty_weight, urgency_weight});

    double salience = 0.0;
    if (scale > 0.0) {
        const double n = novelty_weight / scale;
        const double u = uncertainty_weight / scale;
        const double r = urgency_weight / scale;
        const double total = n + u + r;
        salience = (bounded_novelty * n + uncertainty * u + urgency * r) / total;
    }
    return AttentionSignal{event.kind, finite_feature(salience), bounded_novelty,
                           uncertainty, urgency};
}

std::vector<AttentionSignal> AttentionModel::focus(const std::vector<Event>& events,
                                                    double strongest_belief) const {
    std::vector<AttentionSignal> result;
    result.reserve(events.size());
    for (const auto& event : events) result.push_back(score(event, 1.0, strongest_belief));
    std::sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return a.salience > b.salience;
    });
    return result;
}

void AttentionModel::reinforce(const AttentionSignal& signal, double reward) {
    if (!std::isfinite(reward) || !finite_signal(signal)) return;
    const double r = std::clamp(reward, 0.0, 1.0);
    if (r <= 0.0) return;
    policy_.novelty_weight = saturating_add(normalized_weight(policy_.novelty_weight),
                                            r * finite_feature(signal.novelty));
    policy_.uncertainty_weight = saturating_add(normalized_weight(policy_.uncertainty_weight),
                                                 r * finite_feature(signal.uncertainty));
    policy_.urgency_weight = saturating_add(normalized_weight(policy_.urgency_weight),
                                            r * finite_feature(signal.urgency));
}

void AttentionModel::suppress(const AttentionSignal& signal, double penalty) {
    if (!std::isfinite(penalty) || !finite_signal(signal)) return;
    const double p = std::clamp(penalty, 0.0, 1.0);
    if (p <= 0.0) return;
    policy_.novelty_weight = std::max(0.0, normalized_weight(policy_.novelty_weight) -
                                           p * finite_feature(signal.novelty));
    policy_.uncertainty_weight = std::max(0.0, normalized_weight(policy_.uncertainty_weight) -
                                                p * finite_feature(signal.uncertainty));
    policy_.urgency_weight = std::max(0.0, normalized_weight(policy_.urgency_weight) -
                                           p * finite_feature(signal.urgency));
}

void AttentionModel::set_policy(AttentionPolicy policy) noexcept {
    policy_ = sanitized_policy(policy);
}

AttentionPolicy AttentionModel::policy() const noexcept {
    return policy_;
}

} // namespace jarvis::core
