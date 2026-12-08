#include "jarvis/core/brain.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iterator>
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
    }

    remove_checkpoint(source_path);
    remove_checkpoint(clone_path);
    return 0;
}
