#include "jarvis/core/cognitive_cycle.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <algorithm>
#include <string>
#include <utility>

using namespace jarvis::core;

int main() {
    const auto journal = std::filesystem::temp_directory_path() / "jarvis_cognitive_cycle_suite.bin";
    std::error_code ec;
    std::filesystem::remove(journal, ec);

    Brain brain(journal);
    CognitiveCycle cycle(brain);

    Goal goal;
    goal.id = "stabilize";
    goal.description = "Stabilize the observed system";
    goal.priority = 1.0;
    goal.created_cycle = 0;
    assert(brain.create_goal(goal));
    assert(brain.activate_goal(goal.id));

    CognitiveCycleInput input;
    input.observation = Event{0, 0, "sensor", "observation", {{"temperature", 42.0}, {"status", std::string("unstable")}}};
    input.candidate_actions = {
        CandidateAction{"stabilize", 0.9, 0.8, 0.2, 1.0, 1.0, 0.0, 0.8},
        CandidateAction{"inspect", 0.6, 0.5, 0.1, 1.0, 0.5, 0.0, 0.4, DecisionOutcome::recommend},
    };
    input.goal_id = goal.id;
    input.planning_horizon = 2;
    input.memory_limit = 4;
    input.reasoning_steps = 4;
    input.resource_budget = 10.0;
    input.deadline_pressure = 0.5;
    input.action_constraints = ActionConstraints{0.5, false};

    const auto result = cycle.run(input);
    assert(result.status == CognitiveCycleStatus::completed);
    assert(result.context.observation.event.sequence != 0);
    assert(std::none_of(result.context.memories.begin(), result.context.memories.end(),
        [&](const MemoryRecord& memory) {
            return memory.event.sequence == result.context.observation.event.sequence;
        }));
    assert(result.context.reasoning.valid);
    assert(result.context.reasoning.conclusions.size() >=
           result.context.beliefs.size());
    assert(result.context.reasoning.confidence >= 0.0 &&
           result.context.reasoning.confidence <= 1.0);
    assert(!result.context.beliefs.empty());
    assert(!result.context.eligible_goals.empty());
    assert(result.context.selected_goal.id == goal.id);
    assert(!result.context.plan.steps.empty());
    assert(!result.context.decisions.empty());
    assert(result.context.decisions.front().action.name == result.context.plan.steps.front().action.name);
    assert(result.context.decision_context.goal_priority == goal.priority);
    assert(result.context.decision_context.plan_expected_value == result.context.plan.expected_value);
    assert(result.context.decision_context.resource_budget == input.resource_budget);
    assert(result.context.decision_context.deadline_pressure == input.deadline_pressure);
    assert(result.context.action_assessments.size() == result.context.decisions.size());
    assert(result.context.action_assessments.front().action.name == result.context.decisions.front().action.name);
    assert(result.context.action_assessments.front().permitted);

    CognitiveCycleInput constrained = input;
    constrained.action_constraints = ActionConstraints{0.05, false};
    const auto constrained_result = cycle.run(constrained);
    assert(constrained_result.status == CognitiveCycleStatus::completed);
    assert(!constrained_result.context.action_assessments.empty());
    for (const auto& assessment : constrained_result.context.action_assessments) {
        assert(assessment.disposition == ActionDisposition::reject);
        assert(!assessment.permitted);
    }

    const auto prediction = brain.predict("temperature_next", 43.0, 0.8);
    assert(!prediction.key.empty());
    const auto before_reflection = brain.reflect();
    const auto feedback = cycle.process_outcome(
        prediction.key,
        Scalar{45.0},
        Evidence{"sensor", "temperature", Scalar{45.0}, 0.9});
    // resolve_prediction reports prediction correctness; an incorrect prediction
    // is still resolved and its error feeds adaptation and learning.
    assert(feedback.prediction_resolved);
    assert(!feedback.prediction_correct);
    assert(feedback.learned_reliability >= 0.0 && feedback.learned_reliability <= 1.0);
    // Numeric prediction accuracy is now the complement of the bounded
    // scale-independent error: |45 - 43| / 45. This prediction is not exact,
    // but its error is small relative to the measured scale.
    const double expected_accuracy = 1.0 - (2.0 / 45.0);
    assert(std::abs(feedback.reflection.prediction_accuracy - expected_accuracy) < 1e-9);
    assert(feedback.reflection.prediction_accuracy >= before_reflection.prediction_accuracy);
    const auto metric = brain.learning_metric("temperature_next");
    assert(metric != nullptr);
    assert(metric->observations > 0);
    assert(brain.knowledge_source("sensor") != nullptr);

    const auto duplicate_feedback = cycle.process_outcome(prediction.key, Scalar{45.0});
    assert(!duplicate_feedback.prediction_resolved);

    // Attention must select salient semantic features and use them to guide
    // episodic recall rather than treating every observed field equally.
    const auto attention_journal = std::filesystem::temp_directory_path() /
                                   "jarvis_cognitive_cycle_attention.bin";
    std::filesystem::remove(attention_journal, ec);
    double reinforced_attention_priority = 0.0;
    {
        Brain attention_brain(attention_journal);
        Goal attention_goal;
        attention_goal.id = "attention-goal";
        attention_goal.description = "Respond to the current situation";
        attention_goal.priority = 0.8;
        assert(attention_brain.create_goal(attention_goal));
        assert(attention_brain.activate_goal(attention_goal.id));
        attention_brain.observe(Event{0, 1, "sensor", "observation",
            {{"temperature", 25.0}, {"humidity", 50.0}, {"urgency", false}}});
        attention_brain.observe(Event{0, 2, "sensor", "observation",
            {{"temperature", 25.0}, {"humidity", 50.0}, {"urgency", true}}});
        assert(attention_brain.record_action_outcome(
            "inspect", 1.0, Attributes{{"urgency", true}}));
        const auto pre_cycle_focus = attention_brain.attention_focus(3);
        assert(!pre_cycle_focus.empty());
        assert(pre_cycle_focus.front().key == "urgency");
        assert(attention_brain.attention().key == "urgency");

        CognitiveCycle attention_cycle(attention_brain);
        CognitiveCycleInput attention_input;
        attention_input.observation = Event{0, 3, "sensor", "observation",
            {{"temperature", 25.0}, {"humidity", 50.0}, {"urgency", true}}};
        attention_input.candidate_actions = {
            CandidateAction{"inspect", 0.6, 0.5, 0.1, 1.0, 0.5, 0.0, 0.4}
        };
        attention_input.goal_id = attention_goal.id;
        attention_input.planning_horizon = 1;
        attention_input.memory_limit = 1;
        attention_input.reasoning_steps = 4;
        attention_input.resource_budget = 2.0;
        const auto attention_result = attention_cycle.run(attention_input);
        assert(attention_result.status == CognitiveCycleStatus::completed);
        assert(!attention_result.context.attended_features.empty());
        assert(attention_result.context.attended_features.front().key == "urgency");
        assert(attention_result.context.attended_context.size() == 1);
        assert(attention_result.context.attended_context.contains("urgency"));
        assert(attention_result.context.memories.size() == 1);
        assert(attention_result.context.memories.front().event.sequence <
               attention_result.context.observation.event.sequence);
        assert(attention_result.context.action_value_evidence.size() == 1);
        assert(attention_result.context.action_value_evidence.front().estimate.value > 0.3);
        for (const auto& memory : attention_result.context.memories) {
            const auto urgency = memory.event.data.find("urgency");
            assert(urgency != memory.event.data.end());
            assert(std::get<bool>(urgency->second));
        }
        const auto focus_before_feedback = attention_brain.attention_focus(3);
        assert(attention_brain.feedback_attention(
            attention_result.context.observation.event.sequence, 0.8));
        assert(!attention_brain.feedback_attention(
            attention_result.context.observation.event.sequence, 0.8));
        const auto focus_after_feedback = attention_brain.attention_focus(3);
        assert(focus_after_feedback.front().key == "urgency");
        assert(focus_after_feedback.front().priority >= focus_before_feedback.front().priority);
        reinforced_attention_priority = focus_after_feedback.front().priority;
    }
    {
        Brain restored_attention_brain(attention_journal);
        const auto restored_focus = restored_attention_brain.attention_focus(3);
        assert(!restored_focus.empty());
        assert(restored_focus.front().key == "urgency");
        assert(restored_focus.front().priority >= reinforced_attention_priority);
    }
    std::filesystem::remove(attention_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(attention_journal.string() + ".meta"), ec);

    // Equal-salience semantic features select the same feedback target
    // regardless of unordered attribute iteration order.
    const auto tied_attention_journal = std::filesystem::temp_directory_path() /
                                        "jarvis_cognitive_cycle_tied_attention.bin";
    std::filesystem::remove(tied_attention_journal, ec);
    {
        Brain tied_attention_brain(tied_attention_journal);
        tied_attention_brain.observe(Event{0, 1, "sensor", "observation",
            {{"beta", 1.0}, {"alpha", 1.0}}});
        assert(tied_attention_brain.attention().key == "alpha");
        const auto tied_focus = tied_attention_brain.attention_focus(2);
        assert(tied_focus.size() == 2);
        assert(tied_focus[0].key == "alpha");
        assert(tied_focus[1].key == "beta");
    }
    std::filesystem::remove(tied_attention_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(tied_attention_journal.string() + ".meta"), ec);

    // A stale journaled feedback event must not reinforce an older observation
    // after a newer observation has replaced its attention target.
    const auto stale_feedback_journal = std::filesystem::temp_directory_path() /
        "jarvis_cognitive_cycle_stale_attention_feedback.bin";
    std::filesystem::remove(stale_feedback_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(stale_feedback_journal.string() + ".meta"), ec);
    {
        Memory seed_memory(256, stale_feedback_journal);
        const auto old_sequence = seed_memory.append(Event{
            0, 1, "sensor", "observation", {{"a_old", true}}});
        seed_memory.append(Event{
            0, 2, "sensor", "observation", {{"z_current", true}}});
        seed_memory.append(Event{
            0, 3, "brain", "attention_feedback",
            {{"observation_sequence", static_cast<std::int64_t>(old_sequence)},
             {"key", std::string("a_old")}, {"reward", 1.0},
             {"salience", 1.0}, {"novelty", 1.0},
             {"uncertainty", 1.0}, {"urgency", 0.0}}});
        Brain stale_feedback_brain(stale_feedback_journal);
        const auto focus = stale_feedback_brain.attention_focus(2);
        assert(!focus.empty());
        assert(focus.front().key == "z_current");
    }
    std::filesystem::remove(stale_feedback_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(stale_feedback_journal.string() + ".meta"), ec);

    // A historical belief remains in long-term memory, but it must not be
    // treated as a present observation when the current sensor omits it.
    // The reasoner should infer the missing state from the observed cause and
    // compare that inference with similar prior episodes.
    const auto episodic_journal = std::filesystem::temp_directory_path() /
                                  "jarvis_cognitive_cycle_episodic.bin";
    std::filesystem::remove(episodic_journal, ec);
    {
        Brain episodic_brain(episodic_journal);
        Goal episodic_goal;
        episodic_goal.id = "episodic-goal";
        episodic_goal.description = "Maintain the current system state";
        episodic_goal.priority = 0.8;
        assert(episodic_brain.create_goal(episodic_goal));
        assert(episodic_brain.activate_goal(episodic_goal.id));
        episodic_brain.observe(Event{0, 1, "sensor", "observation",
            {{"sensor.zone", std::string("north")}, {"switch", false},
             {"door", false}, {"battery", std::string("full")}}});
        episodic_brain.observe(Event{0, 2, "sensor", "observation",
            {{"sensor.zone", std::string("north")}, {"switch", true}, {"door", true}}});
        CognitiveCycle episodic_cycle(episodic_brain);
        CognitiveCycleInput episodic_input;
        episodic_input.observation = Event{0, 3, "sensor", "observation",
            {{"sensor.zone", std::string("north")}, {"switch", true}}};
        episodic_input.candidate_actions = {
            CandidateAction{"inspect", 0.6, 0.5, 0.1, 1.0, 0.5, 0.0, 0.4}
        };
        episodic_input.goal_id = episodic_goal.id;
        episodic_input.planning_horizon = 2;
        episodic_input.memory_limit = 8;
        episodic_input.reasoning_steps = 4;
        episodic_input.resource_budget = 2.0;
        episodic_input.working_memory_window = 1;
        const auto episodic_result = episodic_cycle.run(episodic_input);
        assert(episodic_result.status == CognitiveCycleStatus::completed);
        assert(episodic_result.context.reasoning.valid);
        const auto inferred_door = std::find_if(
            episodic_result.context.reasoning.conclusions.begin(),
            episodic_result.context.reasoning.conclusions.end(),
            [](const Belief& belief) {
                return belief.key == "door" && std::get<bool>(belief.value);
            });
        assert(inferred_door != episodic_result.context.reasoning.conclusions.end());
        assert(!episodic_result.context.reasoning.episodic_evidence.empty());
        assert(episodic_result.context.reasoning.episodic_support > 0.0);
        assert(episodic_result.context.reasoning.episodic_conflict > 0.0);
        assert(std::any_of(
            episodic_result.context.reasoning.background_beliefs.begin(),
            episodic_result.context.reasoning.background_beliefs.end(),
            [](const Belief& belief) { return belief.key == "battery"; }));
        assert(episodic_result.context.prediction_confidence >= 0.0);
        assert(episodic_result.context.prediction_confidence < 1.0);
    }
    std::filesystem::remove(episodic_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(episodic_journal.string() + ".meta"), ec);

    // Background-only beliefs may remain visible for context, but they must
    // not seed present-state prediction when the current observation omits them.
    const auto background_prediction_journal = std::filesystem::temp_directory_path() /
        "jarvis_cognitive_cycle_background_prediction.bin";
    std::filesystem::remove(background_prediction_journal, ec);
    {
        Brain background_brain(background_prediction_journal);
        background_brain.observe(Event{0, 1, "sensor", "observation",
            {{"battery", std::string("low")}, {"backup_ready", false}}});
        background_brain.observe(Event{0, 2, "sensor", "observation",
            {{"battery", std::string("full")}, {"backup_ready", true}}});
        assert(!background_brain.causal_links().empty());
        CognitiveCycle background_cycle(background_brain);
        CognitiveCycleInput background_input;
        background_input.observation = Event{0, 3, "sensor", "observation",
            {{"switch", true}}};
        background_input.planning_horizon = 2;
        background_input.working_memory_window = 1;
        background_input.memory_limit = 8;
        const auto background_result = background_cycle.run(background_input);
        assert(background_result.context.reasoning.valid);
        assert(std::any_of(background_result.context.reasoning.background_beliefs.begin(),
            background_result.context.reasoning.background_beliefs.end(),
            [](const Belief& belief) { return belief.key == "battery"; }));
        assert(std::none_of(background_result.context.reasoning.active_conclusions.begin(),
            background_result.context.reasoning.active_conclusions.end(),
            [](const Belief& belief) { return belief.key == "battery" ||
                                             belief.key == "backup_ready"; }));
        assert(background_result.context.predictions.empty());
    }
    std::filesystem::remove(background_prediction_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(background_prediction_journal.string() + ".meta"), ec);

    // Novelty must compare with the previous observation from the same
    // sensory source, not a different modality or an intervening learning event.
    const auto novelty_journal = std::filesystem::temp_directory_path() /
                                 "jarvis_cognitive_cycle_novelty.bin";
    std::filesystem::remove(novelty_journal, ec);
    double repeated_novelty = 1.0;
    {
        Brain novelty_brain(novelty_journal);
        const Event familiar{0, 1, "sensor", "observation", {{"signal", 7.0}}};
        const auto first = novelty_brain.observe(familiar);
        assert(first.novelty > 0.0);
        novelty_brain.observe(Event{0, 2, "microphone", "observation",
            {{"amplitude", 0.4}}});
        novelty_brain.learn(Evidence{"trainer", "unrelated", 1.0, 0.9});
        const auto repeated = novelty_brain.observe(familiar);
        repeated_novelty = repeated.novelty;
        assert(repeated_novelty < first.novelty);
    }
    {
        Brain restored_novelty_brain(novelty_journal);
        const Event familiar{0, 2, "sensor", "observation", {{"signal", 7.0}}};
        const auto after_restart = restored_novelty_brain.observe(familiar);
        assert(after_restart.novelty <= repeated_novelty);
    }
    std::filesystem::remove(novelty_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(novelty_journal.string() + ".meta"), ec);

    // Per-source novelty history is bounded even when source identifiers
    // are dynamic or malformed input attempts to create unbounded source keys.
    const auto source_journal = std::filesystem::temp_directory_path() /
                                "jarvis_cognitive_cycle_sources.bin";
    std::filesystem::remove(source_journal, ec);
    {
        Brain source_brain(source_journal);
        for (std::uint64_t index = 0; index < 65; ++index) {
            source_brain.observe(Event{0, index + 1,
                "source-" + std::to_string(index), "observation",
                {{"signal", static_cast<double>(index)}}});
        }
        const auto evicted_source = source_brain.observe(Event{
            0, 100, "source-0", "observation", {{"signal", 0.0}}});
        assert(evicted_source.novelty > 0.0);
    }
    std::filesystem::remove(source_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(source_journal.string() + ".meta"), ec);

    const auto learned = cycle.learn_from_outcome(Evidence{"sensor", "temperature", 43.0, 0.9});
    assert(learned >= 0.0 && learned <= 1.0);

    CognitiveCycleInput invalid_perception = input;
    PerceptualRepresentation malformed_perception;
    malformed_perception.sequence = 77;
    malformed_perception.modality = Modality::sensor;
    malformed_perception.confidence = 1.5;
    invalid_perception.perception = malformed_perception;
    const auto events_before_invalid_perception = brain.memory().size();
    const auto invalid_perception_result = cycle.run(invalid_perception);
    assert(invalid_perception_result.status == CognitiveCycleStatus::failed);
    assert(invalid_perception_result.error == "cognitive_cycle_perception_invalid");
    assert(brain.memory().size() == events_before_invalid_perception);

    CognitiveCycleInput sensory_only;
    sensory_only.observation = Event{0, 0, "sensor", "observation", {{"raw_value", 1.0}}};
    sensory_only.planning_horizon = 0;
    PerceptualRepresentation sensory_representation;
    sensory_representation.sequence = 88;
    sensory_representation.modality = Modality::sensor;
    sensory_representation.confidence = 0.8;
    SemanticNode sensory_node;
    sensory_node.id = "sensory-value";
    sensory_node.kind = RepresentationKind::attribute;
    sensory_node.label = "value";
    sensory_node.attributes.emplace("value", 1.0);
    sensory_node.confidence = 0.8;
    sensory_node.evidence.push_back(EvidenceSpan{"sensor", 88, 0.8});
    sensory_representation.nodes.push_back(std::move(sensory_node));
    sensory_only.perception = sensory_representation;
    const auto events_before_sensory_only = brain.memory().size();
    const auto sensory_only_result = cycle.run(sensory_only);
    assert(sensory_only_result.status == CognitiveCycleStatus::no_action);
    assert(brain.memory().size() == events_before_sensory_only + 1);
    assert(brain.latest_perception().has_value());
    assert(brain.latest_perception()->sequence == 88);

    CognitiveCycleInput invalid = input;
    invalid.goal_id = "missing-goal";
    const auto invalid_result = cycle.run(invalid);
    assert(invalid_result.status == CognitiveCycleStatus::invalid_goal);

    std::filesystem::remove(journal, ec);
    return 0;
}
