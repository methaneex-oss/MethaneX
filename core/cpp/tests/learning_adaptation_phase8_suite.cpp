#include "jarvis/core/brain.hpp"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <filesystem>

using namespace jarvis::core;

int main() {
    const auto path = std::filesystem::temp_directory_path() / "jarvis_phase8_learning.bin";
    std::error_code ec;
    std::filesystem::remove(path, ec);
    std::filesystem::remove(path.string() + ".meta", ec);

    Brain brain(path);
    brain.register_evolution_parameter("forecast", 0.5);

    const auto first = brain.predict("forecast", Scalar{0.5}, 0.9);
    assert(first.created_sequence != 0);
    const auto cycle = brain.learn_from_prediction("forecast", Scalar{0.9}, 0.8);
    const auto outcomes = brain.memory().by_kind("prediction_outcome");
    assert(!outcomes.empty());
    assert(std::get<double>(outcomes.back().data.at("error")) == 0.4);
    assert(cycle.adaptation.observations == 1);
    assert(cycle.adaptation.mean_error >= 0.0 && cycle.adaptation.mean_error <= 1.0);
    assert(cycle.confidence >= 0.0 && cycle.confidence <= 1.0);
    assert(brain.learning_metric("forecast") != nullptr);

    const auto second = brain.predict("forecast", Scalar{0.9}, 0.9);
    const auto cycle2 = brain.learn_from_prediction("forecast", Scalar{0.9}, 0.8);
    assert(cycle2.adaptation.observations == 2);
    assert(cycle2.adaptation.mean_error < cycle.adaptation.mean_error);
    assert(second.created_sequence != 0);

    for (int i = 0; i < 10; ++i) {
        brain.predict("forecast", Scalar{0.9}, 0.9);
        const auto experience = brain.learn_from_prediction("forecast", Scalar{0.9}, 0.8);
        assert(experience.adaptation.observations == static_cast<std::uint64_t>(i + 3));
    }
    const auto* parameter = brain.evolution_parameter("forecast");
    assert(parameter != nullptr);
    assert(parameter->observations == 12);
    assert(parameter->value == 0.5);
    assert(cycle.adopted == 0);
    const double forecast_reliability = brain.prediction_reliability("forecast");
    assert(forecast_reliability > 0.9 && forecast_reliability < 1.0);

    // Categorical predictions do not belong in the numeric estimator, but
    // their explicit match/mismatch outcomes must still calibrate reliability.
    const auto categorical_wrong = brain.predict(
        "door-categorical-wrong", Scalar{true}, 0.9, "door_state");
    const auto categorical_wrong_feedback = brain.learn_from_prediction(
        categorical_wrong.key, Scalar{false}, 0.8);
    assert(categorical_wrong_feedback.adaptation.observations == 0);
    assert(brain.prediction_reliability("door_state") == 0.0);
    const auto categorical_right = brain.predict(
        "door-categorical-right", Scalar{true}, 0.9, "door_state");
    const auto categorical_right_feedback = brain.learn_from_prediction(
        categorical_right.key, Scalar{true}, 0.8);
    assert(categorical_right_feedback.adaptation.observations == 0);
    assert(brain.prediction_reliability("door_state") == 0.5);

    const auto resolve_wrong = brain.predict(
        "door-resolve-wrong", Scalar{true}, 0.9, "door_resolve");
    assert(!brain.resolve_prediction(resolve_wrong.key, Scalar{false}));
    assert(brain.prediction_reliability("door_resolve") == 0.0);
    const auto resolve_right = brain.predict(
        "door-resolve-right", Scalar{true}, 0.9, "door_resolve");
    assert(brain.resolve_prediction(resolve_right.key, Scalar{true}));
    assert(brain.prediction_reliability("door_resolve") == 0.5);

    const auto invalid = brain.learn_from_prediction("", Scalar{0.5}, 0.8);
    assert(invalid.adaptation.observations == 0);
    assert(invalid.adopted == 0);

    assert(brain.memory().all().size() >= 24);

    Brain restored(path);
    const auto* metric = restored.learning_metric("forecast");
    assert(metric != nullptr);
    assert(metric->observations == 12);
    assert(std::isfinite(metric->mean_error));
    const auto* restored_parameter = restored.evolution_parameter("forecast");
    assert(restored_parameter != nullptr);
    assert(restored_parameter->observations == 12);
    assert(restored_parameter->value == 0.5);
    assert(std::abs(
        restored.prediction_reliability("forecast") - forecast_reliability) < 1e-12);
    assert(restored.prediction_reliability("door_state") == 0.5);
    assert(restored.prediction_reliability("door_resolve") == 0.5);

    std::filesystem::remove(path, ec);
    std::filesystem::remove(path.string() + ".meta", ec);
    return 0;
}
