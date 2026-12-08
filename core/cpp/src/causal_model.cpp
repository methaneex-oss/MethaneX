#include "jarvis/core/causal_model.hpp"

#include <algorithm>
#include <charconv>
#include <system_error>
#include <limits>
#include <cmath>
#include <optional>
#include <string>
#include <type_traits>
#include <unordered_map>

namespace jarvis::core {
namespace {

std::string encode(const std::string& key, const Scalar& value) {
    return key + "=" + std::visit([](const auto& item) -> std::string {
        using T = std::decay_t<decltype(item)>;
        if constexpr (std::is_same_v<T, std::monostate>) return "n:";
        else if constexpr (std::is_same_v<T, bool>) return item ? "b:true" : "b:false";
        else if constexpr (std::is_same_v<T, std::string>) return "s:" + item;
        else if constexpr (std::is_same_v<T, double>) {
            if (item == 0.0) return "d:0";
            char buffer[64]{};
            const auto converted = std::to_chars(
                buffer, buffer + sizeof(buffer), item, std::chars_format::general,
                std::numeric_limits<double>::max_digits10);
            if (converted.ec == std::errc{}) return "d:" + std::string(buffer, converted.ptr);
            return "d:" + std::to_string(item);
        } else {
            return "i:" + std::to_string(item);
        }
    }, value);
}

Scalar decode(const std::string& text) {
    if (text == "n:") return std::monostate{};
    if (text == "b:true") return true;
    if (text == "b:false") return false;
    if (text.starts_with("s:")) return text.substr(2);
    if (text.starts_with("i:")) {
        try {
            std::size_t consumed = 0;
            const auto integer = std::stoll(text.substr(2), &consumed);
            if (consumed == text.size() - 2) return static_cast<std::int64_t>(integer);
        } catch (...) {}
        return std::monostate{};
    }
    if (text.starts_with("d:")) {
        try {
            std::size_t consumed = 0;
            const auto number = std::stod(text.substr(2), &consumed);
            if (consumed == text.size() - 2) return number;
        } catch (...) {}
        return std::monostate{};
    }

    // Backward compatibility for links created before typed scalar encoding.
    if (text == "null") return std::monostate{};
    if (text == "true") return true;
    if (text == "false") return false;
    try {
        std::size_t consumed = 0;
        const auto integer = std::stoll(text, &consumed);
        if (consumed == text.size()) return static_cast<std::int64_t>(integer);
    } catch (...) {}
    try {
        std::size_t consumed = 0;
        const auto number = std::stod(text, &consumed);
        if (consumed == text.size()) return number;
    } catch (...) {}
    return text;
}

std::pair<std::string, Scalar> decode_effect(const std::string& encoded) {
    const auto separator = encoded.find('=');
    if (separator == std::string::npos) return {encoded, std::monostate{}};
    return {encoded.substr(0, separator), decode(encoded.substr(separator + 1))};
}

struct NumericToken {
    std::string key;
    char type{'d'};
    double value{0.0};
};

constexpr std::int64_t max_exact_numeric_integer = 9007199254740991LL;

std::optional<NumericToken> decode_numeric_token(const std::string& encoded) {
    const auto separator = encoded.find('=');
    if (separator == std::string::npos || separator + 2 >= encoded.size() ||
        encoded[separator + 2] != ':') return std::nullopt;
    const char type = encoded[separator + 1];
    if (type == 'i') {
        try {
            std::size_t consumed = 0;
            const auto integer = std::stoll(encoded.substr(separator + 3), &consumed);
            if (consumed != encoded.size() - separator - 3 ||
                integer > max_exact_numeric_integer || integer < -max_exact_numeric_integer) {
                return std::nullopt;
            }
            return NumericToken{encoded.substr(0, separator), type,
                                static_cast<double>(integer)};
        } catch (...) {
            return std::nullopt;
        }
    }
    if (type != 'd') return std::nullopt;
    try {
        std::size_t consumed = 0;
        const double value = std::stod(encoded.substr(separator + 3), &consumed);
        if (consumed != encoded.size() - separator - 3 || !std::isfinite(value)) {
            return std::nullopt;
        }
        return NumericToken{encoded.substr(0, separator), type, value};
    } catch (...) {
        return std::nullopt;
    }
}

std::string numeric_scale_key(const std::string& key, char type) {
    return key + '\x1f' + type;
}

double median(std::vector<double> values) {
    if (values.empty()) return 0.0;
    const auto middle = values.begin() + static_cast<std::ptrdiff_t>(values.size() / 2);
    std::nth_element(values.begin(), middle, values.end());
    const double upper = *middle;
    if (values.size() % 2 != 0) return upper;
    const auto lower = std::max_element(values.begin(), middle);
    return (*lower / 2.0) + (upper / 2.0);
}

double robust_standard_deviation(const std::vector<double>& samples) {
    if (samples.size() < 2) return 0.0;
    const double center = median(samples);
    std::vector<double> deviations;
    deviations.reserve(samples.size());
    for (const double sample : samples) deviations.push_back(std::abs(sample - center));
    const double mad = median(std::move(deviations));
    double scale = 1.4826 * mad;
    if (scale <= 1e-12) {
        auto ordered = samples;
        std::sort(ordered.begin(), ordered.end());
        const auto quantile = [&](double probability) {
            const double index = probability * static_cast<double>(ordered.size() - 1);
            const auto lower = static_cast<std::size_t>(index);
            const auto upper = std::min(lower + 1, ordered.size() - 1);
            const double fraction = index - static_cast<double>(lower);
            return ordered[lower] * (1.0 - fraction) + ordered[upper] * fraction;
        };
        scale = (quantile(0.75) - quantile(0.25)) / 1.349;
    }
    return std::isfinite(scale) && scale > 1e-12 ? scale : 0.0;
}

}

void CausalModel::observe_transition(const std::vector<Belief>& before,
                                     const std::vector<Belief>& after) {
    if (before.empty() || after.empty()) return;

    // Belief.updated_sequence identifies the latest prior belief snapshot and the
    // fields observed in the current experience. Use that prior snapshot as the
    // cause context and only current observation fields as transition outcomes.
    // This is a predictive temporal association, not proof of intervention-level
    // causation. Stale fields from older partial observations are excluded.
    const auto latest_sequence = [](const std::vector<Belief>& beliefs) {
        std::uint64_t latest = 0;
        for (const auto& belief : beliefs) {
            latest = std::max(latest, belief.updated_sequence);
        }
        return latest;
    };
    const auto previous_sequence = latest_sequence(before);
    const auto current_sequence = latest_sequence(after);
    if (previous_sequence == 0 || current_sequence <= previous_sequence) return;

    std::vector<const Belief*> causes;
    std::vector<const Belief*> effects;
    for (const auto& belief : before) {
        if (belief.updated_sequence == previous_sequence && belief.confidence > 0.0) {
            causes.push_back(&belief);
        }
    }
    for (const auto& belief : after) {
        if (belief.updated_sequence == current_sequence) {
            effects.push_back(&belief);
        }
    }
    if (causes.empty() || effects.empty()) return;

    for (const auto* cause_belief : causes) {
        const auto cause = encode(cause_belief->key, cause_belief->value);
        std::optional<std::pair<char, double>> numeric_sample;
        if (const auto numeric = std::get_if<double>(&cause_belief->value);
            numeric != nullptr && std::isfinite(*numeric)) {
            numeric_sample = std::pair{'d', *numeric};
        } else if (const auto integer = std::get_if<std::int64_t>(&cause_belief->value);
                   integer != nullptr && *integer <= max_exact_numeric_integer &&
                   *integer >= -max_exact_numeric_integer) {
            numeric_sample = std::pair{'i', static_cast<double>(*integer)};
        }
        if (numeric_sample.has_value()) {
            auto& samples = numeric_scales_[
                numeric_scale_key(cause_belief->key, numeric_sample->first)].samples;
            constexpr std::size_t maximum_numeric_samples = 256;
            if (samples.size() == maximum_numeric_samples) samples.erase(samples.begin());
            samples.push_back(numeric_sample->second);
        }
        for (const auto* effect_belief : effects) {
            if (cause_belief->key == effect_belief->key) continue;
            const auto consequence = encode(effect_belief->key, effect_belief->value);
            bool matched = false;
            std::uint64_t prior_exposures = 0;

            for (auto& link : links_) {
                if (link.cause != cause) continue;
                const auto separator = link.effect.find('=');
                const auto linked_effect_key = link.effect.substr(0, separator);
                if (linked_effect_key != effect_belief->key) continue;

                const auto total = link.observations >
                    std::numeric_limits<std::uint64_t>::max() - link.contradictions
                    ? std::numeric_limits<std::uint64_t>::max()
                    : link.observations + link.contradictions;
                prior_exposures = std::max(prior_exposures, total);
                if (link.effect == consequence) {
                    ++link.observations;
                    matched = true;
                } else {
                    ++link.contradictions;
                }
                // A uniform Beta(1,1) prior prevents one transition from
                // producing certainty. Confidence is empirical support for this
                // outcome among transitions observed under the same prior state.
                link.strength = std::clamp(
                    (1.0 + static_cast<double>(link.observations)) /
                    (2.0 + static_cast<double>(link.observations) +
                     static_cast<double>(link.contradictions)),
                    0.0, 1.0);
            }

            if (!matched) {
                const auto contradictions = prior_exposures;
                const double strength = 2.0 /
                    (3.0 + static_cast<double>(contradictions));
                links_.push_back(CausalLink{cause, consequence, strength, 1, contradictions});
            }
        }
    }
}

std::vector<CausalLink> CausalModel::links() const {
    return links_;
}

SimulationResult CausalModel::simulate(const std::vector<Belief>& assumptions,
                                       std::size_t horizon) const {
    SimulationResult result;
    result.depth = std::min<std::size_t>(std::max<std::size_t>(horizon, 1), 8);
    if (assumptions.empty()) return result;

    std::vector<std::string> frontier;
    frontier.reserve(assumptions.size());
    for (const auto& assumption : assumptions) frontier.push_back(encode(assumption.key, assumption.value));

    const auto similarity = [&](const std::string& stored_cause,
                                const std::string& assumed_cause) {
        if (stored_cause == assumed_cause) return 1.0;
        const auto stored = decode_numeric_token(stored_cause);
        const auto assumed = decode_numeric_token(assumed_cause);
        if (!stored || !assumed || stored->key != assumed->key ||
            stored->type != assumed->type) return 0.0;
        const auto scale = numeric_scales_.find(numeric_scale_key(stored->key, stored->type));
        if (scale == numeric_scales_.end()) return 0.0;
        const double standard_deviation = robust_standard_deviation(scale->second.samples);
        if (standard_deviation <= 0.0) return 0.0;
        const double z_score = (stored->value - assumed->value) / standard_deviation;
        if (!std::isfinite(z_score)) return 0.0;
        const double value = std::exp(-0.5 * z_score * z_score);
        return value >= 0.05 ? value : 0.0;
    };

    // Keep every distinct outcome tied at the strongest confidence for a key.
    // Equal-strength conflicts are ambiguous evidence, not a license to choose
    // whichever link happened to appear first in container iteration order.
    std::unordered_map<std::string, std::vector<CausalPrediction>> predicted;
    for (std::size_t depth = 1; depth <= result.depth && !frontier.empty(); ++depth) {
        std::vector<std::string> next;
        for (const auto& cause : frontier) {
            for (const auto& link : links_) {
                const double cause_similarity = similarity(link.cause, cause);
                if (cause_similarity <= 0.0) continue;
                const auto [key, value] = decode_effect(link.effect);
                const double confidence = std::clamp(
                    link.strength * cause_similarity *
                    std::pow(0.92, static_cast<double>(depth - 1)), 0.0, 1.0);
                if (confidence < 0.5) continue;
                auto& candidates = predicted[key];
                if (candidates.empty() || confidence > candidates.front().confidence + 1e-12) {
                    candidates.clear();
                    candidates.push_back(CausalPrediction{key, value, confidence, depth});
                } else if (std::abs(confidence - candidates.front().confidence) <= 1e-12) {
                    const bool duplicate = std::any_of(candidates.begin(), candidates.end(),
                        [&](const CausalPrediction& candidate) { return candidate.value == value; });
                    if (!duplicate) {
                        candidates.push_back(CausalPrediction{key, value, confidence, depth});
                    }
                }
            }
        }
        // Only a uniquely supported outcome may become an assumption at the
        // next depth. Ambiguous alternatives must not leak into downstream
        // predictions as if either one had been established.
        for (const auto& [_, candidates] : predicted) {
            if (candidates.size() == 1 && candidates.front().depth == depth) {
                next.push_back(encode(candidates.front().key, candidates.front().value));
            }
        }
        frontier = std::move(next);
    }

    result.predictions.reserve(predicted.size());
    double total_confidence = 0.0;
    for (const auto& [_, candidates] : predicted) {
        if (candidates.size() != 1) continue;
        total_confidence += candidates.front().confidence;
        result.predictions.push_back(candidates.front());
    }
    std::sort(result.predictions.begin(), result.predictions.end(), [](const CausalPrediction& lhs, const CausalPrediction& rhs) {
        if (lhs.confidence != rhs.confidence) return lhs.confidence > rhs.confidence;
        if (lhs.depth != rhs.depth) return lhs.depth < rhs.depth;
        return lhs.key < rhs.key;
    });
    result.confidence = predicted.empty() ? 0.0 : total_confidence / static_cast<double>(predicted.size());
    return result;
}

std::vector<std::pair<std::string, Scalar>> CausalModel::predict(const std::vector<Belief>& assumptions) const {
    const auto simulation = simulate(assumptions, 1);
    std::vector<std::pair<std::string, Scalar>> result;
    result.reserve(simulation.predictions.size());
    for (const auto& prediction : simulation.predictions) result.emplace_back(prediction.key, prediction.value);
    return result;
}

} // namespace jarvis::core
