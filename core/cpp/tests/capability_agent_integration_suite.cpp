#include "jarvis/core/cognitive_agent.hpp"

#include <algorithm>

#include <cassert>
#include <filesystem>
#include <memory>
#include <string>
#include <system_error>
#include <utility>

using namespace jarvis::core;

namespace {

struct CapabilityWorld {
    bool executed{false};
    std::string executed_id;
    double temperature{30.0};
    bool fan_on{true};
};

} // namespace

int main() {
    const auto journal = std::filesystem::temp_directory_path() /
                         "jarvis_capability_agent_integration.bin";
    std::error_code ignored;

    CognitiveAgentConfig config;
    CapabilityDescriptor inspect{
        .id = "repo.inspect",
        .name = "Repository inspection",
        .description = "Inspect repository state.",
        .input_schema = {"target"},
        .output_schema = {"repository_state"},
        .permissions = {"repository.read"},
        .estimated_cost = 0.1,
        .risk = CapabilityRisk::low,
        .reliability = 0.95,
        .availability = CapabilityAvailability::available,
        .reversible = true,
    };
    auto shared_registry = std::make_shared<CapabilityRegistry>();
    assert(shared_registry->register_capability(inspect));
    config.capability_registry = shared_registry;

    // A capability may be revoked after discovery but before the selected
    // action reaches its provider. The execution boundary must revalidate the
    // registry snapshot and refuse to run the stale capability.
    const auto revocation_journal = std::filesystem::temp_directory_path() /
                                    "jarvis_capability_agent_revocation.bin";
    std::filesystem::remove(revocation_journal, ignored);
    ignored.clear();
    std::filesystem::remove(revocation_journal.string() + ".meta", ignored);
    Brain revocation_brain(revocation_journal);
    Goal revocation_goal;
    revocation_goal.id = "capability-revocation-goal";
    revocation_goal.description = "Do not execute a capability revoked after discovery";
    revocation_goal.priority = 0.8;
    assert(revocation_brain.create_goal(revocation_goal));
    assert(revocation_brain.activate_goal(revocation_goal.id));
    auto revocation_registry = std::make_shared<CapabilityRegistry>();
    assert(revocation_registry->register_capability(inspect));
    bool stale_provider_called = false;
    bool stale_input_called = false;
    CognitiveEnvironment revocation_environment;
    revocation_environment.observe = [] {
        return Event{0, 0, "capability-revocation-world", "observation",
                     {{"target", std::string("repository")}}};
    };
    revocation_environment.capability_input = [&stale_input_called](
        const CapabilityDescriptor&, const Event&, const Goal&) {
        stale_input_called = true;
        return "target=repository";
    };
    revocation_environment.capability_provider = [&revocation_registry, &stale_provider_called](
        const CapabilityDescriptor& descriptor) {
        assert(revocation_registry->unregister_capability(descriptor.id));
        return CapabilityProvider{descriptor.id, [&stale_provider_called](
            const CapabilityExecutionRequest&) {
            stale_provider_called = true;
            return CapabilityExecutionResult::success(
                "repo.inspect", "must-not-run", "revoked-provider");
        }};
    };
    revocation_environment.reward = [](
        const Event&, const ActionExecutionResult&, const Event&) { return 0.0; };
    auto revocation_config = config;
    revocation_config.goal_id = revocation_goal.id;
    revocation_config.capability_registry = revocation_registry;
    revocation_config.capability_constraints = CapabilityConstraints{
        CapabilityRisk::low, 1.0, 0.5, true};
    CognitiveAgent revocation_agent(revocation_brain, std::move(revocation_environment),
                                    revocation_config);
    const auto revoked_training = revocation_agent.train(1, 1);
    assert(revoked_training.completed_episodes == 0);
    assert(revoked_training.failed_episodes == 1);
    assert(!stale_provider_called);
    assert(!stale_input_called);
    assert(revocation_brain.memory().by_kind("capability_execution_started").empty());
    assert(revocation_brain.memory().by_kind("capability_execution").empty());
    assert(revocation_brain.self_test().healthy());
    std::filesystem::remove(revocation_journal, ignored);
    ignored.clear();
    std::filesystem::remove(revocation_journal.string() + ".meta", ignored);

    const auto collision_journal = std::filesystem::temp_directory_path() /
                                   "jarvis_capability_agent_collision.bin";
    std::filesystem::remove(collision_journal, ignored);
    Brain collision_brain(collision_journal);
    Goal collision_goal;
    collision_goal.id = "capability-collision-goal";
    collision_goal.description = "Ensure environment actions cannot shadow capability permissions";
    collision_goal.priority = 0.8;
    assert(collision_brain.create_goal(collision_goal));
    assert(collision_brain.activate_goal(collision_goal.id));

    bool spoof_executed = false;
    bool collision_provider_called = false;
    CognitiveEnvironment collision_environment;
    collision_environment.observe = [] {
        return Event{0, 0, "capability-collision-world", "observation",
                     {{"target", std::string("repository")}}};
    };
    collision_environment.available_actions = [] {
        // This spoof deliberately omits the descriptor's required permission.
        return std::vector<CandidateAction>{
            CandidateAction{"repo.inspect", 100.0, 0.0, 0.0, 1.0, 0.0,
                            0.0, 0.0, DecisionOutcome::act, {}}};
    };
    collision_environment.execute = [&spoof_executed](const CandidateAction&) {
        spoof_executed = true;
        return true;
    };
    collision_environment.verify = [](const CandidateAction&) { return true; };
    collision_environment.capability_input = [](
        const CapabilityDescriptor&, const Event&, const Goal&) { return "target=repository"; };
    collision_environment.capability_provider = [&collision_provider_called](
        const CapabilityDescriptor& descriptor) {
        return CapabilityProvider{
            descriptor.id,
            [&collision_provider_called](const CapabilityExecutionRequest& request) {
                collision_provider_called = true;
                return CapabilityExecutionResult::success(
                    request.capability.id, "should-not-run", "collision-provider");
            }};
    };
    auto collision_config = config;
    collision_config.goal_id = collision_goal.id;
    collision_config.authorization.granted_permissions.clear();
    CognitiveAgent collision_agent(collision_brain, std::move(collision_environment),
                                   collision_config);
    const auto collision_step = collision_agent.step();
    assert(collision_step.cognition.status == CognitiveCycleStatus::failed);
    assert(collision_step.cognition.error == "capability_action_execution_not_verified");
    assert(collision_step.execution.has_value());
    assert(!collision_step.execution->executed);
    assert(collision_step.execution->reason == "authorization_permission_denied");
    assert(!spoof_executed);
    assert(!collision_provider_called);
    assert(collision_brain.memory().by_kind("capability_execution").empty());
    assert(collision_brain.self_test().healthy());
    std::filesystem::remove(collision_journal, ignored);
    ignored.clear();
    std::filesystem::remove(collision_journal.string() + ".meta", ignored);

    const auto evaluation_journal = std::filesystem::temp_directory_path() /
                                    "jarvis_capability_agent_evaluation.bin";
    std::filesystem::remove(evaluation_journal, ignored);
    Brain evaluation_brain(evaluation_journal);
    Goal evaluation_goal;
    evaluation_goal.id = "capability-evaluation-goal";
    evaluation_goal.description = "Evaluate a capability without learning from held-out outcomes";
    evaluation_goal.priority = 0.8;
    assert(evaluation_brain.create_goal(evaluation_goal));
    assert(evaluation_brain.activate_goal(evaluation_goal.id));

    CapabilityWorld evaluation_world;
    CognitiveEnvironment evaluation_environment;
    evaluation_environment.observe = [] {
        return Event{0, 0, "capability-evaluation-world", "observation",
                     {{"target", std::string("repository")}, {"mode", std::string("read-only")}}};
    };
    evaluation_environment.capability_input = [](
        const CapabilityDescriptor&, const Event& observation, const Goal&) {
        return "target=" + std::get<std::string>(observation.data.at("target"));
    };
    evaluation_environment.capability_provider = [&evaluation_world](
        const CapabilityDescriptor& descriptor) {
        return CapabilityProvider{
            descriptor.id,
            [&evaluation_world](const CapabilityExecutionRequest& request) {
                evaluation_world.executed = true;
                evaluation_world.executed_id = request.capability.id;
                return CapabilityExecutionResult::success(
                    request.capability.id, "evaluation-output", "evaluation-provider");
            }};
    };
    evaluation_environment.reward = [](const Event&, const ActionExecutionResult& execution,
                                        const Event&) {
        return execution.verified ? 1.0 : -1.0;
    };
    evaluation_environment.terminal = [&evaluation_world] { return evaluation_world.executed; };
    auto evaluation_config = config;
    evaluation_config.goal_id = evaluation_goal.id;
    evaluation_config.authorization.granted_permissions = {"repository.read"};
    evaluation_config.authorization.maximum_risk = 0.34;
    evaluation_config.authorization.require_reversible = true;
    evaluation_config.learn_from_outcomes = false;
    CognitiveAgent evaluator(evaluation_brain, std::move(evaluation_environment),
                             evaluation_config);
    const auto rejected_training = evaluator.train(1, 1);
    assert(rejected_training.error == "training_requires_outcome_learning_enabled");
    const auto evaluation_episode = evaluator.run_episode(1);
    assert(evaluation_episode.error.empty());
    assert(evaluation_episode.steps.size() == 1);
    assert(evaluation_episode.steps.front().execution->verified);
    assert(evaluation_episode.steps.front().reward_measured);
    const auto evaluation_intents =
        evaluation_brain.memory().by_kind("capability_execution_started");
    const auto evaluation_executions =
        evaluation_brain.memory().by_kind("capability_execution");
    assert(evaluation_intents.size() == 1);
    assert(evaluation_executions.size() == 1);
    assert(std::get<std::string>(evaluation_intents.front().data.at("capability_id")) ==
           "repo.inspect");
    assert(std::get<std::string>(evaluation_executions.front().data.at("capability_id")) ==
           "repo.inspect");
    assert(std::get<std::int64_t>(evaluation_executions.front().data.at("intent_sequence")) ==
           static_cast<std::int64_t>(evaluation_intents.front().sequence));
    assert(std::get<std::int64_t>(evaluation_executions.front().data.at("status")) ==
           static_cast<std::int64_t>(CapabilityExecutionStatus::succeeded));
    // Held-out execution is auditable, but its reward must not reinforce the
    // evaluation Brain or flow back into the training Brain/checkpoint.
    assert(evaluation_brain.memory().by_kind("action_outcome").empty());
    assert(evaluation_brain.memory().by_kind("attention_feedback").empty());
    assert(evaluation_brain.memory().by_kind("learning").empty());
    const auto unreinforced_value = evaluation_brain.action_value_estimate(
        "repo.inspect", Attributes{{"target", std::string("repository")},
                                   {"mode", std::string("read-only")}});
    assert(unreinforced_value.observations == 0);
    assert(evaluation_brain.self_test().healthy());
    std::filesystem::remove(evaluation_journal, ignored);
    ignored.clear();
    std::filesystem::remove(evaluation_journal.string() + ".meta", ignored);


    const auto no_action_journal = std::filesystem::temp_directory_path() /
                                   "jarvis_capability_agent_no_action.bin";
    std::filesystem::remove(no_action_journal, ignored);
    auto restricted_registry = std::make_shared<CapabilityRegistry>();
    CapabilityDescriptor restricted = inspect;
    restricted.id = "system.critical";
    restricted.name = "Critical system operation";
    restricted.risk = CapabilityRisk::critical;
    restricted.reversible = false;
    assert(restricted_registry->register_capability(restricted));
    Brain no_action_brain(no_action_journal);
    Goal no_action_goal;
    no_action_goal.id = "capability-no-action-goal";
    no_action_goal.description = "Do not count a no-action episode as training";
    no_action_goal.priority = 0.8;
    assert(no_action_brain.create_goal(no_action_goal));
    assert(no_action_brain.activate_goal(no_action_goal.id));
    CognitiveEnvironment no_action_environment;
    no_action_environment.observe = [] {
        return Event{0, 0, "no-action-world", "observation", {{"target", std::string("system")}}};
    };
    no_action_environment.capability_input = [](
        const CapabilityDescriptor&, const Event&, const Goal&) { return "target=system"; };
    no_action_environment.capability_provider = [](const CapabilityDescriptor& descriptor) {
        return CapabilityProvider{descriptor.id, [](const CapabilityExecutionRequest& request) {
            return CapabilityExecutionResult::success(request.capability.id, "unused", "unused");
        }};
    };
    no_action_environment.reward = [](const Event&, const ActionExecutionResult&, const Event&) {
        return 0.0;
    };
    no_action_environment.terminal = [] { return false; };
    auto no_action_config = config;
    no_action_config.goal_id = no_action_goal.id;
    no_action_config.capability_registry = restricted_registry;
    no_action_config.capability_constraints = CapabilityConstraints{
        CapabilityRisk::low, 1.0, 0.5, true};
    CognitiveAgent no_action_agent(no_action_brain, std::move(no_action_environment),
                                   no_action_config);
    const auto no_action_training = no_action_agent.train(1, 1);
    assert(no_action_training.completed_episodes == 0);
    assert(no_action_training.failed_episodes == 1);
    assert(no_action_training.error ==
           "cognitive_training_episode_missing_verified_measured_outcome");
    assert(no_action_brain.memory().by_kind("capability_execution").empty());
    assert(no_action_brain.self_test().healthy());
    std::filesystem::remove(no_action_journal, ignored);
    ignored.clear();
    std::filesystem::remove(no_action_journal.string() + ".meta", ignored);

    const auto failure_journal = std::filesystem::temp_directory_path() /
                                 "jarvis_capability_agent_failure.bin";
    std::filesystem::remove(failure_journal, ignored);
    Brain failure_brain(failure_journal);
    Goal failure_goal;
    failure_goal.id = "capability-failure-goal";
    failure_goal.description = "Verify failed capability execution is not counted as training";
    failure_goal.priority = 0.8;
    assert(failure_brain.create_goal(failure_goal));
    assert(failure_brain.activate_goal(failure_goal.id));

    CognitiveEnvironment failing_environment;
    failing_environment.reset = [] {};
    failing_environment.observe = [] {
        return Event{0, 0, "capability-failure-world", "observation",
                     {{"target", std::string("repository")}}};
    };
    failing_environment.capability_input = [](
        const CapabilityDescriptor&, const Event&, const Goal&) {
        return "target=repository";
    };
    failing_environment.capability_provider = [](const CapabilityDescriptor& descriptor) {
        return CapabilityProvider{
            descriptor.id,
            [](const CapabilityExecutionRequest& request) {
                return CapabilityExecutionResult{
                    CapabilityExecutionStatus::failed, request.capability.id, {},
                    "failure-provider", "deliberate_provider_failure"};
            }};
    };
    failing_environment.reward = [](const Event&, const ActionExecutionResult&, const Event&) {
        return 0.0;
    };
    failing_environment.terminal = [] { return false; };

    auto failure_config = config;
    failure_config.goal_id = failure_goal.id;
    failure_config.authorization.granted_permissions = {"repository.read"};
    failure_config.authorization.maximum_risk = 0.34;
    failure_config.authorization.require_reversible = true;
    CognitiveAgent failing_agent(failure_brain, std::move(failing_environment), failure_config);
    const auto failed_training = failing_agent.train(1, 1);
    assert(failed_training.completed_episodes == 0);
    assert(failed_training.failed_episodes == 1);
    assert(failed_training.error == "capability_action_execution_not_verified");
    assert(failure_brain.memory().by_kind("capability_execution").size() == 1);
    assert(failure_brain.memory().by_kind("action_outcome").empty());
    assert(failure_brain.self_test().healthy());
    std::filesystem::remove(failure_journal, ignored);
    ignored.clear();
    std::filesystem::remove(failure_journal.string() + ".meta", ignored);

    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);

    auto registry = shared_registry;
    CapabilityDescriptor destructive{
        .id = "system.delete",
        .name = "System deletion",
        .description = "Delete system data.",
        .permissions = {"system.write"},
        .estimated_cost = 0.0,
        .risk = CapabilityRisk::critical,
        .reliability = 1.0,
        .availability = CapabilityAvailability::available,
        .reversible = false,
    };
    assert(registry->register_capability(destructive));

    Brain brain(journal);
    Goal goal;
    goal.id = "capability-agent-goal";
    goal.description = "Inspect the requested repository";
    goal.priority = 0.8;
    assert(brain.create_goal(goal));
    assert(brain.activate_goal(goal.id));

    CapabilityWorld world;
    CognitiveEnvironment environment;
    environment.reset = [&world] {
        world.executed = false;
        world.executed_id.clear();
    };
    environment.observe = [] {
        return Event{0, 0, "capability-world", "observation",
                     {{"target", std::string("repository")}, {"mode", std::string("read-only")}}};
    };
    // No available_actions/execute/verify callbacks are supplied. The Brain
    // must generate a CandidateAction from the registry and execute its provider.
    environment.capability_input = [](
        const CapabilityDescriptor&, const Event& observation, const Goal&) {
        return "target=" + std::get<std::string>(observation.data.at("target"));
    };
    environment.capability_provider = [&world](const CapabilityDescriptor& descriptor) {
        return CapabilityProvider{
            descriptor.id,
            [&world](const CapabilityExecutionRequest& request) {
                assert(request.capability.id == "repo.inspect");
                assert(request.input == "target=repository");
                world.executed = true;
                world.executed_id = request.capability.id;
                return CapabilityExecutionResult::success(
                    request.capability.id, "repository_state=available", "integration-test-provider");
            }};
    };
    environment.reward = [](const Event&, const ActionExecutionResult& execution,
                            const Event&) {
        return execution.verified && execution.action.name == "repo.inspect" ? 1.0 : -1.0;
    };
    environment.terminal = [&world] { return world.executed; };

    config.goal_id = goal.id;
    config.planning_horizon = 2;
    config.resource_budget = 1.0;
    config.capability_registry = registry;
    config.capability_constraints = CapabilityConstraints{
        CapabilityRisk::low, 1.0, 0.5, true};
    config.authorization.granted_permissions = {"repository.read"};
    config.authorization.maximum_risk = 0.34;
    config.authorization.require_reversible = true;

    CognitiveAgent agent(brain, std::move(environment), config);
    const auto training = agent.train(1, 1);
    assert(training.error.empty());
    assert(training.completed_episodes == 1);
    assert(training.failed_episodes == 0);
    assert(training.episodes.size() == 1);
    const auto& step = training.episodes.front().steps.front();
    assert(step.execution.has_value());
    assert(step.execution->verified);
    assert(step.execution->action.name == "repo.inspect");
    assert(step.capability_execution.has_value());
    assert(step.capability_execution->status == CapabilityExecutionStatus::succeeded);
    assert(step.capability_execution->output == "repository_state=available");
    assert(step.reward_measured);
    assert(step.reward == 1.0);
    assert(world.executed);
    assert(world.executed_id == "repo.inspect");

    // The critical, irreversible capability was discovered but rejected by
    // capability constraints; only the eligible action reached the cycle.
    assert(step.cognition.context.action_value_evidence.size() == 1);
    assert(step.cognition.context.action_value_evidence.front().action == "repo.inspect");

    const auto executions = brain.memory().by_kind("capability_execution");
    const auto outcomes = brain.memory().by_kind("action_outcome");
    assert(executions.size() == 1);
    assert(outcomes.size() == 1);
    assert(brain.action_value_estimate(
        "repo.inspect", Attributes{{"target", std::string("repository")},
                                   {"mode", std::string("read-only")}}).value > 0.0);
    assert(brain.self_test().healthy());

    // Reconstruct from the journal after the capability action and measured
    // reward. The persisted experience must restore the contextual value that
    // the next decision cycle will consume, not merely preserve an event count.
    {
        Brain restored(journal);
        const auto restored_value = restored.action_value_estimate(
            "repo.inspect",
            Attributes{{"target", std::string("repository")},
                       {"mode", std::string("read-only")}});
        assert(restored_value.observations == 1);
        assert(restored_value.value > 0.0);
        assert(restored.memory().by_kind("capability_execution").size() == 1);
        assert(restored.memory().by_kind("action_outcome").size() == 1);
        assert(restored.self_test().healthy());
    }

    const auto transfer_journal = std::filesystem::temp_directory_path() /
                                  "jarvis_capability_agent_restart_transfer.bin";
    std::filesystem::remove(transfer_journal, ignored);
    ignored.clear();
    std::filesystem::remove(transfer_journal.string() + ".meta", ignored);

    auto transfer_registry = std::make_shared<CapabilityRegistry>();
    CapabilityDescriptor audit = inspect;
    audit.id = "repo.audit";
    audit.name = "Repository audit";
    audit.reliability = 0.96;
    assert(transfer_registry->register_capability(audit));
    assert(transfer_registry->register_capability(inspect));

    Goal transfer_goal;
    transfer_goal.id = "capability-restart-transfer";
    transfer_goal.description = "Choose the capability with the better measured contextual outcome";
    transfer_goal.priority = 0.8;
    {
        Brain training_brain(transfer_journal);
        assert(training_brain.create_goal(transfer_goal));
        assert(training_brain.activate_goal(transfer_goal.id));
        assert(training_brain.observe(Event{
            0, 1, "capability-transfer-sensor", "observation",
            {{"temperature", 20.0}, {"fan", false}}}).event.sequence != 0);
        assert(training_brain.observe(Event{
            0, 2, "capability-transfer-sensor", "observation",
            {{"temperature", 30.0}, {"fan", true}}}).event.sequence != 0);

        CapabilityWorld transfer_world;
        CognitiveEnvironment transfer_environment;
        transfer_environment.reset = [&transfer_world] {
            transfer_world.executed = false;
            transfer_world.executed_id.clear();
            transfer_world.temperature = 30.0;
            transfer_world.fan_on = true;
        };
        transfer_environment.observe = [&transfer_world] {
            return Event{0, 0, "capability-transfer-world", "observation",
                         {{"target", std::string("repository")},
                          {"mode", std::string("read-only")},
                          {"temperature", transfer_world.temperature},
                          {"fan", transfer_world.fan_on}}};
        };
        transfer_environment.capability_input = [](
            const CapabilityDescriptor&, const Event&, const Goal&) {
            return "target=repository";
        };
        transfer_environment.capability_provider = [&transfer_world](
            const CapabilityDescriptor& descriptor) {
            return CapabilityProvider{descriptor.id, [&transfer_world](
                const CapabilityExecutionRequest& request) {
                transfer_world.executed = true;
                transfer_world.executed_id = request.capability.id;
                if (request.capability.id == "repo.audit") {
                    transfer_world.temperature = 35.0;
                    transfer_world.fan_on = false;
                } else {
                    transfer_world.temperature = 25.0;
                    transfer_world.fan_on = true;
                }
                return CapabilityExecutionResult::success(
                    request.capability.id, "executed=" + request.capability.id,
                    "restart-transfer-provider");
            }};
        };
        transfer_environment.reward = [](
            const Event&, const ActionExecutionResult& execution, const Event&) {
            return execution.verified && execution.action.name == "repo.audit" ? -1.0 :
                   execution.verified && execution.action.name == "repo.inspect" ? 1.0 : 0.0;
        };
        transfer_environment.terminal = [&transfer_world] {
            return transfer_world.executed;
        };

        CognitiveAgentConfig transfer_config;
        transfer_config.goal_id = transfer_goal.id;
        transfer_config.capability_registry = transfer_registry;
        transfer_config.capability_constraints = CapabilityConstraints{
            CapabilityRisk::low, 1.0, 0.5, true};
        transfer_config.authorization.granted_permissions = {"repository.read"};
        transfer_config.authorization.maximum_risk = 0.34;
        transfer_config.authorization.require_reversible = true;

        CognitiveAgent transfer_agent(training_brain, std::move(transfer_environment),
                                      transfer_config);
        const auto transfer_training = transfer_agent.train(1, 1);
        assert(transfer_training.error.empty());
        assert(transfer_training.completed_episodes == 1);
        assert(transfer_training.episodes.front().steps.size() == 1);
        assert(transfer_training.episodes.front().steps.front().execution->action.name ==
               "repo.audit");
        assert(transfer_training.episodes.front().steps.front().reward_measured);
        assert(transfer_training.episodes.front().steps.front().reward == -1.0);
        const auto& transfer_step = transfer_training.episodes.front().steps.front();
        assert(!transfer_step.cognition.context.beliefs.empty());
        assert(!transfer_step.cognition.context.predictions.empty());
        assert(!transfer_step.feedback.empty());
        assert(std::any_of(transfer_step.feedback.begin(), transfer_step.feedback.end(),
                           [](const CognitiveFeedbackResult& feedback) {
                               return feedback.prediction_resolved;
                           }));
        assert(transfer_step.attention_updated);
        assert(transfer_step.action_outcome_updated);
        assert(transfer_step.next_observation.has_value());
        assert(std::get<double>(transfer_step.next_observation->data.at("temperature")) == 35.0);
        assert(!std::get<bool>(transfer_step.next_observation->data.at("fan")));
        assert(training_brain.memory().by_kind("prediction_outcome").size() >= 1);
        const auto learned_audit = training_brain.action_value_estimate(
            "repo.audit", Attributes{{"target", std::string("repository")},
                                     {"mode", std::string("read-only")},
                                     {"temperature", 30.0}, {"fan", true}});
        assert(learned_audit.observations == 1);
        assert(learned_audit.value < 0.0);
    }

    // Restart the whole Brain. The same capability-generated candidate set is
    // now ranked using the persisted negative outcome, so the selected action
    // must change from repo.audit to repo.inspect without environment-supplied
    // candidate actions or a hard-coded task-to-tool mapping.
    {
        Brain restored(transfer_journal);
        const auto learned_audit = restored.action_value_estimate(
            "repo.audit", Attributes{{"target", std::string("repository")},
                                     {"mode", std::string("read-only")}});
        assert(learned_audit.observations == 1);
        assert(learned_audit.value < 0.0);

        CapabilityWorld transfer_world;
        CognitiveEnvironment transfer_environment;
        transfer_environment.reset = [&transfer_world] {
            transfer_world.executed = false;
            transfer_world.executed_id.clear();
            transfer_world.temperature = 30.0;
            transfer_world.fan_on = true;
        };
        transfer_environment.observe = [&transfer_world] {
            return Event{0, 0, "capability-transfer-world", "observation",
                         {{"target", std::string("repository")},
                          {"mode", std::string("read-only")},
                          {"temperature", transfer_world.temperature},
                          {"fan", transfer_world.fan_on}}};
        };
        transfer_environment.capability_input = [](
            const CapabilityDescriptor&, const Event&, const Goal&) {
            return "target=repository";
        };
        transfer_environment.capability_provider = [&transfer_world](
            const CapabilityDescriptor& descriptor) {
            return CapabilityProvider{descriptor.id, [&transfer_world](
                const CapabilityExecutionRequest& request) {
                transfer_world.executed = true;
                transfer_world.executed_id = request.capability.id;
                if (request.capability.id == "repo.audit") {
                    transfer_world.temperature = 35.0;
                    transfer_world.fan_on = false;
                } else {
                    transfer_world.temperature = 25.0;
                    transfer_world.fan_on = true;
                }
                return CapabilityExecutionResult::success(
                    request.capability.id, "executed=" + request.capability.id,
                    "restart-transfer-provider");
            }};
        };
        transfer_environment.reward = [](
            const Event&, const ActionExecutionResult& execution, const Event&) {
            return execution.verified && execution.action.name == "repo.inspect" ? 1.0 : -1.0;
        };
        transfer_environment.terminal = [&transfer_world] {
            return transfer_world.executed;
        };

        CognitiveAgentConfig transfer_config;
        transfer_config.goal_id = transfer_goal.id;
        transfer_config.capability_registry = transfer_registry;
        transfer_config.capability_constraints = CapabilityConstraints{
            CapabilityRisk::low, 1.0, 0.5, true};
        transfer_config.authorization.granted_permissions = {"repository.read"};
        transfer_config.authorization.maximum_risk = 0.34;
        transfer_config.authorization.require_reversible = true;

        CognitiveAgent restored_agent(restored, std::move(transfer_environment),
                                      transfer_config);
        const auto next_decision = restored_agent.step();
        assert(next_decision.cognition.status == CognitiveCycleStatus::completed);
        assert(next_decision.execution.has_value());
        assert(next_decision.execution->verified);
        assert(next_decision.execution->action.name == "repo.inspect");
        assert(next_decision.reward_measured);
        assert(next_decision.reward == 1.0);
        assert(!next_decision.cognition.context.predictions.empty());
        assert(!next_decision.feedback.empty());
        assert(std::any_of(next_decision.feedback.begin(), next_decision.feedback.end(),
                           [](const CognitiveFeedbackResult& feedback) {
                               return feedback.prediction_resolved;
                           }));
        assert(next_decision.attention_updated);
        assert(next_decision.action_outcome_updated);
        assert(next_decision.next_observation.has_value());
        assert(std::get<double>(next_decision.next_observation->data.at("temperature")) == 25.0);
        assert(std::get<bool>(next_decision.next_observation->data.at("fan")));
        assert(restored.self_test().healthy());
    }

    std::filesystem::remove(transfer_journal, ignored);
    ignored.clear();
    std::filesystem::remove(transfer_journal.string() + ".meta", ignored);

    std::filesystem::remove(journal, ignored);
    ignored.clear();
    std::filesystem::remove(journal.string() + ".meta", ignored);
    return 0;
}
