#pragma once

#include "event.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace jarvis::core {

struct Belief {
    std::string key;
    Scalar value;
    double confidence{0.5};
    std::uint64_t observations{0};
    std::uint64_t updated_sequence{0};
};

struct Prediction {
    std::string key;
    Scalar predicted;
    double confidence{0.0};
    std::uint64_t created_sequence{0};
    bool resolved{false};
    double error{0.0};
    // Stable semantic key shared by related predictions across cognitive cycles.
    // The unique key above still identifies one independently resolvable prediction.
    std::string learning_key;
};

struct CausalLink {
    std::string cause;
    std::string effect;
    double strength{0.5};
    // Number of observed transitions supporting this exact effect value.
    std::uint64_t observations{0};
    // Number of transitions with the same cause/effect key but another value.
    std::uint64_t contradictions{0};
};

enum class DecisionOutcome : std::uint8_t {
    act,
    defer,
    observe,
    ask_clarify,
    recommend,
    reject,
    escalate,
};

struct CandidateAction {
    std::string name;
    double utility{0.0};
    double expected_value{0.0};
    double risk{0.0};
    double reversibility{1.0};
    double resource_cost{0.0};
    double expected_consequence{0.0};
    double urgency{0.0};
    DecisionOutcome preferred_outcome{DecisionOutcome::act};
    std::vector<std::string> required_permissions;
};

struct DecisionContext {
    double goal_priority{0.0};
    double goal_progress{0.0};
    double plan_expected_value{0.0};
    double plan_risk{0.0};
    double resource_budget{0.0};
    double uncertainty{0.0};
    double threat{0.0};
    double deadline_pressure{0.0};
    // Confidence in the model-generated predictions used to estimate action value.
    double prediction_confidence{1.0};
};

struct Decision {
    CandidateAction action;
    double score{0.0};
    DecisionOutcome outcome{DecisionOutcome::defer};
};

} // namespace jarvis::core
