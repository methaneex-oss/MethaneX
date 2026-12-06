#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace jarvis::core {

using Scalar = std::variant<std::monostate, bool, std::int64_t, double, std::string>;
using Attributes = std::unordered_map<std::string, Scalar>;

inline std::optional<double> scalar_numeric_value(const Scalar& value) noexcept {
    if (const auto* number = std::get_if<double>(&value)) return *number;
    if (const auto* integer = std::get_if<std::int64_t>(&value)) {
        return static_cast<double>(*integer);
    }
    return std::nullopt;
}

inline bool scalar_equivalent(const Scalar& left, const Scalar& right) noexcept {
    const auto left_number = scalar_numeric_value(left);
    const auto right_number = scalar_numeric_value(right);
    if (left_number.has_value() && right_number.has_value()) {
        return *left_number == *right_number;
    }
    return left == right;
}

struct Event {
    std::uint64_t sequence{};
    std::uint64_t timestamp_ns{};
    std::string source;
    std::string kind;
    Attributes data;
};

struct Observation {
    Event event;
    double novelty{};
};

} // namespace jarvis::core
