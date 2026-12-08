#include "jarvis/core/association_model.hpp"
#include "jarvis/core/brain.hpp"
#include "jarvis/core/causal_model.hpp"
#include "jarvis/core/reasoning.hpp"

#include <cassert>
#include <algorithm>
#include <cmath>
#include <filesystem>

using namespace jarvis::core;

int main() {
    AssociationModel associations;
    const std::vector<Belief> before{
        {"temperature", 20.0, 0.9, 1, 1},
        {"fan", false, 0.9, 1, 1},
    };
    const std::vector<Belief> after{
        {"temperature", 30.0, 0.95, 2, 2},
        {"fan", true, 0.9, 2, 2},
    };
    associations.observe(before, after, 2);
    const auto related = associations.related("temperature", 0.5);
    assert(!related.empty());
    assert(related.front().observations == 1);
    assert(related.front().strength >= 0.5);

    CausalModel causal;
    causal.observe_transition(before, after);
    const auto one_step = causal.simulate({Belief{"temperature", 20.0, 0.9, 1, 1}}, 1);
    assert(one_step.depth == 1);
    assert(!one_step.predictions.empty());
    assert(one_step.confidence >= 0.5);

    // Partial observations must not turn stale retained beliefs into current
    // outcomes or let older-than-previous-cycle features act as fresh causes.
    CausalModel partial_observations;
    const std::vector<Belief> partial_before{
        {"temperature", 20.0, 0.9, 1, 1},
        {"humidity", 40.0, 0.9, 1, 2},
        {"fan", false, 0.9, 1, 2}};
    const std::vector<Belief> partial_after{
        {"temperature", 30.0, 0.9, 2, 3},
        {"humidity", 40.0, 0.9, 1, 2},
        {"fan", false, 0.9, 1, 2}};
    partial_observations.observe_transition(partial_before, partial_after);
    const auto partial_links = partial_observations.links();
    assert(std::any_of(partial_links.begin(), partial_links.end(),
        [](const CausalLink& link) {
            return link.cause == "humidity=d:40" &&
                   link.effect == "temperature=d:30";
        }));
    assert(std::none_of(partial_links.begin(), partial_links.end(),
        [](const CausalLink& link) {
            return link.effect == "fan=b:false";
        }));

    const auto bounded = causal.simulate({Belief{"temperature", 20.0, 0.9, 1, 1}}, 100);
    assert(bounded.depth == 8);

    // Repeated counterevidence for the same cause/effect key must reduce
    // confidence in the old outcome and allow the alternative to dominate.
    const std::vector<Belief> contradictory_before{
        {"temperature", 20.0, 0.9, 2, 3},
        {"fan", true, 0.9, 2, 3},
    };
    const std::vector<Belief> contradictory_after{
        {"temperature", 30.0, 0.95, 3, 4},
        {"fan", false, 0.9, 3, 4},
    };
    causal.observe_transition(contradictory_before, contradictory_after);
    causal.observe_transition(contradictory_before, contradictory_after);
    const auto revised = causal.simulate({Belief{"temperature", 20.0, 0.9, 2, 3}}, 1);
    assert(!revised.predictions.empty());
    assert(revised.predictions.front().key == "fan");
    assert(std::get<bool>(revised.predictions.front().value) == false);
    const auto revised_links = causal.links();
    const auto old_link = std::find_if(revised_links.begin(), revised_links.end(),
        [](const CausalLink& link) {
            return link.cause == "temperature=d:20" &&
                   link.effect == "fan=b:true";
        });
    assert(old_link != revised_links.end());
    assert(old_link->contradictions == 2);
    assert(old_link->strength < 0.5);

    // Balanced evidence for two outcomes must not produce an arbitrary
    // prediction based on link insertion or unordered-container iteration.
    CausalModel ambiguous;
    const std::vector<Belief> cause_true{
        {"temperature", 30.0, 0.9, 2, 2}, {"fan", true, 0.9, 2, 2},
        {"humidity", true, 0.9, 2, 2}};
    const std::vector<Belief> cause_false{
        {"temperature", 30.0, 0.9, 2, 2}, {"fan", false, 0.9, 2, 2},
        {"humidity", true, 0.9, 2, 2}};
    const std::vector<Belief> prior_true{
        {"temperature", 20.0, 0.9, 1, 1}, {"fan", false, 0.9, 1, 1},
        {"humidity", true, 0.9, 1, 1}};
    const std::vector<Belief> prior_false{
        {"temperature", 20.0, 0.9, 1, 1}, {"fan", true, 0.9, 1, 1},
        {"humidity", true, 0.9, 1, 1}};
    ambiguous.observe_transition(prior_true, cause_true);
    ambiguous.observe_transition(prior_false, cause_false);
    ambiguous.observe_transition(prior_true, cause_true);
    ambiguous.observe_transition(prior_false, cause_false);
    const auto unresolved = ambiguous.simulate(
        {Belief{"temperature", 20.0, 0.9, 1, 1}}, 1);
    assert(!unresolved.predictions.empty());
    assert(std::none_of(unresolved.predictions.begin(), unresolved.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));
    assert(std::any_of(unresolved.predictions.begin(), unresolved.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "humidity"; }));
    assert(unresolved.confidence < 0.5);
    CausalModel reversed_order;
    reversed_order.observe_transition(prior_false, cause_false);
    reversed_order.observe_transition(prior_true, cause_true);
    reversed_order.observe_transition(prior_false, cause_false);
    reversed_order.observe_transition(prior_true, cause_true);
    const auto reversed_unresolved = reversed_order.simulate(
        {Belief{"temperature", 20.0, 0.9, 1, 1}}, 1);
    assert(std::none_of(reversed_unresolved.predictions.begin(),
        reversed_unresolved.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));
    assert(std::abs(reversed_unresolved.confidence - unresolved.confidence) < 1e-9);

    // An ambiguous first-step result must not be used as a premise for a
    // seemingly certain second-step conclusion.
    CausalModel no_ambiguous_propagation;
    const std::vector<Belief> no_status_true{
        {"temperature", 30.0, 0.9, 2, 2}, {"fan", true, 0.9, 2, 2}};
    const std::vector<Belief> no_status_false{
        {"temperature", 30.0, 0.9, 2, 2}, {"fan", false, 0.9, 2, 2}};
    const std::vector<Belief> no_status_prior_true{
        {"temperature", 20.0, 0.9, 1, 1}, {"fan", false, 0.9, 1, 1}};
    const std::vector<Belief> no_status_prior_false{
        {"temperature", 20.0, 0.9, 1, 1}, {"fan", true, 0.9, 1, 1}};
    no_ambiguous_propagation.observe_transition(no_status_prior_true, no_status_true);
    no_ambiguous_propagation.observe_transition(no_status_prior_false, no_status_false);
    no_ambiguous_propagation.observe_transition(no_status_prior_true, no_status_true);
    no_ambiguous_propagation.observe_transition(no_status_prior_false, no_status_false);
    const std::vector<Belief> fan_before{
        {"fan", false, 0.9, 4, 4}};
    const std::vector<Belief> fan_after{
        {"fan", true, 0.9, 5, 5},
        {"status", std::string{"ready"}, 0.9, 1, 5}};
    no_ambiguous_propagation.observe_transition(fan_before, fan_after);
    const auto no_cascade = no_ambiguous_propagation.simulate(
        {Belief{"temperature", 20.0, 0.9, 1, 1}}, 2);
    assert(std::none_of(no_cascade.predictions.begin(), no_cascade.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "status"; }));

    // Distinct doubles that share six decimal places must remain distinct
    // cause values; lossy decimal formatting would merge these links.
    CausalModel precise_values;
    const std::vector<Belief> numeric_before_true{
        {"temperature", 0.2, 0.9, 1, 1}, {"fan", false, 0.9, 1, 1}};
    const std::vector<Belief> numeric_true{
        {"temperature", 0.3000001, 0.9, 2, 2}, {"fan", true, 0.9, 2, 2}};
    const std::vector<Belief> numeric_before_false{
        {"temperature", 0.2000004, 0.9, 1, 3}, {"fan", false, 0.9, 1, 3}};
    const std::vector<Belief> numeric_false{
        {"temperature", 0.3000004, 0.9, 2, 4}, {"fan", false, 0.9, 2, 4}};
    precise_values.observe_transition(numeric_before_true, numeric_true);
    precise_values.observe_transition(numeric_before_false, numeric_false);
    const auto precise_prediction = precise_values.simulate(
        {Belief{"temperature", 0.2000004, 0.9, 1, 3}}, 1);
    const auto precise_fan = std::find_if(
        precise_prediction.predictions.begin(), precise_prediction.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; });
    assert(precise_fan != precise_prediction.predictions.end());
    assert(!std::get<bool>(precise_fan->value));

    // Scalar type tags prevent categorical strings such as "true" from
    // colliding with boolean values in the causal representation.
    CausalModel typed_values;
    const std::vector<Belief> typed_string_before{
        {"mode", std::string{"true"}, 0.9, 1, 1}, {"signal", false, 0.9, 1, 1}};
    const std::vector<Belief> typed_string_after{
        {"mode", std::string{"true"}, 0.9, 2, 2}, {"signal", true, 0.9, 2, 2}};
    const std::vector<Belief> typed_bool_before{
        {"mode", true, 0.9, 1, 3}, {"signal", false, 0.9, 1, 3}};
    const std::vector<Belief> typed_bool_after{
        {"mode", true, 0.9, 2, 4}, {"signal", false, 0.9, 2, 4}};
    typed_values.observe_transition(typed_string_before, typed_string_after);
    typed_values.observe_transition(typed_bool_before, typed_bool_after);
    const auto string_prediction = typed_values.simulate(
        {Belief{"mode", std::string{"true"}, 0.9, 1, 1}}, 1);
    const auto bool_prediction = typed_values.simulate(
        {Belief{"mode", true, 0.9, 1, 3}}, 1);
    assert(!string_prediction.predictions.empty());
    assert(!bool_prediction.predictions.empty());
    const auto string_signal = std::find_if(
        string_prediction.predictions.begin(), string_prediction.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "signal"; });
    const auto bool_signal = std::find_if(
        bool_prediction.predictions.begin(), bool_prediction.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "signal"; });
    assert(string_signal != string_prediction.predictions.end());
    assert(bool_signal != bool_prediction.predictions.end());
    assert(std::get<bool>(string_signal->value));
    assert(!std::get<bool>(bool_signal->value));

    // Numeric contexts generalize through a bandwidth learned from observed
    // prior-state variation. The held-out value 21 is near 20 and 22, while a
    // distant value remains outside the learned support.
    CausalModel numeric_generalization;
    const std::vector<Belief> numeric_20_before{
        {"temperature", 20.0, 0.9, 1, 1}, {"fan", false, 0.9, 1, 1}};
    const std::vector<Belief> numeric_20_after{
        {"temperature", 20.0, 0.9, 2, 2}, {"fan", true, 0.9, 2, 2}};
    const std::vector<Belief> numeric_22_before{
        {"temperature", 22.0, 0.9, 1, 3}, {"fan", false, 0.9, 1, 3}};
    const std::vector<Belief> numeric_22_after{
        {"temperature", 22.0, 0.9, 2, 4}, {"fan", true, 0.9, 2, 4}};
    const std::vector<Belief> numeric_24_before{
        {"temperature", 24.0, 0.9, 1, 5}, {"fan", false, 0.9, 1, 5}};
    const std::vector<Belief> numeric_24_after{
        {"temperature", 24.0, 0.9, 2, 6}, {"fan", true, 0.9, 2, 6}};
    numeric_generalization.observe_transition(numeric_20_before, numeric_20_after);
    numeric_generalization.observe_transition(numeric_22_before, numeric_22_after);
    numeric_generalization.observe_transition(numeric_24_before, numeric_24_after);
    const auto held_out = numeric_generalization.simulate(
        {Belief{"temperature", 21.0, 0.9, 1, 7}}, 1);
    const auto held_out_fan = std::find_if(
        held_out.predictions.begin(), held_out.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; });
    assert(held_out_fan != held_out.predictions.end());
    assert(std::get<bool>(held_out_fan->value));
    assert(held_out_fan->confidence >= 0.5);

    const auto distant = numeric_generalization.simulate(
        {Belief{"temperature", 40.0, 0.9, 1, 8}}, 1);
    assert(std::none_of(distant.predictions.begin(), distant.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));

    CausalModel constant_scale;
    constant_scale.observe_transition(numeric_20_before, numeric_20_after);
    constant_scale.observe_transition(numeric_20_before, numeric_20_after);
    const auto unsupported_neighbour = constant_scale.simulate(
        {Belief{"temperature", 21.0, 0.9, 1, 8}}, 1);
    assert(std::none_of(unsupported_neighbour.predictions.begin(),
                        unsupported_neighbour.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));

    // Numeric storage types remain distinct; an integer scale must not be used
    // to generalize a floating-point observation.
    // One extreme numeric observation must not inflate a Gaussian bandwidth
    // enough to make unrelated held-out contexts look familiar.
    CausalModel outlier_resistant;
    const auto add_numeric_transition = [&](double temperature, std::uint64_t sequence) {
        outlier_resistant.observe_transition(
            {Belief{"temperature", temperature, 0.9, 1, sequence},
             Belief{"fan", false, 0.9, 1, sequence}},
            {Belief{"temperature", temperature, 0.9, 2, sequence + 1},
             Belief{"fan", true, 0.9, 2, sequence + 1}});
    };
    add_numeric_transition(20.0, 1);
    add_numeric_transition(22.0, 3);
    add_numeric_transition(24.0, 5);
    add_numeric_transition(1000.0, 7);
    const auto nearby_after_outlier = outlier_resistant.simulate(
        {Belief{"temperature", 21.0, 0.9, 1, 9}}, 1);
    assert(std::any_of(nearby_after_outlier.predictions.begin(),
                       nearby_after_outlier.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));
    const auto distant_after_outlier = outlier_resistant.simulate(
        {Belief{"temperature", 200.0, 0.9, 1, 10}}, 1);
    assert(std::none_of(distant_after_outlier.predictions.begin(),
                        distant_after_outlier.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));

    CausalModel integer_scale;
    const std::vector<Belief> integer_before{
        {"temperature", std::int64_t{20}, 0.9, 1, 1}, {"fan", false, 0.9, 1, 1}};
    const std::vector<Belief> integer_after{
        {"temperature", std::int64_t{20}, 0.9, 2, 2}, {"fan", true, 0.9, 2, 2}};
    const std::vector<Belief> integer_before_2{
        {"temperature", std::int64_t{22}, 0.9, 1, 3}, {"fan", false, 0.9, 1, 3}};
    const std::vector<Belief> integer_after_2{
        {"temperature", std::int64_t{22}, 0.9, 2, 4}, {"fan", true, 0.9, 2, 4}};
    integer_scale.observe_transition(integer_before, integer_after);
    integer_scale.observe_transition(integer_before_2, integer_after_2);
    const auto mismatched_numeric_type = integer_scale.simulate(
        {Belief{"temperature", 21.0, 0.9, 1, 5}}, 1);
    assert(std::none_of(mismatched_numeric_type.predictions.begin(),
                        mismatched_numeric_type.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));

    CausalModel large_integer_scale;
    const auto beyond_exact = std::int64_t{9007199254740992LL};
    const std::vector<Belief> large_integer_before{
        {"counter", beyond_exact, 0.9, 1, 1}, {"signal", false, 0.9, 1, 1}};
    const std::vector<Belief> large_integer_after{
        {"counter", beyond_exact, 0.9, 2, 2}, {"signal", true, 0.9, 2, 2}};
    const std::vector<Belief> large_integer_before_2{
        {"counter", beyond_exact + 2, 0.9, 1, 3}, {"signal", false, 0.9, 1, 3}};
    const std::vector<Belief> large_integer_after_2{
        {"counter", beyond_exact + 2, 0.9, 2, 4}, {"signal", true, 0.9, 2, 4}};
    large_integer_scale.observe_transition(large_integer_before, large_integer_after);
    large_integer_scale.observe_transition(large_integer_before_2, large_integer_after_2);
    const auto unsafe_integer_neighbour = large_integer_scale.simulate(
        {Belief{"counter", beyond_exact + 1, 0.9, 1, 5}}, 1);
    assert(std::none_of(unsafe_integer_neighbour.predictions.begin(),
                        unsafe_integer_neighbour.predictions.end(),
        [](const CausalPrediction& prediction) { return prediction.key == "signal"; }));

    const auto typed_inference = ReasoningEngine{}.infer(
        {Belief{"mode", std::string{"true"}, 0.9, 2, 2}}, typed_values.links(), 1);
    const auto inferred_signal = std::find_if(typed_inference.begin(), typed_inference.end(),
        [](const Belief& belief) { return belief.key == "signal"; });
    assert(inferred_signal != typed_inference.end());
    assert(std::get<bool>(inferred_signal->value));

    const auto path = std::filesystem::temp_directory_path() / "jarvis_phase5_association.bin";
    std::error_code ec;
    std::filesystem::remove(path, ec);
    std::filesystem::remove(std::filesystem::path(path.string() + ".meta"), ec);

    Brain brain(path);
    brain.observe(Event{0, 1, "sensor", "observation", {{"temperature", 20.0}, {"fan", false}}});
    brain.observe(Event{0, 2, "sensor", "observation", {{"temperature", 30.0}, {"fan", true}}});
    assert(!brain.associations().empty());
    assert(!brain.associated_with("temperature").empty());
    assert(!brain.causal_links().empty());

    // Internal learning feedback is not a new environmental transition and
    // must not contaminate the temporal world model with synthetic state.
    const auto causal_links_before_learning = brain.causal_links().size();
    assert(brain.learn(Evidence{"trusted", "temperature", Scalar{25.0}, 0.9}) >= 0.0);
    assert(brain.causal_links().size() == causal_links_before_learning);

    const auto simulated = brain.simulate({Belief{"temperature", 20.0, 0.9, 1, 1}}, 2);
    assert(simulated.depth == 2);
    assert(!simulated.predictions.empty());

    std::filesystem::remove(path, ec);
    std::filesystem::remove(std::filesystem::path(path.string() + ".meta"), ec);

    const auto partial_path = std::filesystem::temp_directory_path() /
                              "jarvis_phase5_partial_observation.bin";
    std::filesystem::remove(partial_path, ec);
    std::filesystem::remove(std::filesystem::path(partial_path.string() + ".meta"), ec);
    {
        Brain partial(partial_path);
        partial.observe(Event{0, 1, "sensor", "observation",
                              {{"temperature", 20.0}, {"fan", false}, {"humidity", 40.0}}});
        partial.observe(Event{0, 2, "sensor", "observation",
                              {{"temperature", 30.0}}});
        const auto links = partial.causal_links();
        assert(std::none_of(links.begin(), links.end(), [](const CausalLink& link) {
            return link.effect == "fan=b:false";
        }));
    }
    {
        Brain restored_partial(partial_path);
        const auto links = restored_partial.causal_links();
        assert(std::none_of(links.begin(), links.end(), [](const CausalLink& link) {
            return link.effect == "fan=b:false";
        }));
    }
    std::filesystem::remove(partial_path, ec);
    std::filesystem::remove(std::filesystem::path(partial_path.string() + ".meta"), ec);

    const auto numeric_path = std::filesystem::temp_directory_path() /
                              "jarvis_phase5_numeric_generalization.bin";
    std::filesystem::remove(numeric_path, ec);
    std::filesystem::remove(std::filesystem::path(numeric_path.string() + ".meta"), ec);
    {
        Brain numeric_brain(numeric_path);
        numeric_brain.observe(Event{0, 1, "sensor", "observation",
                                    {{"temperature", 20.0}, {"fan", false}}});
        numeric_brain.observe(Event{0, 2, "sensor", "observation",
                                    {{"temperature", 20.0}, {"fan", true}}});
        numeric_brain.observe(Event{0, 3, "sensor", "observation",
                                    {{"temperature", 20.0}, {"fan", true}}});
        numeric_brain.observe(Event{0, 4, "sensor", "observation",
                                    {{"temperature", 22.0}, {"fan", true}}});
        numeric_brain.observe(Event{0, 5, "sensor", "observation",
                                    {{"temperature", 22.0}, {"fan", true}}});
        numeric_brain.observe(Event{0, 6, "sensor", "observation",
                                    {{"temperature", 24.0}, {"fan", true}}});
        numeric_brain.observe(Event{0, 7, "sensor", "observation",
                                    {{"temperature", 24.0}, {"fan", true}}});
        const auto held_out = numeric_brain.simulate(
            {Belief{"temperature", 21.0, 0.9, 1, 8}}, 1);
        const auto fan = std::find_if(held_out.predictions.begin(), held_out.predictions.end(),
            [](const CausalPrediction& prediction) { return prediction.key == "fan"; });
        assert(fan != held_out.predictions.end());
        assert(std::get<bool>(fan->value));
    }
    {
        Brain restored_numeric(numeric_path);
        const auto held_out = restored_numeric.simulate(
            {Belief{"temperature", 21.0, 0.9, 1, 8}}, 1);
        const auto fan = std::find_if(held_out.predictions.begin(), held_out.predictions.end(),
            [](const CausalPrediction& prediction) { return prediction.key == "fan"; });
        assert(fan != held_out.predictions.end());
        assert(std::get<bool>(fan->value));
        const auto distant = restored_numeric.simulate(
            {Belief{"temperature", 40.0, 0.9, 1, 9}}, 1);
        assert(std::none_of(distant.predictions.begin(), distant.predictions.end(),
            [](const CausalPrediction& prediction) { return prediction.key == "fan"; }));
    }
    std::filesystem::remove(numeric_path, ec);
    std::filesystem::remove(std::filesystem::path(numeric_path.string() + ".meta"), ec);

    const auto replay_path = std::filesystem::temp_directory_path() /
                             "jarvis_phase5_causal_replay.bin";
    std::filesystem::remove(replay_path, ec);
    std::filesystem::remove(std::filesystem::path(replay_path.string() + ".meta"), ec);
    {
        Brain observed(replay_path);
        observed.observe(Event{0, 1, "sensor", "observation",
                               {{"temperature", 20.0}, {"fan", false}}});
        observed.observe(Event{0, 2, "sensor", "observation",
                               {{"temperature", 30.0}, {"fan", true}}});
        observed.observe(Event{0, 3, "sensor", "observation",
                               {{"temperature", 20.0}, {"fan", true}}});
        observed.observe(Event{0, 4, "sensor", "observation",
                               {{"temperature", 30.0}, {"fan", false}}});
        observed.observe(Event{0, 5, "sensor", "observation",
                               {{"temperature", 20.0}, {"fan", false}}});
        observed.observe(Event{0, 6, "sensor", "observation",
                               {{"temperature", 30.0}, {"fan", false}}});
        const auto links = observed.causal_links();
        const auto contradicted = std::find_if(links.begin(), links.end(),
            [](const CausalLink& link) {
                return link.cause == "temperature=d:20" &&
                       link.effect == "fan=b:true";
            });
        assert(contradicted != links.end());
        assert(contradicted->contradictions == 2);
    }
    {
        Brain restored(replay_path);
        const auto links = restored.causal_links();
        const auto contradicted = std::find_if(links.begin(), links.end(),
            [](const CausalLink& link) {
                return link.cause == "temperature=d:20" &&
                       link.effect == "fan=b:true";
            });
        assert(contradicted != links.end());
        assert(contradicted->contradictions == 2);
        assert(contradicted->strength < 0.5);
        const auto prediction = restored.simulate(
            {Belief{"temperature", 20.0, 0.9, 1, 1}}, 1);
        assert(!prediction.predictions.empty());
        assert(prediction.predictions.front().key == "fan");
        assert(std::get<bool>(prediction.predictions.front().value) == false);
    }
    std::filesystem::remove(replay_path, ec);
    std::filesystem::remove(std::filesystem::path(replay_path.string() + ".meta"), ec);
    return 0;
}
