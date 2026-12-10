#include "jarvis/core/attention.hpp"
#include "jarvis/core/attention_state.hpp"

#include <cassert>
#include <limits>
#include <string>
#include <cmath>
#include <iostream>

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

    // High historical salience must not monopolize attention indefinitely.
    AttentionState recency;
    recency.ingest(AttentionSignal{"stale", 1.0, 1.0, 1.0, 1.0}, 1);
    recency.ingest(AttentionSignal{"current", 0.5, 0.5, 0.5, 0.0}, 100);
    const auto recent_focus = recency.focus(1);
    assert(recent_focus.size() == 1);
    assert(recent_focus.front().key == "current");

    // Feature attention has a hard capacity bound; recent useful features
    // displace stale contexts instead of allowing an unbounded key map.
    AttentionState bounded;
    for (std::uint64_t sequence = 1; sequence <= 300; ++sequence) {
        bounded.ingest(
            AttentionSignal{"feature-" + std::to_string(sequence), 0.5, 0.5, 0.5, 0.0},
            sequence);
    }
    const auto retained = bounded.focus(512);
    assert(retained.size() == 256);
    assert(retained.front().key == "feature-300");

    // Equal-score features must have stable ordering independent of unordered
    // map insertion order, otherwise a memory-limit boundary changes recall.
    AttentionState ordered_forward;
    AttentionState ordered_reverse;
    for (const auto* key : {"alpha", "beta", "gamma", "delta"}) {
        ordered_forward.ingest(AttentionSignal{key, 0.5, 0.5, 0.5, 0.0}, 7);
    }
    for (const auto* key : {"delta", "gamma", "beta", "alpha"}) {
        ordered_reverse.ingest(AttentionSignal{key, 0.5, 0.5, 0.5, 0.0}, 7);
    }
    const auto forward_focus = ordered_forward.focus(4);
    const auto reverse_focus = ordered_reverse.focus(4);
    assert(forward_focus.size() == reverse_focus.size());
    for (std::size_t index = 0; index < forward_focus.size(); ++index) {
        assert(forward_focus[index].key == reverse_focus[index].key);
    }
    assert(forward_focus.front().key == "alpha");

    // Capacity eviction must also be deterministic when every candidate has
    // exactly the same score and arrives in a different insertion order.
    AttentionState capacity_forward;
    AttentionState capacity_reverse;
    for (int index = 0; index < 257; ++index) {
        const auto key = "capacity-" + std::to_string(index);
        capacity_forward.ingest(AttentionSignal{key, 0.5, 0.5, 0.5, 0.0}, 1);
    }
    for (int index = 256; index >= 0; --index) {
        const auto key = "capacity-" + std::to_string(index);
        capacity_reverse.ingest(AttentionSignal{key, 0.5, 0.5, 0.5, 0.0}, 1);
    }
    const auto capacity_forward_focus = capacity_forward.focus(512);
    const auto capacity_reverse_focus = capacity_reverse.focus(512);
    assert(capacity_forward_focus.size() == 256);
    assert(capacity_reverse_focus.size() == 256);
    for (std::size_t index = 0; index < capacity_forward_focus.size(); ++index) {
        assert(capacity_forward_focus[index].key == capacity_reverse_focus[index].key);
    }

    // Invalid numeric signals and feedback must not poison durable focus state.
    AttentionState finite_only;
    finite_only.ingest(AttentionSignal{
        "valid", 0.5, 0.5, 0.5, 0.0}, 1);
    const auto before_invalid = finite_only.focus(1).front().priority;
    finite_only.ingest(AttentionSignal{
        "invalid", std::numeric_limits<double>::quiet_NaN(), 0.5, 0.5, 0.0}, 2);
    finite_only.reinforce("valid", std::numeric_limits<double>::quiet_NaN());
    finite_only.suppress("valid", std::numeric_limits<double>::infinity());
    assert(finite_only.focus(1).front().key == "valid");
    assert(finite_only.focus(1).front().priority == before_invalid);
}

} // namespace

int main() {
    test_salience_is_feature_driven();
    test_policy_adapts_from_feedback();
    test_attention_state_ranks_and_learns();
    std::cout << "attention_architecture_suite: PASS\n";
    return 0;
}
