#pragma once

#include "cognition.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <unordered_map>
#include <vector>

namespace jarvis::core {

struct CausalPrediction {
    std::string key;
    Scalar value;
    double confidence{0.0};
    std::size_t depth{0};
};

struct SimulationResult {
    std::vector<CausalPrediction> predictions;
    double confidence{0.0};
    std::size_t depth{0};
};

// Learns empirical one-step predictive associations from the latest prior belief
// snapshot to fields observed in the current observation. Links are predictive
// hypotheses, not proof of intervention-level causation; confidence reflects
// repeated outcomes and contradictions for the same prior-state feature/effect key.
class CausalModel {
public:
    void observe_transition(const std::vector<Belief>& before, const std::vector<Belief>& after);
    std::vector<CausalLink> links() const;
    std::vector<std::pair<std::string, Scalar>> predict(const std::vector<Belief>& assumptions) const;
    SimulationResult simulate(const std::vector<Belief>& assumptions, std::size_t horizon = 2) const;

private:
    struct NumericScale {
        // A bounded rolling sample supports robust bandwidth estimation without
        // allowing a single extreme observation to inflate numeric similarity.
        std::vector<double> samples;
    };

    std::vector<CausalLink> links_;
    std::unordered_map<std::string, NumericScale> numeric_scales_;
};

} // namespace jarvis::core
