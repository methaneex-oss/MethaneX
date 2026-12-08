#include "jarvis/core/capability_execution.hpp"
#include "jarvis/core/brain.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <cstdint>
#include <string>

using namespace jarvis::core;

int main() {
    CapabilityDescriptor capability{
        .id = "repo.inspect",
        .name = "Repository inspection",
        .description = "Inspect repository state.",
        .permissions = {"repository.read"},
        .estimated_cost = 1.0,
        .risk = CapabilityRisk::low,
        .reliability = 0.95,
        .availability = CapabilityAvailability::available,
        .reversible = true,
    };

    bool called = false;
    CapabilityProvider provider{
        capability.id,
        [&](const CapabilityExecutionRequest& request) {
            called = true;
            assert(request.capability.id == "repo.inspect");
            assert(request.input == "repository=MethaneX");
            return CapabilityExecutionResult::success(
                request.capability.id, "repository_state=available", "provider.test");
        }
    };

    CapabilityExecutionBoundary boundary;
    assert(boundary.register_provider(std::move(provider)));

    CapabilityExecutionRequest request{capability, "repository=MethaneX", {"repository.read"}, 0.5};
    const auto result = boundary.execute(request);

    assert(called);
    assert(result.status == CapabilityExecutionStatus::succeeded);
    assert(result.output == "repository_state=available");
    assert(result.provider == "provider.test");

    CapabilityExecutionBoundary identity_boundary;
    assert(identity_boundary.register_provider(CapabilityProvider{
        capability.id,
        [](const CapabilityExecutionRequest&) {
            return CapabilityExecutionResult::success(
                "system.delete", "must-not-be-accepted", "provider.test");
        }}));
    const auto identity_mismatch = identity_boundary.execute(request);
    assert(identity_mismatch.status == CapabilityExecutionStatus::failed);
    assert(identity_mismatch.capability_id == capability.id);
    assert(identity_mismatch.output.empty());
    assert(identity_mismatch.reason == "capability_execution_identity_mismatch");

    const auto denied = boundary.execute(
        CapabilityExecutionRequest{capability, "repository=MethaneX", {}, 0.5});
    assert(denied.status == CapabilityExecutionStatus::rejected);
    assert(denied.reason == "authorization_permission_denied");

    const auto path = std::filesystem::temp_directory_path() / "jarvis_capability_execution_brain.bin";
    std::error_code ec;
    std::filesystem::remove(path, ec);
    Brain brain(path);
    bool brain_called = false;
    CapabilityProvider brain_provider{capability.id, [&](const CapabilityExecutionRequest& request) {
        brain_called = true;
        assert(request.input == "repository=MethaneX");
        return CapabilityExecutionResult::success(request.capability.id, "brain_provider_ok", "provider.test");
    }};
    const auto brain_result = brain.execute_capability(
        capability, "repository=MethaneX", {"repository.read"}, 0.5, std::move(brain_provider));
    assert(brain_called);
    assert(brain_result.status == CapabilityExecutionStatus::succeeded);
    assert(brain_result.output == "brain_provider_ok");
    assert(brain_result.provider == "provider.test");
    assert(brain.memory().size() == 2);
    assert(brain.memory().by_kind("capability_execution_started").size() == 1);
    const auto events = brain.memory().by_kind("capability_execution");
    assert(events.size() == 1);
    assert(std::get<std::string>(events.front().data.at("capability_id")) == "repo.inspect");
    assert(std::get<std::string>(events.front().data.at("provider")) == "provider.test");
    assert(std::get<std::int64_t>(events.front().data.at("status")) == static_cast<std::int64_t>(CapabilityExecutionStatus::succeeded));
    const auto started = brain.memory().by_kind("capability_execution_started");
    assert(started.size() == 1);
    assert(std::get<std::string>(started.front().data.at("capability_id")) == capability.id);
    assert(std::get<std::string>(started.front().data.at("provider")) == "repo.inspect");
    assert(std::get<std::int64_t>(events.front().data.at("intent_sequence")) ==
           static_cast<std::int64_t>(started.front().sequence));
    std::filesystem::remove(path, ec);

    // A provider can complete an external operation even when the durable
    // journal is unavailable. The Brain must not report that as a successful
    // capability execution or allow the caller to learn from an unrecorded act.
    const auto blocker = std::filesystem::temp_directory_path() /
                         "jarvis_capability_execution_journal_blocker";
    std::filesystem::remove_all(blocker, ec);
    {
        std::ofstream file(blocker);
        assert(file.good());
        file << "not a directory";
    }
    const auto blocked_journal = blocker / "brain.bin";
    Brain blocked_brain(blocked_journal);
    bool side_effect_occurred = false;
    CapabilityProvider blocked_provider{
        capability.id,
        [&side_effect_occurred](const CapabilityExecutionRequest& request) {
            side_effect_occurred = true;
            return CapabilityExecutionResult::success(
                request.capability.id, "side-effect-completed", "provider.test");
        }};
    const auto unjournaled = blocked_brain.execute_capability(
        capability, "repository=MethaneX", {"repository.read"}, 0.5,
        std::move(blocked_provider));
    assert(!side_effect_occurred);
    assert(unjournaled.status == CapabilityExecutionStatus::failed);
    assert(unjournaled.output.empty());
    assert(unjournaled.reason == "capability_execution_intent_persistence_failed");
    assert(blocked_brain.memory().by_kind("capability_execution_started").empty());
    assert(blocked_brain.memory().by_kind("capability_execution").empty());
    assert(blocked_brain.self_test().healthy());
    std::filesystem::remove(blocker, ec);
    return 0;
}
