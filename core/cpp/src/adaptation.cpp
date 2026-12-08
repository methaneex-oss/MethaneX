#include "jarvis/core/adaptation.hpp"

#include <algorithm>
#include <cmath>

namespace jarvis::core {

double normalized_prediction_error(double predicted, double actual) noexcept {
    if (!std::isfinite(predicted) || !std::isfinite(actual)) return 1.0;
    const double scale = std::max(1.0, std::max(std::abs(predicted), std::abs(actual)));
    const double normalized_difference = std::abs(actual / scale - predicted / scale);
    return std::clamp(normalized_difference, 0.0, 1.0);
}

AdaptiveMetric AdaptationModel::observe(const std::string& key, double predicted, double actual) {
    auto& metric = metrics_[key];
    if (!std::isfinite(predicted) || !std::isfinite(actual)) return metric;

    const double error = normalized_prediction_error(predicted, actual);
    ++metric.observations;
    const double rate = 1.0 / static_cast<double>(metric.observations);
    metric.mean_error += (error - metric.mean_error) * rate;
    // Estimate remains in the source variable's native units. Weighted updates
    // avoid overflowing the intermediate (actual - estimate) for large values.
    metric.estimate = metric.estimate * (1.0 - rate) + actual * rate;
    metric.mean_error = std::clamp(metric.mean_error, 0.0, 1.0);
    return metric;
}

const AdaptiveMetric* AdaptationModel::metric(const std::string& key) const noexcept {
    const auto it = metrics_.find(key);
    return it == metrics_.end() ? nullptr : &it->second;
}

double AdaptationModel::confidence(const std::string& key) const noexcept {
    const auto* value = metric(key);
    if (value == nullptr || value->observations == 0) return 0.0;
    const double experience = 1.0 - std::exp(-static_cast<double>(value->observations) / 8.0);
    return std::clamp((1.0 - value->mean_error) * experience, 0.0, 1.0);
}

} // namespace jarvis::core
