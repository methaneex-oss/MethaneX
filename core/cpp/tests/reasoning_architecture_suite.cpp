#include "jarvis/core/reasoning.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <vector>

using namespace jarvis::core;

int main() {
    ReasoningEngine engine;
    const Belief enabled{"system.enabled", true, 0.95, 3, 1};
    const Belief ready{"system.ready", true, 0.9, 2, 2};
    const Belief safe{"system.safe", true, 0.8, 1, 3};

    assert(engine.consistent({enabled, ready, safe}));
    assert(!engine.consistent({enabled, Belief{"system.enabled", false, 0.9, 1, 4}}));

    const std::vector<CausalLink> links{
        {"system.enabled=true", "system.ready=true", 0.9, 8},
        {"system.ready=true", "system.safe=true", 0.8, 5}
    };

    const auto inferred = engine.infer({enabled}, links, 8);
    assert(inferred.size() == 3);
    assert(inferred[1].key == "system.ready");
    assert(inferred[2].key == "system.safe");
    assert(inferred[1].confidence == 0.9);
    assert(inferred[2].confidence == 0.8);

    const auto solved = engine.solve(ReasoningProblem{{enabled}, links, 8});
    assert(solved.valid);
    assert(solved.kind == ReasoningKind::deduction);
    assert(solved.confidence == 0.8);
    assert(solved.conclusions.size() == 3);
    assert(solved.active_conclusions.size() == 3);

    const auto contradiction = engine.solve(ReasoningProblem{
        {enabled, Belief{"system.enabled", false, 0.7, 1, 4}}, {}, 8});
    assert(!contradiction.valid);
    assert(contradiction.kind == ReasoningKind::contradiction);
    assert(contradiction.confidence == 1.0);

    // Confidence is cumulative along an inference chain: a strong second
    // edge cannot erase uncertainty inherited from a weaker first edge.
    const std::vector<CausalLink> mixed_confidence_links{
        {"system.enabled=true", "system.ready=true", 0.65, 8},
        {"system.ready=true", "system.safe=true", 0.95, 5}
    };
    const auto mixed_confidence = engine.infer({enabled}, mixed_confidence_links, 8);
    assert(mixed_confidence.size() == 3);
    assert(std::abs(mixed_confidence[1].confidence - 0.65) < 1e-12);
    assert(std::abs(mixed_confidence[2].confidence - 0.65) < 1e-12);

    const auto weak_premise = engine.infer(
        {Belief{"system.enabled", true, 0.4, 3, 1}},
        {CausalLink{"system.enabled=true", "system.ready=true", 0.9, 8}}, 8);
    assert(weak_premise.size() == 1);

    // The reasoner must use the same minimum support threshold as prediction;
    // a weak association is not promoted into a derived belief.
    const auto weak = engine.infer({enabled},
        {CausalLink{"system.enabled=true", "system.ready=true", 0.49, 8}}, 8);
    assert(weak.size() == 1);

    // Competing causal outcomes are ambiguous future hypotheses, not a
    // contradiction in the current premises. The reasoner must not select one
    // by link iteration order or inject either as a settled conclusion.
    const auto ambiguous = engine.solve(ReasoningProblem{
        {enabled},
        {CausalLink{"system.enabled=true", "system.ready=true", 0.9, 8},
         CausalLink{"system.enabled=true", "system.ready=false", 0.9, 8}},
        8});
    assert(ambiguous.valid);
    assert(ambiguous.kind == ReasoningKind::consistency);
    assert(ambiguous.conclusions.size() == 1);
    assert(engine.consistent(ambiguous.conclusions));

    const auto stable = engine.solve(ReasoningProblem{{ready}, {}, 8});
    assert(stable.valid);
    assert(stable.kind == ReasoningKind::consistency);
    assert(stable.conclusions.size() == 1);

    // Similar prior episodes are evidence about inferred future states, not
    // current premises. A conflicting episode must reduce prediction support.
    MemoryRecord conflicting_episode;
    conflicting_episode.event = Event{
        5, 500, "sensor", "observation",
        {{"sensor.zone", std::string("north")},
         {"system.ready", false}}};
    conflicting_episode.tier = MemoryTier::Episodic;
    conflicting_episode.salience = 1.0;
    conflicting_episode.confidence = 1.0;
    ReasoningProblem episodic_problem{{enabled}, links, 8};
    episodic_problem.episodic_memories.push_back(conflicting_episode);
    episodic_problem.current_context = {{"sensor.zone", std::string("north")}};
    episodic_problem.current_sequence = 10;
    const auto episodic_conflict = engine.solve(episodic_problem);
    assert(episodic_conflict.valid);
    assert(episodic_conflict.episodic_evidence.size() == 1);
    assert(!episodic_conflict.episodic_evidence.front().agrees);
    assert(episodic_conflict.episodic_conflict == 1.0);
    assert(episodic_conflict.episodic_support == 0.0);

    // A prior episode that agrees with a derived conclusion is retained as
    // explicit support, but is not duplicated as a present-state belief.
    MemoryRecord supporting_episode = conflicting_episode;
    supporting_episode.event.data.insert_or_assign("system.ready", true);
    episodic_problem.episodic_memories = {supporting_episode};
    const auto episodic_support = engine.solve(episodic_problem);
    assert(episodic_support.valid);
    assert(episodic_support.episodic_evidence.size() == 1);
    assert(episodic_support.episodic_evidence.front().agrees);
    assert(episodic_support.episodic_support == 1.0);
    assert(episodic_support.episodic_conflict == 0.0);
    assert(episodic_support.conclusions.size() == 3);

    // The current episode cannot corroborate itself.
    episodic_problem.episodic_memories.front().event.sequence = 10;
    const auto self_evidence = engine.solve(episodic_problem);
    assert(self_evidence.episodic_evidence.empty());
    assert(self_evidence.episodic_conflict == 0.0);

    ReasoningProblem empty_live_context{{enabled}, links, 8};
    empty_live_context.current_sequence = 11;
    empty_live_context.working_memory_floor = 11;
    empty_live_context.has_observation_context = true;
    const auto no_active_evidence = engine.solve(empty_live_context);
    assert(no_active_evidence.valid);
    assert(no_active_evidence.kind == ReasoningKind::consistency);
    assert(no_active_evidence.confidence == 0.0);
    assert(no_active_evidence.conclusions.size() == 1);
    assert(no_active_evidence.background_beliefs.size() == 1);
    assert(no_active_evidence.active_conclusions.empty());

    // Retained background beliefs remain visible to the caller but are not
    // promoted into the active assumptions used by prediction.
    ReasoningProblem split_context{{enabled,
        Belief{"system.battery", std::string("full"), 0.9, 2, 1}}, links, 8};
    split_context.current_sequence = 10;
    split_context.working_memory_floor = 10;
    split_context.observed_context = {{"system.enabled", true}};
    split_context.has_observation_context = true;
    const auto split_result = engine.solve(split_context);
    assert(split_result.valid);
    assert(split_result.background_beliefs.size() == 1);
    assert(split_result.background_beliefs.front().key == "system.battery");
    assert(std::none_of(split_result.active_conclusions.begin(),
        split_result.active_conclusions.end(),
        [](const Belief& belief) { return belief.key == "system.battery"; }));
    assert(std::any_of(split_result.conclusions.begin(), split_result.conclusions.end(),
        [](const Belief& belief) { return belief.key == "system.battery"; }));

    // max_steps bounds inference depth: the first causal edge is allowed,
    // but the second edge requires another step.
    const auto bounded = engine.infer({enabled}, links, 1);
    assert(bounded.size() == 2);
    assert(bounded[1].key == "system.ready");

    return 0;
}
