#pragma once

#include "event.hpp"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <unordered_map>
#include <vector>

namespace jarvis::core {

struct ContextualActionValueEstimate {
    double value{0.0};
    double confidence{0.0};
    std::size_t observations{0};
    double effective_support{0.0};
};

// Non-parametric context-conditioned reward estimator. Samples are supplied by
// Brain only after measured, verified action outcomes have been journaled.
class ContextualActionValueModel {
public:
    // Schema v1 uses stable Attributes keys and Scalar values for context.
    // Missing versions are legacy v0; unknown future versions fail closed for
    // context-conditioned samples while preserving the global reward stream.
    static constexpr std::int64_t context_schema_version = 1;
    static constexpr std::size_t max_samples_per_action = 512;
    void observe(const std::string& action, double reward, Attributes context);
    ContextualActionValueEstimate estimate(const std::string& action,
                                           const Attributes& context,
                                           double global_prior) const;
    std::size_t observations(const std::string& action) const noexcept;

private:
    struct Sample {
        Attributes context;
        double reward{0.0};
    };

    static double similarity(const Attributes& left, const Attributes& right) noexcept;
    std::unordered_map<std::string, std::deque<Sample>> samples_;
};

} // namespace jarvis::core
