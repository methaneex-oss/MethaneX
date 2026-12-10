#pragma once

#include "causal_model.hpp"
#include "cognition.hpp"
#include "memory.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace jarvis::core {

enum class ReasoningKind : std::uint8_t { deduction, prediction, contradiction, consistency };

struct EpisodicReasoningEvidence {
    std::string conclusion_key;
    Scalar conclusion_value;
    std::uint64_t episode_sequence{0};
    double context_similarity{0.0};
    double memory_reliability{0.0};
    bool agrees{false};
};

struct ReasoningResult {
    ReasoningKind kind{ReasoningKind::consistency};
    bool valid{false};
    double confidence{0.0};
    std::string explanation;
    std::vector<Belief> conclusions;
    std::vector<EpisodicReasoningEvidence> episodic_evidence;
    std::vector<Belief> background_beliefs;
    double episodic_support{0.0};
    double episodic_conflict{0.0};
    // All conclusions include retained background beliefs for context. Only
    // active_conclusions may be used as current-state assumptions for prediction.
    std::vector<Belief> active_conclusions;
};

struct ReasoningProblem {
    std::vector<Belief> premises;
    std::vector<CausalLink> causal_links;
    std::size_t max_steps{8};
    // Retrieved prior episodes are evidence about what happened in similar
    // contexts, never silently promoted into current-state premises.
    std::vector<MemoryRecord> episodic_memories;
    Attributes current_context;
    std::uint64_t current_sequence{0};
    Attributes observed_context;
    std::uint64_t working_memory_floor{0};
    bool has_observation_context{false};
};

class ReasoningEngine {
public:
    ReasoningResult solve(const ReasoningProblem& problem) const;
    std::vector<Belief> infer(const std::vector<Belief>& premises,
                              const std::vector<CausalLink>& causal_links,
                              std::size_t max_steps) const;
    bool consistent(const std::vector<Belief>& beliefs) const noexcept;
};

} // namespace jarvis::core
