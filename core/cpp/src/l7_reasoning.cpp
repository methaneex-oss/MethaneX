// L7 Reasoning Engine Implementation
#include "l7_reasoning.hpp"

namespace jarvis::l7 {

ReasoningEngine::ReasoningEngine() {}

ReasoningResult ReasoningEngine::deductive_reasoning(
    const std::vector<std::string>& premises,
    const std::string& conclusion
) {
    ReasoningResult result;
    result.type = ReasoningType::DEDUCTIVE;
    result.result_id = "reason-" + std::to_string(next_result_id_++);

    bool follows = follows_deductively(premises, conclusion);

    result.conclusions.push_back(conclusion);
    result.successful = follows;
    result.overall_confidence = follows ? 0.9 : 0.1;
    result.error_reason = follows ? "" : "Conclusion does not follow deductively from premises";

    ReasoningStep step;
    step.type = ReasoningType::DEDUCTIVE;
    step.premise = premises.empty() ? "no premises" : premises[0];
    step.conclusion = conclusion;
    step.confidence = result.overall_confidence;
    step.justification = follows ? "Valid deductive inference" : "Invalid deductive inference";
    step.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    result.steps.push_back(step);

    {
        std::lock_guard<std::mutex> lock(mutex_);
        history_.push_back(result);
    }
    return result;
}

ReasoningResult ReasoningEngine::inductive_reasoning(
    const std::vector<std::string>& observations,
    int sample_size
) {
    ReasoningResult result;
    result.type = ReasoningType::INDUCTIVE;
    result.result_id = "reason-" + std::to_string(next_result_id_++);

    // Induction: generalize from observations
    std::string conclusion = "Generalized pattern from " + std::to_string(observations.size()) +
                             " observations (sample=" + std::to_string(sample_size) + ")";
    result.conclusions.push_back(conclusion);
    result.successful = !observations.empty();
    result.overall_confidence = observations.empty() ? 0.0 : 0.6;
    result.error_reason = observations.empty() ? "No observations to induce from" : "";

    ReasoningStep step;
    step.type = ReasoningType::INDUCTIVE;
    step.premise = observations.empty() ? "" : observations[0];
    step.conclusion = conclusion;
    step.confidence = result.overall_confidence;
    step.justification = "Inductive generalization from " + std::to_string(observations.size()) + " observations";
    step.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    result.steps.push_back(step);

    {
        std::lock_guard<std::mutex> lock(mutex_);
        history_.push_back(result);
    }
    return result;
}

ReasoningResult ReasoningEngine::abductive_reasoning(
    const std::vector<std::string>& observations,
    const std::vector<std::string>& hypotheses
) {
    ReasoningResult result;
    result.type = ReasoningType::ABDUCTIVE;
    result.result_id = "reason-" + std::to_string(next_result_id_++);

    if (hypotheses.empty()) {
        result.conclusions.push_back("No hypotheses to explain observations");
        result.successful = false;
        result.overall_confidence = 0.0;
        result.error_reason = "No candidate hypotheses provided";
    } else {
        std::string best = best_explanation(observations, hypotheses);
        result.conclusions.push_back(best);
        result.successful = true;
        result.overall_confidence = 0.7;
        result.error_reason = "";

        // Mark rejected alternatives
        for (const auto& h : hypotheses) {
            if (h != best) {
                result.rejected_alternatives.push_back(h);
            }
        }
    }

    ReasoningStep step;
    step.type = ReasoningType::ABDUCTIVE;
    step.premise = observations.empty() ? "" : observations[0];
    step.conclusion = result.conclusions.empty() ? "" : result.conclusions[0];
    step.confidence = result.overall_confidence;
    step.justification = "Inference to best explanation";
    step.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    result.steps.push_back(step);

    {
        std::lock_guard<std::mutex> lock(mutex_);
        history_.push_back(result);
    }
    return result;
}

ReasoningResult ReasoningEngine::causal_reasoning(
    const std::vector<std::string>& causes,
    const std::vector<std::string>& effects,
    const std::vector<std::string>& observed_effects
) {
    ReasoningResult result;
    result.type = ReasoningType::CAUSAL;
    result.result_id = "reason-" + std::to_string(next_result_id_++);

    std::string conclusion;
    bool successful = false;
    double confidence = 0.5;

    for (const auto& cause : causes) {
        for (const auto& effect : effects) {
            for (const auto& observed : observed_effects) {
                if (effect == observed) {
                    conclusion = "Causal link: " + cause + " -> " + effect + " (observed: " + observed + ")";
                    successful = true;
                    confidence = 0.8;
                }
            }
        }
    }

    if (!successful) {
        conclusion = "No causal link found between specified causes and observed effects";
    }

    result.conclusions.push_back(conclusion);
    result.successful = successful;
    result.overall_confidence = confidence;
    result.error_reason = successful ? "" : "No causal connection established";

    ReasoningStep step;
    step.type = ReasoningType::CAUSAL;
    step.premise = causes.empty() ? "no causes" : causes[0];
    step.conclusion = conclusion;
    step.confidence = confidence;
    step.justification = "Causal reasoning over causes and effects";
    step.timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    result.steps.push_back(step);

    {
        std::lock_guard<std::mutex> lock(mutex_);
        history_.push_back(result);
    }
    return result;
}

ReasoningResult ReasoningEngine::reason(
    ReasoningType type,
    const std::vector<std::string>& premises,
    const std::vector<std::string>& conclusions
) {
    switch (type) {
        case ReasoningType::DEDUCTIVE:
            return deductive_reasoning(premises, conclusions.empty() ? "" : conclusions[0]);
        case ReasoningType::INDUCTIVE:
            return inductive_reasoning(premises, static_cast<int>(premises.size()));
        case ReasoningType::ABDUCTIVE:
            return abductive_reasoning(premises, conclusions);
        case ReasoningType::CAUSAL:
            return causal_reasoning(premises, conclusions, conclusions);
        default:
            ReasoningResult result;
            result.type = type;
            result.successful = false;
            result.error_reason = "Unsupported reasoning type";
            return result;
    }
}

std::vector<ReasoningResult> ReasoningEngine::history() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return history_;
}

std::optional<ReasoningResult> ReasoningEngine::last_result() const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (history_.empty()) return std::nullopt;
    return history_.back();
}

void ReasoningEngine::clear_history() {
    std::lock_guard<std::mutex> lock(mutex_);
    history_.clear();
}

bool ReasoningEngine::follows_deductively(
    const std::vector<std::string>& premises,
    const std::string& conclusion
) const {
    if (premises.empty()) return false;
    // Simple check: conclusion appears in premises or is logically implied
    return premises[0] == conclusion || premises[0].find(conclusion) != std::string::npos;
}

std::string ReasoningEngine::best_explanation(
    const std::vector<std::string>& observations,
    const std::vector<std::string>& hypotheses
) const {
    if (hypotheses.empty()) return "";
    // Simple: return first hypothesis (could be scored in production)
    return hypotheses[0];
}

}  // namespace jarvis::l7