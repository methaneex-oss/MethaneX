#include "jarvis/core/cognitive_runtime.hpp"

#include <cassert>
#include <chrono>
#include <filesystem>
#include <thread>

using namespace jarvis::core;

int main() {
    const auto path = std::filesystem::temp_directory_path() / "jarvis_workspace_runtime_suite.bin";
    std::error_code ec;
    std::filesystem::remove(path, ec);

    Brain brain(path);
    CognitiveRuntime runtime(brain, CognitiveRuntimeConfig{8, 8, true});
    assert(runtime.start());

    CognitiveCycleInput input;
    input.observation = Event{0, 1, "test", "workspace", {{"value", 1.0}}};
    input.planning_horizon = 1;
    input.memory_limit = 4;
    input.reasoning_steps = 4;
    assert(runtime.submit(std::move(input), 1.0));

    for (int i = 0; i < 100 && runtime.pending_results() == 0; ++i)
        std::this_thread::sleep_for(std::chrono::milliseconds(2));

    const auto result = runtime.poll_result();
    assert(result.has_value());
    const auto workspace = runtime.workspace();
    assert(workspace.observation.has_value());
    assert(workspace.observation->event.kind == "workspace");
    assert(workspace.cycle == brain.state().cycle);

    runtime.stop();

    // With drain_on_stop=false, stop must discard queued work rather than
    // processing the entire backlog before returning.
    const auto discard_path = std::filesystem::temp_directory_path() / "jarvis_workspace_runtime_discard_suite.bin";
    std::filesystem::remove(discard_path, ec);

    const auto drain_path = std::filesystem::temp_directory_path() / "jarvis_workspace_runtime_drain_suite.bin";
    std::filesystem::remove(drain_path, ec);
    Brain drain_brain(drain_path);
    CognitiveRuntime drain_runtime(drain_brain, CognitiveRuntimeConfig{128, 0, true});
    assert(drain_runtime.start());
    constexpr std::uint64_t drain_submitted = 64;
    for (std::uint64_t i = 0; i < drain_submitted; ++i) {
        CognitiveCycleInput queued;
        queued.observation = Event{0, i + 1, "test", "drain", {{"value", static_cast<std::int64_t>(i)}}};
        queued.planning_horizon = 1;
        queued.memory_limit = 0;
        queued.reasoning_steps = 0;
        assert(drain_runtime.submit(std::move(queued), 1.0));
    }
    drain_runtime.stop();
    const auto drain_metrics = drain_runtime.metrics();
    assert(drain_metrics.accepted == drain_submitted);
    assert(drain_metrics.processed == drain_submitted);
    assert(drain_metrics.dropped_inputs == 0);
    std::filesystem::remove(drain_path, ec);

    Brain discard_brain(discard_path);
    CognitiveRuntime discard_runtime(discard_brain, CognitiveRuntimeConfig{512, 0, false});
    assert(discard_runtime.start());
    constexpr std::uint64_t submitted = 256;
    for (std::uint64_t i = 0; i < submitted; ++i) {
        CognitiveCycleInput queued;
        queued.observation = Event{0, i + 1, "test", "discard", {{"value", static_cast<std::int64_t>(i)}}};
        queued.planning_horizon = 1;
        queued.memory_limit = 0;
        queued.reasoning_steps = 0;
        assert(discard_runtime.submit(std::move(queued), 1.0));
    }
    discard_runtime.stop();
    const auto discard_metrics = discard_runtime.metrics();
    assert(discard_metrics.accepted == submitted);
    assert(discard_metrics.processed + discard_metrics.dropped_inputs == submitted);
    assert(discard_metrics.dropped_inputs > 0);
    assert(discard_runtime.pending_inputs() == 0);
    assert(!discard_runtime.running());
    std::filesystem::remove(discard_path, ec);
    std::filesystem::remove(path, ec);
    return 0;
}
