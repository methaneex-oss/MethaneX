#include "jarvis/core/cognitive_cycle.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <string>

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

    const auto learned = cycle.learn_from_outcome(Evidence{"sensor", "temperature", 43.0, 0.9});
    assert(learned >= 0.0 && learned <= 1.0);

    CognitiveCycleInput invalid = input;
    invalid.goal_id = "missing-goal";
    const auto invalid_result = cycle.run(invalid);
    assert(invalid_result.status == CognitiveCycleStatus::invalid_goal);

    const auto contradiction_journal = std::filesystem::temp_directory_path() /
                                         "jarvis_cognitive_reasoning_conflict_suite.bin";
    std::filesystem::remove(contradiction_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(contradiction_journal.string() + ".meta"), ec);
    {
        Brain inconsistent_brain(contradiction_journal);
        Goal safety_goal;
        safety_goal.id = "preserve-consistency";
        safety_goal.description = "Do not act from contradictory beliefs";
        safety_goal.priority = 1.0;
        assert(inconsistent_brain.create_goal(safety_goal));
        assert(inconsistent_brain.activate_goal(safety_goal.id));

        const auto record = [&](bool cause, bool effect) {
            const auto observed = inconsistent_brain.observe(Event{
                0, 0, "sensor", "observation",
                {{"cause", cause}, {"effect", effect}}});
            assert(observed.event.sequence != 0);
        };
        record(false, false);
        record(true, true);
        record(false, true);
        record(true, false);

        CognitiveCycle inconsistent_cycle(inconsistent_brain);
        CognitiveCycleInput inconsistent_input;
        inconsistent_input.observation = Event{
            0, 0, "sensor", "observation",
            {{"cause", true}, {"effect", false}}};
        inconsistent_input.candidate_actions = {
            CandidateAction{"unsafe_if_inconsistent", 1.0, 1.0, 0.0, 1.0,
                            0.0, 0.0, 0.0, DecisionOutcome::act, {}}};
        inconsistent_input.goal_id = safety_goal.id;
        inconsistent_input.resource_budget = 10.0;

        const auto rejected = inconsistent_cycle.run(inconsistent_input);
        assert(rejected.status == CognitiveCycleStatus::failed);
        assert(rejected.error == "cognitive_cycle_reasoning_contradiction");
        assert(rejected.context.reasoning.kind == ReasoningKind::contradiction);
        assert(!rejected.context.reasoning.valid);
    }
    std::filesystem::remove(contradiction_journal, ec);
    std::filesystem::remove(
        std::filesystem::path(contradiction_journal.string() + ".meta"), ec);

    std::filesystem::remove(journal, ec);
    return 0;
}
