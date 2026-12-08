#include "jarvis/core/brain.hpp"

#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <fstream>
#include <string>
#include <system_error>

using namespace jarvis::core;

namespace {

std::string bytes(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return {};
    return std::string(std::istreambuf_iterator<char>(input),
                       std::istreambuf_iterator<char>());
}

void remove_checkpoint(const std::filesystem::path& path) {
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
    ignored.clear();
    std::filesystem::remove(path.string() + ".meta", ignored);
}

} // namespace

int main() {
    const auto root = std::filesystem::temp_directory_path();
    const auto source_path = root / "jarvis_evaluation_fork_source.bin";
    const auto clone_path = root / "jarvis_evaluation_fork_clone.bin";
    remove_checkpoint(source_path);
    remove_checkpoint(clone_path);

    {
        Brain training(source_path);
        const auto first = training.observe(Event{
            0, 1, "sensor", "observation", {{"temperature", 24.0}, {"mode", std::string("eco")}}});
        assert(first.event.sequence != 0);
        Goal goal;
        goal.id = "preserve-training-goal";
        goal.description = "Persist across evaluation fork";
        goal.priority = 0.7;
        assert(training.create_goal(goal));
        assert(training.activate_goal(goal.id));

        const auto source_journal_before = bytes(source_path);
        const auto source_metadata_before = bytes(source_path.string() + ".meta");
        const auto source_size_before = training.memory().size();
        const auto source_cycle_before = training.state().cycle;

        auto evaluation = training.fork_for_evaluation(clone_path);
        assert(evaluation != nullptr);
        assert(evaluation->memory().size() == source_size_before);
        assert(evaluation->state().cycle == source_cycle_before);
        assert(evaluation->goals().size() == training.goals().size());
        assert(bytes(clone_path) == source_journal_before);
        assert(bytes(clone_path.string() + ".meta") == source_metadata_before);

        // The evaluation copy is a real reconstructed Brain. Its ordinary
        // cognition/learning APIs may mutate the copy without touching training.
        const auto evaluated = evaluation->observe(Event{
            0, 2, "evaluation", "observation", {{"temperature", 31.0}, {"mode", std::string("eco")}}});
        assert(evaluated.event.sequence > first.event.sequence);
        assert(evaluation->record_action_outcome("evaluation-only-action", 0.8));
        assert(evaluation->action_outcome_bias("evaluation-only-action") > 0.0);

        assert(training.memory().size() == source_size_before);
        assert(training.state().cycle == source_cycle_before);
        assert(training.action_outcome_bias("evaluation-only-action") == 0.0);
        assert(bytes(source_path) == source_journal_before);
        assert(bytes(source_path.string() + ".meta") == source_metadata_before);

        // A destination is never overwritten: the checkpoint fork must fail
        // rather than silently replace an earlier evaluation state.
        assert(training.fork_for_evaluation(clone_path) == nullptr);

        // Exercise the actual CognitiveAgent lifecycle through the evaluation
        // session. The evaluator observes a separate episode; its journal grows
        // while the training journal and Brain state remain byte-for-byte stable.
        const auto session_path = root / "jarvis_evaluation_session_clone.bin";
        remove_checkpoint(session_path);
        CognitiveEnvironment held_out;
        held_out.reset = [] {};
        held_out.observe = [] {
            return Event{0, 4, "held-out-environment", "observation",
                         {{"temperature", 29.0}, {"mode", std::string("eco")}}};
        };
        held_out.available_actions = [] { return std::vector<CandidateAction>{}; };
        held_out.execute = [](const CandidateAction&) { return false; };
        held_out.verify = [](const CandidateAction&) { return false; };
        held_out.reward = [](const Event&, const ActionExecutionResult&, const Event&) { return 0.0; };
        held_out.terminal = [] { return true; };
        const auto training_bytes_before_session = bytes(source_path);
        const auto training_cycle_before_session = training.state().cycle;
        CognitiveEvaluationSession session(training, session_path, std::move(held_out));
        assert(session.ready());
        const auto evaluation_result = session.run(1, 1);
        assert(evaluation_result.error.empty());
        assert(evaluation_result.completed_episodes == 1);
        assert(session.evaluation_brain() != nullptr);
        assert(session.evaluation_brain()->memory().size() > source_size_before);
        assert(bytes(source_path) == training_bytes_before_session);
        assert(training.state().cycle == training_cycle_before_session);
        assert(training.action_outcome_bias("evaluation-only-action") == 0.0);
        remove_checkpoint(session_path);
    }

    remove_checkpoint(source_path);
    remove_checkpoint(clone_path);

    // The memory sidecar is part of the checkpoint, not disposable metadata.
    const auto metadata_source = root / "jarvis_evaluation_metadata_source.bin";
    const auto metadata_clone = root / "jarvis_evaluation_metadata_clone.bin";
    remove_checkpoint(metadata_source);
    remove_checkpoint(metadata_clone);
    {
        Memory source_memory(16, metadata_source);
        Event remembered{0, 3, "sensor", "episodic", {{"value", 7.0}}};
        const auto sequence = source_memory.append(remembered);
        assert(sequence != 0);
        assert(source_memory.promote(sequence, MemoryTier::Semantic, 0.9, 0.8));
        assert(source_memory.copy_checkpoint_to(metadata_clone));
        Memory recovered_memory(16, metadata_clone);
        const auto semantic = recovered_memory.salient(4, MemoryTier::Semantic);
        assert(semantic.size() == 1);
        assert(semantic.front().event.sequence == sequence);
        assert(std::abs(semantic.front().salience - 0.9) < 1e-9);
        assert(std::abs(semantic.front().confidence - 0.8) < 1e-9);
    }
    remove_checkpoint(metadata_source);
    remove_checkpoint(metadata_clone);


    // Refuse an existing destination without deleting or replacing its bytes.
    const auto collision_source = root / "jarvis_evaluation_collision_source.bin";
    const auto collision_target = root / "jarvis_evaluation_collision_target.bin";
    remove_checkpoint(collision_source);
    remove_checkpoint(collision_target);
    {
        Memory collision_memory(16, collision_source);
        {
            std::ofstream sentinel(collision_target, std::ios::binary);
            sentinel << "owned-by-another-process";
        }
        assert(!collision_memory.copy_checkpoint_to(collision_target));
        assert(bytes(collision_target) == "owned-by-another-process");
    }
    remove_checkpoint(collision_source);
    remove_checkpoint(collision_target);

    // An orphaned metadata sidecar is an inconsistent checkpoint and must
    // never be copied as if it represented an empty, valid Brain.
    const auto orphan_source = root / "jarvis_evaluation_orphan_source.bin";
    const auto orphan_target = root / "jarvis_evaluation_orphan_target.bin";
    remove_checkpoint(orphan_source);
    remove_checkpoint(orphan_target);
    {
        std::ofstream orphan(orphan_source.string() + ".meta", std::ios::binary);
        orphan << "orphan-metadata";
    }
    {
        Memory orphan_memory(16, orphan_source);
        assert(!orphan_memory.copy_checkpoint_to(orphan_target));
        assert(!std::filesystem::exists(orphan_target));
        assert(bytes(orphan_source.string() + ".meta") == "orphan-metadata");
    }
    remove_checkpoint(orphan_source);
    remove_checkpoint(orphan_target);

    return 0;
}
