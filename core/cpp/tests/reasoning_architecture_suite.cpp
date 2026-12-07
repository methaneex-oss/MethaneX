#include "jarvis/core/reasoning.hpp"

#include <cassert>
#include <cstdint>
#include <limits>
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

    const auto contradiction = engine.solve(ReasoningProblem{
        {enabled, Belief{"system.enabled", false, 0.7, 1, 4}}, {}, 8});
    assert(!contradiction.valid);
    assert(contradiction.kind == ReasoningKind::contradiction);
    assert(contradiction.confidence == 1.0);

    const auto stable = engine.solve(ReasoningProblem{{ready}, {}, 8});
    assert(stable.valid);
    assert(stable.kind == ReasoningKind::consistency);
    assert(stable.conclusions.size() == 1);

    // max_steps bounds inference depth: the first causal edge is allowed,
    // but the second edge requires another step.
    const auto bounded = engine.infer({enabled}, links, 1);
    assert(bounded.size() == 2);
    assert(bounded[1].key == "system.ready");


    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    const auto invalid_strength = engine.infer(
        {enabled}, {{"system.enabled=true", "system.poisoned=true", nan, 1}}, 8);
    assert(invalid_strength.size() == 1);
    const auto infinite_strength = engine.infer(
        {enabled}, {{"system.enabled=true", "system.poisoned=true", infinity, 1}}, 8);
    assert(infinite_strength.size() == 1);
    const auto non_finite_effect = engine.infer(
        {enabled}, {{"system.enabled=true", "system.poisoned=nan", 0.9, 1}}, 8);
    assert(non_finite_effect.size() == 1);
    const auto infinite_effect = engine.infer(
        {enabled}, {{"system.enabled=true", "system.poisoned=inf", 0.9, 1}}, 8);
    assert(infinite_effect.size() == 1);
    const auto overflow_effect = engine.infer(
        {enabled}, {{"system.enabled=true", "system.poisoned=1e9999", 0.9, 1}}, 8);
    assert(overflow_effect.size() == 1);

    const Belief cause_left{"cause.left", true, 0.9, 1, 5};
    const Belief cause_right{"cause.right", true, 0.9, 1, 6};
    const std::vector<CausalLink> conflicting_effects{
        {"cause.left=true", "system.mode=ready", 0.9, 2},
        {"cause.right=true", "system.mode=blocked", 0.8, 2}
    };
    const auto ambiguous = engine.infer({cause_left, cause_right}, conflicting_effects, 1);
    assert(ambiguous.size() == 2);
    const auto reversed_ambiguous = engine.infer(
        {cause_left, cause_right},
        {conflicting_effects[1], conflicting_effects[0]}, 1);
    assert(reversed_ambiguous.size() == 2);
    const auto agreeing_effects = engine.infer(
        {cause_left, cause_right},
        {{"cause.left=true", "system.mode=ready", 0.9, 2},
         {"cause.right=true", "system.mode=ready", 0.8, 2}}, 1);
    assert(agreeing_effects.size() == 3);
    assert(agreeing_effects.back().key == "system.mode");
    assert(agreeing_effects.back().confidence == 0.9);
    const auto reversed_agreeing_effects = engine.infer(
        {cause_left, cause_right},
        {{"cause.right=true", "system.mode=ready", 0.8, 2},
         {"cause.left=true", "system.mode=ready", 0.9, 2}}, 1);
    assert(reversed_agreeing_effects.size() == 3);
    assert(reversed_agreeing_effects.back().confidence == agreeing_effects.back().confidence);


    return 0;
}
