#include "jarvis/core/learning_loop.hpp"

#include <algorithm>
#include <cmath>

namespace jarvis::core {

LearningCycle LearningLoop::process(const LearningFeedback& feedback,
                                    AdaptationModel& adaptation,
                                    EvolutionModel& evolution) const {
    LearningCycle cycle{};
    if (feedback.key.empty() || !std::isfinite(feedback.predicted) ||
        !std::isfinite(feedback.actual) || !std::isfinite(feedback.fitness)) {
        return cycle;
    }

    cycle.adaptation = adaptation.observe(feedback.key, feedback.predicted, feedback.actual);
    cycle.confidence = adaptation.confidence(feedback.key);
    evolution.observe_fitness(feedback.key, std::clamp(feedback.fitness, -1.0, 1.0));
    cycle.proposals = evolution.propose();

    // A proposal is not evidence that a candidate was executed or improved.
    // Keep learning and proposal generation separate from adoption. Adoption
    // must pass through the experiment/controller lifecycle with execution and
    // evaluation evidence; this feedback-only path cannot supply that evidence.
    return cycle;
}

} // namespace jarvis::core
