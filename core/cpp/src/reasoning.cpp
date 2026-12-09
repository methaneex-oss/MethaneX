#include "jarvis/core/reasoning.hpp"

#include <algorithm>
#include <cstdint>
#include <cmath>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>

namespace jarvis::core {
namespace {

bool same_value(const Scalar& a, const Scalar& b) noexcept { return a == b; }

struct ParsedLink { std::string key; Scalar value; };

std::optional<ParsedLink> parse_link_side(const std::string& side) {
    const auto separator = side.find('=');
    if (separator == std::string::npos || separator == 0) return std::nullopt;
    const auto key = side.substr(0, separator);
    const auto encoded = side.substr(separator + 1);
    if (encoded == "n:") return ParsedLink{key, std::monostate{}};
    if (encoded == "b:true") return ParsedLink{key, true};
    if (encoded == "b:false") return ParsedLink{key, false};
    if (encoded.starts_with("s:")) return ParsedLink{key, encoded.substr(2)};
    if (encoded.starts_with("i:")) {
        try {
            std::size_t used = 0;
            const auto integer = std::stoll(encoded.substr(2), &used);
            if (used == encoded.size() - 2) {
                return ParsedLink{key, static_cast<std::int64_t>(integer)};
            }
        } catch (...) {}
        return std::nullopt;
    }
    if (encoded.starts_with("d:")) {
        try {
            std::size_t used = 0;
            const auto number = std::stod(encoded.substr(2), &used);
            if (used == encoded.size() - 2) return ParsedLink{key, number};
        } catch (...) {}
        return std::nullopt;
    }

    // Continue accepting manually authored legacy CausalLink values.
    if (encoded == "null") return ParsedLink{key, std::monostate{}};
    if (encoded == "true") return ParsedLink{key, true};
    if (encoded == "false") return ParsedLink{key, false};
    try {
        std::size_t used = 0;
        const auto integer = std::stoll(encoded, &used);
        if (used == encoded.size()) return ParsedLink{key, static_cast<std::int64_t>(integer)};
    } catch (...) {}
    try {
        std::size_t used = 0;
        const auto number = std::stod(encoded, &used);
        if (used == encoded.size()) return ParsedLink{key, number};
    } catch (...) {}
    return ParsedLink{key, encoded};
}

} // namespace

bool ReasoningEngine::consistent(const std::vector<Belief>& beliefs) const noexcept {
    std::unordered_map<std::string, Scalar> values;
    for (const auto& belief : beliefs) {
        const auto it = values.find(belief.key);
        if (it == values.end()) values.emplace(belief.key, belief.value);
        else if (!same_value(it->second, belief.value)) return false;
    }
    return true;
}

std::vector<Belief> ReasoningEngine::infer(const std::vector<Belief>& premises,
                                           const std::vector<CausalLink>& causal_links,
                                           std::size_t max_steps) const {
    std::vector<Belief> result = premises;
    if (max_steps == 0) return result;

    std::unordered_map<std::string, Belief> known;
    for (const auto& belief : premises) known[belief.key] = belief;

    for (std::size_t step = 0; step < max_steps; ++step) {
        const auto snapshot = known;
        std::unordered_map<std::string, std::vector<Belief>> candidates;
        for (const auto& link : causal_links) {
            const auto cause = parse_link_side(link.cause);
            const auto effect = parse_link_side(link.effect);
            // Match the causal simulator's minimum evidence threshold. Weak
            // associations must not become facts merely because the reasoner
            // traverses them before prediction.
            if (!cause || !effect || !std::isfinite(link.strength) ||
                link.strength < 0.5) continue;
            const auto known_cause = snapshot.find(cause->key);
            if (known_cause == snapshot.end() ||
                !same_value(known_cause->second.value, cause->value)) continue;

            const double premise_confidence = std::isfinite(known_cause->second.confidence)
                ? std::clamp(known_cause->second.confidence, 0.0, 1.0) : 0.0;
            const double confidence = std::min(
                premise_confidence, std::clamp(link.strength, 0.0, 1.0));
            if (confidence < 0.5) continue;
            Belief candidate{effect->key, effect->value, confidence,
                             link.observations, 0};
            auto& alternatives = candidates[effect->key];
            const auto same = std::find_if(alternatives.begin(), alternatives.end(),
                [&](const Belief& item) { return same_value(item.value, candidate.value); });
            if (same == alternatives.end()) {
                alternatives.push_back(std::move(candidate));
            } else {
                same->confidence = std::max(same->confidence, candidate.confidence);
                same->observations = std::max(same->observations, candidate.observations);
            }
        }

        bool advanced = false;
        for (const auto& [key, alternatives] : candidates) {
            if (alternatives.empty()) continue;
            // Conflicting conclusions remain visible to solve(); they are not
            // inserted into the working state and cannot drive another step.
            if (alternatives.size() > 1) {
                result.insert(result.end(), alternatives.begin(), alternatives.end());
                continue;
            }

            const auto& candidate = alternatives.front();
            const auto existing = known.find(key);
            if (existing != known.end()) {
                if (!same_value(existing->second.value, candidate.value)) {
                    result.push_back(candidate);
                } else if (candidate.confidence > existing->second.confidence) {
                    existing->second.confidence = candidate.confidence;
                    const auto recorded = std::find_if(result.begin(), result.end(),
                        [&](const Belief& item) {
                            return item.key == key &&
                                   same_value(item.value, candidate.value);
                        });
                    if (recorded != result.end()) {
                        recorded->confidence = std::max(recorded->confidence,
                                                         candidate.confidence);
                    }
                    advanced = true;
                }
                continue;
            }

            known.emplace(key, candidate);
            result.push_back(candidate);
            advanced = true;
        }
        if (!advanced) break;
    }
    return result;
}

ReasoningResult ReasoningEngine::solve(const ReasoningProblem& problem) const {
    ReasoningResult result{};
    if (problem.premises.empty()) {
        result.kind = ReasoningKind::consistency;
        result.valid = true;
        result.confidence = 0.0;
        result.explanation = "No premises were supplied.";
        return result;
    }
    if (!consistent(problem.premises)) {
        result.kind = ReasoningKind::contradiction;
        result.valid = false;
        result.confidence = 1.0;
        result.explanation = "Premises contain incompatible values for the same belief key.";
        return result;
    }
    const auto conclusions = infer(problem.premises, problem.causal_links, problem.max_steps);
    result.conclusions = conclusions;
    if (!consistent(conclusions)) {
        result.kind = ReasoningKind::contradiction;
        result.valid = false;
        result.confidence = 1.0;
        result.explanation =
            "Premises and derived conclusions contain incompatible values for the same belief key.";
        return result;
    }
    result.valid = true;
    result.kind = conclusions.size() > problem.premises.size()
        ? ReasoningKind::deduction : ReasoningKind::consistency;
    if (result.kind == ReasoningKind::deduction) {
        double confidence = 1.0;
        for (std::size_t i = problem.premises.size(); i < conclusions.size(); ++i)
            confidence = std::min(confidence, conclusions[i].confidence);
        result.confidence = std::clamp(confidence, 0.0, 1.0);
        result.explanation = "Conclusions were derived from supplied premises and observed causal links.";
    } else {
        result.confidence = 1.0;
        result.explanation = "Premises are internally consistent; no supported new conclusion was derivable.";
    }
    return result;
}

} // namespace jarvis::core
