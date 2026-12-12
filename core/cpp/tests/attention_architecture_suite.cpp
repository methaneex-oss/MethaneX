#include "jarvis/core/attention.hpp"
#include "jarvis/core/attention_state.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>

using namespace jarvis::core;

namespace {

Event event_with_urgency(double urgency) {
    return Event{0, 1, "test", "event", {{"urgency", urgency}}};
}

void test_salience_is_feature_driven() {
    AttentionModel model;
    const auto low = model.score(event_with_urgency(0.0), 0.0, 1.0);
    const auto high = model.score(event_with_urgency(1.0), 1.0, 0.0);
    assert(high.salience > low.salience);
    assert(high.uncertainty > low.uncertainty);
    assert(high.urgency > low.urgency);
}

void test_policy_adapts_from_feedback() {
    AttentionModel model;
    const auto signal = model.score(event_with_urgency(1.0), 1.0, 0.0);
    const auto before = model.policy();
    model.reinforce(signal, 1.0);
    const auto after = model.policy();
    assert(after.novelty_weight >= before.novelty_weight);
    assert(after.uncertainty_weight >= before.uncertainty_weight);
    assert(after.urgency_weight >= before.urgency_weight);
}

void test_attention_state_ranks_and_learns() {
    AttentionState state;
    state.ingest(AttentionSignal{"routine", 0.2, 0.1, 0.1, 0.0}, 1);
    state.ingest(AttentionSignal{"critical", 0.9, 0.8, 0.7, 1.0}, 2);
    const auto focused = state.focus(1);
    assert(focused.size() == 1);
    assert(focused.front().key == "critical");
    const auto* context = state.get("critical");
    assert(context != nullptr);
    assert(context->observations == 1);
    const double before = context->priority;
    state.reinforce("critical", 1.0);
    assert(state.get("critical")->priority >= before);
    state.suppress("critical", 1.0);
    assert(state.get("critical")->priority <= 1.0);
}


void test_non_finite_inputs_cannot_poison_attention_policy() {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();

    AttentionModel model;
    const auto invalid = model.score(event_with_urgency(nan), nan, nan);
    assert(std::isfinite(invalid.salience));
    assert(std::isfinite(invalid.novelty));
    assert(std::isfinite(invalid.uncertainty));
    assert(std::isfinite(invalid.urgency));
    assert(invalid.salience == 0.0);
    assert(invalid.uncertainty == 0.0);

    const double maximum = std::numeric_limits<double>::max();
    AttentionModel large_weights(AttentionPolicy{maximum, maximum, maximum});
    const auto stable = large_weights.score(event_with_urgency(1.0), 1.0, 0.0);
    assert(std::isfinite(stable.salience));
    assert(stable.salience == 1.0);
    large_weights.reinforce(stable, 1.0);
    const auto bounded_weights = large_weights.policy();
    assert(std::isfinite(bounded_weights.novelty_weight));
    assert(std::isfinite(bounded_weights.uncertainty_weight));
    assert(std::isfinite(bounded_weights.urgency_weight));

    const AttentionPolicy malformed{nan, infinity, -1.0};
    AttentionModel sanitized(malformed);
    const auto initial = sanitized.policy();
    assert(std::isfinite(initial.novelty_weight) && initial.novelty_weight >= 0.0);
    assert(std::isfinite(initial.uncertainty_weight) && initial.uncertainty_weight >= 0.0);
    assert(std::isfinite(initial.urgency_weight) && initial.urgency_weight >= 0.0);

    const auto before = model.policy();
    model.reinforce(AttentionSignal{"invalid", 0.5, nan, 0.5, 0.5}, 1.0);
    const auto after_invalid_feedback = model.policy();
    assert(after_invalid_feedback.novelty_weight == before.novelty_weight);
    assert(after_invalid_feedback.uncertainty_weight == before.uncertainty_weight);
    assert(after_invalid_feedback.urgency_weight == before.urgency_weight);

    model.suppress(invalid, infinity);
    const auto after_invalid_penalty = model.policy();
    assert(after_invalid_penalty.novelty_weight == before.novelty_weight);
    assert(after_invalid_penalty.uncertainty_weight == before.uncertainty_weight);
    assert(after_invalid_penalty.urgency_weight == before.urgency_weight);

    AttentionState state;
    state.ingest(AttentionSignal{"invalid", nan, 0.5, 0.5, 0.5}, 1);
    assert(state.get("invalid") == nullptr);
    state.ingest(AttentionSignal{"valid", 0.4, 0.2, 0.3, 0.5}, 2);
    const auto* valid_context = state.get("valid");
    assert(valid_context != nullptr);
    const double priority_before = valid_context->priority;
    const double salience_before = valid_context->salience;
    state.reinforce("valid", nan);
    state.suppress("valid", infinity);
    assert(state.get("valid")->priority == priority_before);
    assert(state.get("valid")->salience == salience_before);

    sanitized.set_policy(AttentionPolicy{nan, -2.0, infinity});
    const auto replaced = sanitized.policy();
    assert(std::isfinite(replaced.novelty_weight) && replaced.novelty_weight >= 0.0);
    assert(std::isfinite(replaced.uncertainty_weight) && replaced.uncertainty_weight >= 0.0);
    assert(std::isfinite(replaced.urgency_weight) && replaced.urgency_weight >= 0.0);
}

} // namespace

int main() {
    test_salience_is_feature_driven();
    test_policy_adapts_from_feedback();
    test_attention_state_ranks_and_learns();
    test_non_finite_inputs_cannot_poison_attention_policy();
    std::cout << "attention_architecture_suite: PASS\n";
    return 0;
}
