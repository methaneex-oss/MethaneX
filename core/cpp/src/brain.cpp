// Cognitive core: persistent state, reasoning, adaptation, recovery and evolution.
#include "jarvis/core/brain.hpp"
#include "jarvis/core/representation.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <mutex>
#include <limits>
#include <sstream>
#include <utility>
#include <unordered_map>
#include <variant>

namespace jarvis::core {
namespace {
constexpr std::size_t kMaxTrackedObservationSources = 64;
std::uint64_t now_ns() noexcept { return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count()); }
const std::string* string_value(const Attributes& data, const std::string& key) { const auto it = data.find(key); return it == data.end() ? nullptr : std::get_if<std::string>(&it->second); }
double double_value(const Attributes& data, const std::string& key, double fallback = 0.0) { const auto it = data.find(key); if (it == data.end()) return fallback; if (const auto value = std::get_if<double>(&it->second)) return *value; if (const auto value = std::get_if<std::int64_t>(&it->second)) return static_cast<double>(*value); return fallback; }
std::uint64_t integer_value(const Attributes& data, const std::string& key, std::uint64_t fallback = 0) { const auto it = data.find(key); if (it == data.end()) return fallback; if (const auto value = std::get_if<std::int64_t>(&it->second)) return *value < 0 ? fallback : static_cast<std::uint64_t>(*value); if (const auto value = std::get_if<double>(&it->second)) return *value < 0.0 ? fallback : static_cast<std::uint64_t>(*value); return fallback; }
std::string join_ids(const std::vector<std::string>& ids) { std::ostringstream out; for (std::size_t i = 0; i < ids.size(); ++i) { if (i != 0) out << '\x1f'; out << ids[i]; } return out.str(); }
std::vector<std::string> split_ids(const std::string& value) { std::vector<std::string> result; std::size_t start = 0; while (start <= value.size()) { const auto end = value.find('\x1f', start); const auto token = value.substr(start, end == std::string::npos ? std::string::npos : end - start); if (!token.empty()) result.push_back(token); if (end == std::string::npos) break; start = end + 1; } return result; }
GoalStatus goal_status_value(std::int64_t value) { switch (value) { case 0: return GoalStatus::pending; case 1: return GoalStatus::active; case 2: return GoalStatus::completed; case 3: return GoalStatus::abandoned; default: return GoalStatus::pending; } }
}
Brain::Brain(std::filesystem::path journal_path)
    : memory_(256, std::move(journal_path)),
      evolution_controller_(evolution_, evolution_history_) { const auto history = memory_.all(); for (const auto& event : history) replay(event); state_.events_seen = static_cast<std::uint64_t>(history.size()); if (!history.empty()) state_.cycle = history.back().sequence; sync_self_state(); }
void Brain::record_prediction_error(const std::string& key, double error) {
    if (key.empty() || !std::isfinite(error) || error < 0.0 || error > 1.0) return;
    auto& metric = prediction_reliability_[key];
    if (metric.observations == std::numeric_limits<std::uint64_t>::max()) return;
    ++metric.observations;
    const double rate = 1.0 / static_cast<double>(metric.observations);
    metric.mean_error += (error - metric.mean_error) * rate;
    metric.mean_error = std::clamp(metric.mean_error, 0.0, 1.0);
}

void Brain::sync_self_state() { const auto goals = goals_model_.all(); std::vector<GoalState> active_goals; active_goals.reserve(goals.size()); for (const auto& goal : goals) if (goal.status == GoalStatus::active) active_goals.push_back(GoalState{goal.id, goal.priority, true}); self_state_model_.set_goals(std::move(active_goals)); const auto capability_health = self_model_.health(); self_state_model_.set_activity(state_.events_seen == 0 ? "idle" : "cognitive_processing"); self_state_model_.set_workload(std::clamp(std::max(state_.threat, 1.0 - capability_health.overall), 0.0, 1.0)); self_state_model_.set_uncertainty(std::clamp(1.0 - state_.attention, 0.0, 1.0)); self_state_model_.set_health(CognitiveHealth{std::clamp(capability_health.overall * (1.0 - state_.threat * 0.5), 0.0, 1.0), capability_health.overall, std::clamp(1.0 - state_.novelty * 0.1, 0.0, 1.0), capability_health.overall}); for (const auto& capability : self_model_.capabilities()) self_state_model_.set_resource_pressure(capability.name, std::clamp(1.0 - (capability.availability * capability.performance), 0.0, 1.0)); self_state_model_.advance_cycle(state_.events_seen); }
void Brain::replay(const Event& event) {
    state_.cycle = std::max(state_.cycle, event.sequence);
    if (event.kind == "goal_create") { const auto* id = string_value(event.data, "id"); const auto* description = string_value(event.data, "description"); if (id == nullptr || description == nullptr) return; Goal goal{*id, *description, double_value(event.data, "priority"), double_value(event.data, "progress"), integer_value(event.data, "created_cycle"), integer_value(event.data, "deadline_cycle"), goal_status_value(static_cast<std::int64_t>(integer_value(event.data, "status"))), string_value(event.data, "prerequisites") ? split_ids(*string_value(event.data, "prerequisites")) : std::vector<std::string>{}, string_value(event.data, "subgoals") ? split_ids(*string_value(event.data, "subgoals")) : std::vector<std::string>{}}; goals_model_.create(std::move(goal)); return; }
    if (event.kind == "goal_activate") { if (const auto* id = string_value(event.data, "id")) goals_model_.activate(*id); return; }
    if (event.kind == "goal_progress") { if (const auto* id = string_value(event.data, "id")) goals_model_.update_progress(*id, double_value(event.data, "progress")); return; }
    if (event.kind == "goal_complete") { if (const auto* id = string_value(event.data, "id")) goals_model_.complete(*id); return; }
    if (event.kind == "goal_abandon") { if (const auto* id = string_value(event.data, "id")) goals_model_.abandon(*id); return; }
    if (event.kind == "goal_priority") { if (const auto* id = string_value(event.data, "id")) goals_model_.set_priority(*id, double_value(event.data, "priority")); return; }
    if (event.kind == "prediction") {
        const auto* key = string_value(event.data, "key");
        const auto value = event.data.find("value");
        if (key == nullptr || value == event.data.end()) return;
        const auto* stored_learning_key = string_value(event.data, "learning_key");
        const std::string learning_key = stored_learning_key != nullptr && !stored_learning_key->empty()
            ? *stored_learning_key : *key;
        predictions_[*key] = Prediction{
            *key, value->second,
            std::clamp(double_value(event.data, "confidence"), 0.0, 1.0),
            event.sequence, false, 0.0, learning_key};
        return;
    }
    if (event.kind == "prediction_outcome") {
        const auto* key = string_value(event.data, "key");
        if (key == nullptr) return;
        const auto prediction = predictions_.find(*key);
        if (prediction == predictions_.end()) return;
        prediction->second.resolved = true;
        prediction->second.error = std::clamp(double_value(event.data, "error", 1.0), 0.0, 1.0);
        const auto* stored_learning_key = string_value(event.data, "learning_key");
        const std::string learning_key = stored_learning_key != nullptr && !stored_learning_key->empty()
            ? *stored_learning_key
            : (prediction->second.learning_key.empty() ? *key : prediction->second.learning_key);
        record_prediction_error(learning_key, prediction->second.error);
        const auto actual = event.data.find("actual");
        if (actual != event.data.end()) {
            const auto predicted_number = scalar_numeric_value(prediction->second.predicted);
            const auto observed_number = scalar_numeric_value(actual->second);
            if (predicted_number.has_value() && observed_number.has_value() &&
                std::isfinite(*predicted_number) && std::isfinite(*observed_number)) {
                adaptation_.observe(learning_key, *predicted_number, *observed_number);
            }
        }
        const auto fitness = event.data.find("fitness");
        if (fitness != event.data.end()) {
            const double value = double_value(event.data, "fitness");
            if (std::isfinite(value)) evolution_.observe_fitness(learning_key, std::clamp(value, -1.0, 1.0));
        }
        return;
    }
    if (event.kind == "action_outcome") {
        const auto* key = string_value(event.data, "key");
        const auto* action = string_value(event.data, "action");
        const double predicted = double_value(event.data, "predicted");
        const double reward = double_value(event.data, "reward");
        if (key == nullptr || key->empty() || action == nullptr || action->empty() ||
            !std::isfinite(predicted) || !std::isfinite(reward) ||
            reward < -1.0 || reward > 1.0) return;
        adaptation_.observe(*key, predicted, reward);
        Attributes context;
        constexpr const char* prefix = "context.";
        constexpr std::size_t prefix_size = 8;
        for (const auto& [field, value] : event.data) {
            if (field.compare(0, prefix_size, prefix) == 0 && field.size() > prefix_size) {
                context.insert_or_assign(field.substr(prefix_size), value);
            }
        }
        contextual_action_values_.observe(*action, reward, std::move(context));
        return;
    }
    if (event.kind == "evolution_evaluated") {
        const auto* id = string_value(event.data, "experiment_id");
        const auto* key = string_value(event.data, "key");
        const auto outcome_it = event.data.find("outcome");
        const auto* outcome_value = outcome_it == event.data.end()
            ? nullptr : std::get_if<std::int64_t>(&outcome_it->second);
        const auto finite_number = [&](const char* name) {
            const auto it = event.data.find(name);
            if (it == event.data.end()) return false;
            if (const auto* value = std::get_if<double>(&it->second)) return std::isfinite(*value);
            return std::get_if<std::int64_t>(&it->second) != nullptr;
        };
        if (id == nullptr || id->empty() || key == nullptr || key->empty() ||
            outcome_value == nullptr ||
            *outcome_value < static_cast<std::int64_t>(ExperimentOutcome::Pending) ||
            *outcome_value > static_cast<std::int64_t>(ExperimentOutcome::Invalid) ||
            !finite_number("proposal_current") || !finite_number("proposal_value") ||
            !finite_number("expected_gain") || !finite_number("proposal_confidence") ||
            !finite_number("baseline") || !finite_number("candidate") ||
            !finite_number("minimum_improvement") || !finite_number("confidence")) return;
        EvolutionExperiment experiment{
            *id,
            EvolutionProposal{*key, double_value(event.data, "proposal_current"),
                              double_value(event.data, "proposal_value"),
                              double_value(event.data, "expected_gain"),
                              double_value(event.data, "proposal_confidence",
                                           double_value(event.data, "confidence"))},
            double_value(event.data, "baseline"),
            double_value(event.data, "candidate"),
            double_value(event.data, "minimum_improvement"),
            double_value(event.data, "confidence"),
            static_cast<ExperimentOutcome>(*outcome_value),
            true};
        evolution_controller_.record_evaluation(experiment);
        return;
    }
    if (event.kind == "evolution_register") { if (const auto* key = string_value(event.data, "key")) evolution_.register_parameter(*key, double_value(event.data, "initial")); return; }
    if (event.kind == "evolution_fitness") { if (const auto* key = string_value(event.data, "key")) evolution_.observe_fitness(*key, double_value(event.data, "fitness")); return; }
    if (event.kind == "evolution_adopt") {
        const auto* experiment_id = string_value(event.data, "experiment_id");
        const auto* key = string_value(event.data, "key");
        if (key == nullptr) return;
        if (experiment_id == nullptr) {
            // Preserve the distinct legacy online-learning adaptation stream.
            // Proposal-only Brain API events remain fail-closed.
            if (event.source != "learning_loop") return;
            const EvolutionProposal proposal{*key, double_value(event.data, "current"),
                                             double_value(event.data, "proposed"),
                                             double_value(event.data, "expected_gain"),
                                             double_value(event.data, "confidence")};
            if (evolution_.adopt(proposal)) {
                evolution_history_.append(EvolutionHistoryRecord{
                    "learning_loop:" + std::to_string(event.sequence), *key,
                    EvolutionRecordAction::Adopted, ExperimentOutcome::Improved,
                    proposal.current, proposal.proposed, proposal.confidence,
                    0, "legacy_online_learning_replay", {}, proposal.current,
                    proposal.proposed, proposal.expected_gain});
            }
            return;
        }
        const auto outcome_it = event.data.find("outcome");
        const auto* outcome_value = outcome_it == event.data.end()
            ? nullptr : std::get_if<std::int64_t>(&outcome_it->second);
        const auto finite_number = [&](const char* name) {
            const auto it = event.data.find(name);
            if (it == event.data.end()) return false;
            if (const auto* value = std::get_if<double>(&it->second)) return std::isfinite(*value);
            return std::get_if<std::int64_t>(&it->second) != nullptr;
        };
        if (outcome_value == nullptr ||
            *outcome_value < static_cast<std::int64_t>(ExperimentOutcome::Pending) ||
            *outcome_value > static_cast<std::int64_t>(ExperimentOutcome::Invalid) ||
            !finite_number("current") || !finite_number("proposed") ||
            !finite_number("expected_gain") || !finite_number("proposal_confidence") ||
            !finite_number("baseline") || !finite_number("candidate") ||
            !finite_number("minimum_improvement") || !finite_number("confidence")) return;
        EvolutionExperiment experiment{
            *experiment_id,
            EvolutionProposal{*key, double_value(event.data, "current"),
                              double_value(event.data, "proposed"),
                              double_value(event.data, "expected_gain"),
                              double_value(event.data, "proposal_confidence",
                                           double_value(event.data, "confidence"))},
            double_value(event.data, "baseline"),
            double_value(event.data, "candidate"),
            double_value(event.data, "minimum_improvement"),
            double_value(event.data, "confidence"),
            static_cast<ExperimentOutcome>(*outcome_value),
            true};
        evolution_controller_.adopt(experiment);
        return;
    }
    if (event.kind == "evolution_rollback") {
        const auto* key = string_value(event.data, "key");
        if (key == nullptr) return;
        const auto* experiment_id = string_value(event.data, "experiment_id");
        const auto* reason = string_value(event.data, "reason");
        if (experiment_id != nullptr && !experiment_id->empty()) {
            evolution_controller_.rollback(
                *key, *experiment_id, reason != nullptr ? *reason : "replayed",
                double_value(event.data, "observed_delta"));
        } else {
            // Preserve the legacy unbound rollback event path. It is not used
            // for experiment-bound canary rollback.
            if (!evolution_.rollback(*key)) return;
            evolution_history_.append(EvolutionHistoryRecord{
                "replayed", *key, EvolutionRecordAction::RolledBack,
                ExperimentOutcome::Degraded, 0.0,
                double_value(event.data, "observed_delta"), 0.0, 0,
                reason != nullptr ? *reason : "replayed", {}});
        }
        return;
    }
    if (event.kind == "resilience_isolate") { if (const auto* component = string_value(event.data, "component")) resilience_.isolate(*component); return; }
    if (event.kind == "resilience_recover") { if (const auto* component = string_value(event.data, "component")) resilience_.recover(*component, double_value(event.data, "health")); return; }
    if (event.kind == "capability_observe") { if (const auto* name = string_value(event.data, "name")) self_model_.observe_capability(*name, double_value(event.data, "availability"), double_value(event.data, "performance")); return; }
    if (event.kind == "capability_isolate") { if (const auto* name = string_value(event.data, "name")) self_model_.isolate(*name); return; }
    if (event.kind == "capability_restore") { if (const auto* name = string_value(event.data, "name")) self_model_.restore(*name, double_value(event.data, "availability"), double_value(event.data, "performance")); return; }
    if (event.kind == "attention_feedback") {
        const auto observation_sequence = integer_value(event.data, "observation_sequence");
        if (observation_sequence == 0 ||
            observation_sequence != attention_sequence_ ||
            observation_sequence == attention_feedback_sequence_) return;
        const auto* key = string_value(event.data, "key");
        const double reward = double_value(event.data, "reward");
        const double salience = double_value(event.data, "salience");
        const double novelty = double_value(event.data, "novelty");
        const double uncertainty = double_value(event.data, "uncertainty");
        const double urgency = double_value(event.data, "urgency");
        if (key == nullptr || !std::isfinite(reward) || reward < -1.0 || reward > 1.0 ||
            !std::isfinite(salience) || !std::isfinite(novelty) ||
            !std::isfinite(uncertainty) || !std::isfinite(urgency)) return;
        attention_feedback_sequence_ = observation_sequence;
        const AttentionSignal signal{*key, salience, novelty, uncertainty, urgency};
        if (reward > 0.0) {
            attention_model_.reinforce(signal, reward);
            attention_focus_.reinforce(*key, reward);
        } else if (reward < 0.0) {
            attention_model_.suppress(signal, -reward);
            attention_focus_.suppress(*key, -reward);
        }
        return;
    }
    if (event.kind != "observation" && event.kind != "learning") return;
    const double reliability = event.kind == "learning"
        ? std::clamp(double_value(event.data, "reliability", 0.5), 0.0, 1.0)
        : std::clamp(double_value(event.data, "__perception_confidence", 0.7), 0.0, 1.0);
    std::optional<PerceptualRepresentation> perceived_representation;
    std::unordered_map<std::string, double> attribute_confidences;
    if (event.kind == "observation") {
        if (const auto* encoded = string_value(event.data, "__perception_v1")) {
            perceived_representation = RepresentationEngine{}.deserialize(*encoded);
            if (perceived_representation.has_value()) {
                attribute_confidences =
                    RepresentationEngine{}.attribute_confidences(*perceived_representation);
            }
        }
    }
    if (event.kind == "learning") for (const auto& [key, value] : event.data) if (key != "reliability") { knowledge_.assimilate(Evidence{event.source, key, value, reliability}); break; }
    std::vector<Belief> before; before.reserve(beliefs_.size()); for (const auto& [_, belief] : beliefs_) before.push_back(belief);
    for (const auto& [key, value] : event.data) {
        if ((event.kind == "learning" && key == "reliability") ||
            key == "__perception_v1" || key == "__perception_confidence") continue;
        double field_reliability = reliability;
        if (const auto confidence = attribute_confidences.find(key);
            confidence != attribute_confidences.end()) {
            field_reliability = std::min(
                reliability, std::clamp(confidence->second, 0.0, 1.0));
        }
        const auto it = beliefs_.find(key);
        if (it == beliefs_.end()) beliefs_.emplace(
            key, Belief{key, value, field_reliability, 1, event.sequence});
        else {
            const bool same = it->second.value == value;
            it->second.value = value;
            it->second.confidence = same
                ? std::min(0.999, it->second.confidence +
                    (1.0 - it->second.confidence) * field_reliability)
                : std::max(0.05, it->second.confidence * (1.0 - field_reliability));
            ++it->second.observations;
            it->second.updated_sequence = event.sequence;
        }
        world_.observe(Fact{event.source, key, value, field_reliability, 1});
    }
    const auto* subject = string_value(event.data, "subject");
    const auto* predicate = string_value(event.data, "predicate");
    const auto* object = string_value(event.data, "object");
    if (subject != nullptr && predicate != nullptr && object != nullptr)
        world_.relate(Relation{*subject, *predicate, *object, reliability, event.sequence, false});
    if (perceived_representation.has_value()) {
        for (const auto& relation : perceived_representation->relations) {
            world_.relate(Relation{relation.subject_id, relation.predicate,
                relation.object_id, relation.confidence, event.sequence, false});
        }
    }
    std::vector<Belief> after;
    after.reserve(beliefs_.size());
    for (const auto& [_, belief] : beliefs_) after.push_back(belief);
    // Learning events add evidence to knowledge; they are not physical state
    // transitions. For observations, only facts present in this observation
    // may participate in a transition. Persistent but unobserved beliefs are
    // background knowledge, not simultaneous effects of the current sensor.
    if (event.kind == "observation") {
        std::vector<Belief> observed_before;
        std::vector<Belief> observed_after;
        for (const auto& belief : before) {
            if (event.data.contains(belief.key) &&
                belief.key != "__perception_v1" &&
                belief.key != "__perception_confidence") {
                observed_before.push_back(belief);
            }
        }
        for (const auto& belief : after) {
            if (event.data.contains(belief.key) &&
                belief.key != "__perception_v1" &&
                belief.key != "__perception_confidence") {
                observed_after.push_back(belief);
            }
        }
        causal_.observe_transition(observed_before, observed_after);
        association_.observe(observed_before, observed_after, event.sequence);
    }
    if (event.kind == "observation") {
        Event cognitive_event = event;
        cognitive_event.data.erase("__perception_v1");
        cognitive_event.data.erase("__perception_confidence");
        std::vector<Event> previous;
        const auto previous_observation = last_observations_by_source_.find(event.source);
        if (previous_observation != last_observations_by_source_.end()) {
            previous.push_back(previous_observation->second);
        }
        const double novelty = compute_novelty(cognitive_event, previous);
        double strongest = 0.0;
        for (const auto& [_, belief] : beliefs_)
            strongest = std::max(strongest, belief.confidence);
        attention_state_ = attention_model_.score(cognitive_event, novelty, strongest);
        bool has_feature_signal = false;
        // Maintain attention over semantic features, not only over the event
        // kind. Each feature receives its own novelty and belief-uncertainty
        // signal so later recall can prioritize what mattered in this context.
        for (const auto& [key, value] : cognitive_event.data) {
            if (key == "__perception_v1" || key == "__perception_confidence") continue;
            Event feature_event = cognitive_event;
            feature_event.kind = key;
            feature_event.data.clear();
            feature_event.data.emplace(key, value);
            const double feature_novelty = compute_novelty(feature_event, previous);
            const auto belief = beliefs_.find(key);
            const double feature_confidence = belief == beliefs_.end()
                ? 0.0 : belief->second.confidence;
            const auto feature_signal = attention_model_.score(
                feature_event, feature_novelty, feature_confidence);
            attention_focus_.ingest(feature_signal, event.sequence);
            if (!has_feature_signal ||
                feature_signal.salience > attention_state_.salience ||
                (feature_signal.salience == attention_state_.salience &&
                 feature_signal.key < attention_state_.key)) {
                attention_state_ = feature_signal;
                has_feature_signal = true;
            }
        }
        attention_sequence_ = event.sequence;
        attention_feedback_sequence_ = 0;
        threat_state_ = threat_model_.assess(cognitive_event);
        state_.novelty = novelty;
        state_.attention = attention_state_.salience;
        state_.threat = threat_state_.score;
        const auto health = cognitive_event.data.find("health");
        if (health != cognitive_event.data.end())
            resilience_.observe(event.source,
                std::clamp(double_value(cognitive_event.data, "health", 1.0), 0.0, 1.0));
        if (!last_observations_by_source_.contains(event.source) &&
            last_observations_by_source_.size() >= kMaxTrackedObservationSources) {
            const auto oldest = std::min_element(
                last_observations_by_source_.begin(),
                last_observations_by_source_.end(),
                [](const auto& a, const auto& b) {
                    return a.second.sequence < b.second.sequence;
                });
            if (oldest != last_observations_by_source_.end()) {
                last_observations_by_source_.erase(oldest);
            }
        }
        last_observations_by_source_.insert_or_assign(event.source, event);
    }
}
Observation Brain::observe(Event event) {
    std::unique_lock lock(mutex_);
    event.timestamp_ns = event.timestamp_ns == 0 ? now_ns() : event.timestamp_ns;
    std::vector<Event> previous;
    const auto previous_observation = last_observations_by_source_.find(event.source);
    if (previous_observation != last_observations_by_source_.end()) {
        previous.push_back(previous_observation->second);
    }
    const double novelty = compute_novelty(event, previous);
    event.sequence = memory_.append(event);
    if (event.sequence == 0) return Observation{};
    ++state_.events_seen;
    state_.cycle = event.sequence;
    replay(event);
    state_.novelty = novelty;
    sync_self_state();
    return Observation{std::move(event), novelty};
}
bool Brain::feedback_attention(std::uint64_t observation_sequence, double reward) {
    std::unique_lock lock(mutex_);
    if (observation_sequence == 0 || observation_sequence != attention_sequence_ ||
        attention_feedback_sequence_ == observation_sequence ||
        observation_sequence > static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) ||
        !std::isfinite(reward) || reward < -1.0 || reward > 1.0 ||
        !std::isfinite(attention_state_.salience) ||
        !std::isfinite(attention_state_.novelty) ||
        !std::isfinite(attention_state_.uncertainty) ||
        !std::isfinite(attention_state_.urgency)) return false;

    Event feedback{0, now_ns(), "brain", "attention_feedback",
                   {{"observation_sequence", static_cast<std::int64_t>(observation_sequence)},
                    {"key", attention_state_.key}, {"reward", reward},
                    {"salience", attention_state_.salience},
                    {"novelty", attention_state_.novelty},
                    {"uncertainty", attention_state_.uncertainty},
                    {"urgency", attention_state_.urgency}}};
    feedback.sequence = memory_.append(feedback);
    if (feedback.sequence == 0) return false;
    ++state_.events_seen;
    state_.cycle = feedback.sequence;
    replay(feedback);
    sync_self_state();
    return true;
}

bool Brain::record_action_outcome(const std::string& action, double reward) {
    return record_action_outcome(action, reward, Attributes{});
}

bool Brain::record_action_outcome(const std::string& action, double reward,
                                  const Attributes& context) {
    std::unique_lock lock(mutex_);
    if (action.empty() || !std::isfinite(reward) || reward < -1.0 || reward > 1.0) return false;
    const std::string key = "action_reward:" + action;
    const auto* metric = adaptation_.metric(key);
    const double predicted = metric != nullptr && metric->observations != 0
        ? metric->estimate : 0.0;
    Attributes data{{"key", key}, {"action", action},
                    {"predicted", predicted}, {"reward", reward}};
    for (const auto& [feature, value] : context) {
        if (feature.empty()) continue;
        data.insert_or_assign("context." + feature, value);
    }
    Event outcome{0, now_ns(), "brain", "action_outcome", std::move(data)};
    outcome.sequence = memory_.append(outcome);
    if (outcome.sequence == 0) return false;
    ++state_.events_seen;
    state_.cycle = outcome.sequence;
    replay(outcome);
    sync_self_state();
    return true;
}

double Brain::action_outcome_bias(const std::string& action) const noexcept {
    if (action.empty()) return 0.0;
    std::shared_lock lock(mutex_);
    const auto* metric = adaptation_.metric("action_reward:" + action);
    if (metric == nullptr || metric->observations == 0 || !std::isfinite(metric->estimate)) {
        return 0.0;
    }
    return std::clamp(metric->estimate, -1.0, 1.0);
}

double Brain::action_outcome_bias(const std::string& action,
                                  const Attributes& context) const noexcept {
    return action_value_estimate(action, context).value;
}

ContextualActionValueEstimate Brain::action_value_estimate(
    const std::string& action, const Attributes& context) const noexcept {
    std::shared_lock lock(mutex_);
    const auto* metric = adaptation_.metric("action_reward:" + action);
    const double prior = metric != nullptr && metric->observations != 0 &&
                         std::isfinite(metric->estimate)
        ? std::clamp(metric->estimate, -1.0, 1.0) : 0.0;
    return contextual_action_values_.estimate(action, context, prior);
}

AttentionPolicy Brain::attention_policy() const {
    std::shared_lock lock(mutex_);
    return attention_model_.policy();
}

double Brain::learn(const Evidence& evidence) { std::unique_lock lock(mutex_); if (evidence.key.empty()) return 0.0; const double reliability = std::clamp(evidence.reliability, 0.0, 1.0); Event event{0, now_ns(), evidence.source, "learning", {{evidence.key, evidence.value}, {"reliability", reliability}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return 0.0; ++state_.events_seen; state_.cycle = event.sequence; replay(event); sync_self_state(); if (const auto* metric = knowledge_.source_metric(evidence.source)) return metric->reliability; return reliability; }
std::optional<PerceptualRepresentation> Brain::latest_perception() const {
    const auto observations = memory_.by_kind("observation");
    RepresentationEngine codec;
    for (auto event = observations.rbegin(); event != observations.rend(); ++event) {
        const auto encoded_it = event->data.find("__perception_v1");
        if (encoded_it == event->data.end()) continue;
        const auto* encoded = std::get_if<std::string>(&encoded_it->second);
        if (encoded == nullptr) return std::nullopt;
        auto representation = codec.deserialize(*encoded);
        if (!representation.has_value()) return std::nullopt;
        Event raw = codec.cognitive_view(*event);
        for (auto field = raw.data.begin(); field != raw.data.end();) {
            if (field->first.rfind("percept.node.", 0) == 0) {
                field = raw.data.erase(field);
            } else {
                ++field;
            }
        }
        const auto reconstructed = codec.materialize(std::move(raw), *representation);
        if (!reconstructed.has_value() ||
            reconstructed->persisted_event.data != event->data) return std::nullopt;
        return representation;
    }
    return std::nullopt;
}

std::vector<Belief> Brain::beliefs() const { std::shared_lock lock(mutex_); std::vector<Belief> result; result.reserve(beliefs_.size()); for (const auto& [_, belief] : beliefs_) result.push_back(belief); return result; }
Prediction Brain::predict(std::string key, Scalar value, double confidence) {
    return predict(std::move(key), std::move(value), confidence, {});
}

Prediction Brain::predict(std::string key, Scalar value, double confidence, std::string learning_key) {
    std::unique_lock lock(mutex_);
    if (key.empty()) return Prediction{};
    if (learning_key.empty()) learning_key = key;
    Prediction prediction{
        std::move(key), std::move(value), std::clamp(confidence, 0.0, 1.0),
        state_.cycle, false, 0.0, std::move(learning_key)};
    Event event{0, now_ns(), "brain", "prediction",
                {{"key", prediction.key}, {"learning_key", prediction.learning_key},
                 {"value", prediction.predicted}, {"confidence", prediction.confidence}}};
    event.sequence = memory_.append(event);
    if (event.sequence == 0) return Prediction{};
    prediction.created_sequence = event.sequence;
    predictions_[prediction.key] = prediction;
    ++state_.events_seen;
    state_.cycle = event.sequence;
    sync_self_state();
    return prediction;
}
bool Brain::resolve_prediction(const std::string& key, const Scalar& actual) {
    std::unique_lock lock(mutex_);
    const auto it = predictions_.find(key);
    if (it == predictions_.end() || it->second.resolved) return false;
    const auto predicted_number = scalar_numeric_value(it->second.predicted);
    const auto observed_number = scalar_numeric_value(actual);
    double error = scalar_equivalent(it->second.predicted, actual) ? 0.0 : 1.0;
    if (predicted_number.has_value() && observed_number.has_value()) {
        if (!std::isfinite(*predicted_number) || !std::isfinite(*observed_number)) return false;
        error = normalized_prediction_error(*predicted_number, *observed_number);
    }
    const std::string& learning_key = it->second.learning_key.empty()
        ? key : it->second.learning_key;
    Event event{0, now_ns(), "brain", "prediction_outcome",
                {{"key", key}, {"learning_key", learning_key},
                 {"actual", actual}, {"error", error}}};
    event.sequence = memory_.append(event);
    if (event.sequence == 0) return false;
    it->second.resolved = true;
    it->second.error = error;
    record_prediction_error(learning_key, error);
    if (predicted_number.has_value() && observed_number.has_value()) {
        adaptation_.observe(learning_key, *predicted_number, *observed_number);
    }
    ++state_.events_seen;
    state_.cycle = event.sequence;
    sync_self_state();
    return error == 0.0;
}
const KnowledgeMetric* Brain::knowledge_source(const std::string& source) const noexcept { std::shared_lock lock(mutex_); return knowledge_.source_metric(source); }
const AdaptiveMetric* Brain::learning_metric(const std::string& key) const noexcept { std::shared_lock lock(mutex_); return adaptation_.metric(key); }
double Brain::learning_confidence(const std::string& key) const noexcept { std::shared_lock lock(mutex_); return std::clamp(adaptation_.confidence(key), 0.0, 1.0); }
double Brain::prediction_reliability(const std::string& key) const noexcept {
    std::shared_lock lock(mutex_);
    const auto metric = prediction_reliability_.find(key);
    if (metric == prediction_reliability_.end() || metric->second.observations == 0) return 1.0;
    return std::clamp(1.0 - metric->second.mean_error, 0.0, 1.0);
}
std::vector<std::pair<std::string, Scalar>> Brain::simulate(const std::vector<Belief>& assumptions) const { std::shared_lock lock(mutex_); return causal_.predict(assumptions); }
SimulationResult Brain::simulate(const std::vector<Belief>& assumptions, std::size_t horizon) const { std::shared_lock lock(mutex_); return causal_.simulate(assumptions, horizon); }
std::vector<Association> Brain::associations() const { std::shared_lock lock(mutex_); return association_.all(); }
std::vector<Association> Brain::associated_with(const std::string& key, double minimum_strength) const { std::shared_lock lock(mutex_); return association_.related(key, minimum_strength); }
std::vector<CausalLink> Brain::causal_links() const { std::shared_lock lock(mutex_); return causal_.links(); }
std::vector<Decision> Brain::choose(const std::vector<CandidateAction>& actions) const { std::shared_lock lock(mutex_); const auto self = self_state_model_.snapshot(); const auto eligible = goals_model_.eligible(state_.cycle); const auto selected_intent = intent_model_.select(eligible, threat_state_.score, self.uncertainty, state_.cycle); const auto strategy = strategy_model_.formulate(selected_intent, attention_state_, threat_state_.score, self.uncertainty); const auto plan = planner_.build(actions, 1, strategy.planning); DecisionContext context; context.goal_priority = strategy.planning.goal_priority; context.goal_progress = strategy.planning.goal_progress; context.plan_expected_value = plan.expected_value; context.plan_risk = plan.risk; context.resource_budget = strategy.planning.resource_budget; context.uncertainty = strategy.planning.uncertainty; context.threat = strategy.planning.threat; context.deadline_pressure = strategy.planning.deadline_pressure; return decision_.decide(actions, context); }
std::vector<CapabilityCandidate> Brain::evaluate_capabilities(
    const std::vector<CapabilityDescriptor>& capabilities, CapabilityConstraints constraints) const {
    std::shared_lock lock(mutex_);
    return CapabilityEvaluator{}.evaluate(capabilities, constraints);
}

CapabilityExecutionResult Brain::execute_capability(
    const CapabilityDescriptor& capability, std::string input,
    std::vector<std::string> granted_permissions, double maximum_risk,
    CapabilityProvider provider) {
    if (provider.capability_id.empty() || !provider.execute) {
        return {CapabilityExecutionStatus::rejected, capability.id, {}, {},
                "capability_provider_required"};
    }
    if (provider.capability_id != capability.id) {
        return {CapabilityExecutionStatus::rejected, capability.id, {}, {},
                "capability_provider_mismatch"};
    }

    // Execution evidence is an audit trail, not learning feedback. It must
    // remain present in disposable evaluation journals even when reinforcement
    // is disabled for held-out outcomes.
    std::uint64_t intent_sequence = 0;
    {
        std::unique_lock lock(mutex_);
        Event intent{0, now_ns(), "capability_executor", "capability_execution_started",
                     {{"capability_id", capability.id},
                      {"provider", provider.capability_id}}};
        intent.sequence = memory_.append(intent);
        if (intent.sequence == 0) {
            return {CapabilityExecutionStatus::failed, capability.id, {}, provider.capability_id,
                    "capability_execution_intent_persistence_failed"};
        }
        intent_sequence = intent.sequence;
        ++state_.events_seen;
        state_.cycle = intent.sequence;
        sync_self_state();
    }

    CapabilityExecutionBoundary boundary;
    if (!boundary.register_provider(std::move(provider))) {
        return {CapabilityExecutionStatus::rejected, capability.id, {},
                "capability_provider_registration_failed"};
    }

    const auto result = boundary.execute(
        CapabilityExecutionRequest{capability, std::move(input),
                                   std::move(granted_permissions), maximum_risk});
    if (!capability.id.empty()) {
        const double reliability =
            result.status == CapabilityExecutionStatus::succeeded ? 1.0 :
            result.status == CapabilityExecutionStatus::unavailable ? 0.25 : 0.0;
        std::unique_lock lock(mutex_);
        Event event{0, now_ns(), result.provider.empty() ? "capability_executor" : result.provider,
                    "capability_execution",
                    {{"capability_id", capability.id},
                     {"status", static_cast<std::int64_t>(result.status)},
                     {"provider", result.provider},
                     {"intent_sequence", static_cast<std::int64_t>(intent_sequence)},
                     {"reason", result.reason},
                     {"output", result.output},
                     {"reliability", reliability}}};
        event.sequence = memory_.append(event);
        if (event.sequence == 0) {
            // The durable started event remains as evidence that an external
            // operation may have run; never pass unjournaled success to learning.
            return {CapabilityExecutionStatus::failed, capability.id, {}, result.provider,
                    "capability_execution_journal_persistence_failed"};
        }
        ++state_.events_seen;
        state_.cycle = event.sequence;
        sync_self_state();
    }
    return result;
}
Plan Brain::plan(const std::vector<CandidateAction>& actions, std::size_t horizon) const { std::shared_lock lock(mutex_); return planner_.build(actions, horizon); }
Plan Brain::plan(const std::vector<CandidateAction>& actions, std::size_t horizon, const PlanningContext& context) const { std::shared_lock lock(mutex_); return planner_.build(actions, horizon, context); }
Reflection Brain::reflect() const { std::shared_lock lock(mutex_); std::vector<Belief> beliefs; beliefs.reserve(beliefs_.size()); for (const auto& [_, belief] : beliefs_) beliefs.push_back(belief); std::vector<Prediction> predictions; predictions.reserve(predictions_.size()); for (const auto& [_, prediction] : predictions_) predictions.push_back(prediction); return reflection_model_.evaluate(beliefs, predictions); }
AttentionSignal Brain::attention() const { std::shared_lock lock(mutex_); return attention_state_; }
std::vector<AttentionContext> Brain::attention_focus(std::size_t limit) const {
    std::shared_lock lock(mutex_);
    return attention_focus_.focus(limit);
}
ThreatAssessment Brain::threat() const { std::shared_lock lock(mutex_); return threat_state_; }
std::vector<RecoveryPlan> Brain::recovery_options() const { std::shared_lock lock(mutex_); return resilience_.required_recovery(); }
bool Brain::create_goal(Goal goal) { std::unique_lock lock(mutex_); if (goal.id.empty() || goal.description.empty()) return false; goal.priority = std::clamp(goal.priority, 0.0, 1.0); goal.progress = std::clamp(goal.progress, 0.0, 1.0); const std::uint64_t created_cycle = state_.cycle + 1; goal.created_cycle = created_cycle; Event event{0, now_ns(), "brain", "goal_create", {{"id", goal.id}, {"description", goal.description}, {"priority", goal.priority}, {"progress", goal.progress}, {"created_cycle", static_cast<std::int64_t>(goal.created_cycle)}, {"deadline_cycle", static_cast<std::int64_t>(goal.deadline_cycle)}, {"status", static_cast<std::int64_t>(goal.status)}, {"prerequisites", join_ids(goal.prerequisites)}, {"subgoals", join_ids(goal.subgoals)}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; goal.created_cycle = event.sequence; if (!goals_model_.create(std::move(goal))) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::activate_goal(const std::string& id) { std::unique_lock lock(mutex_); if (!goals_model_.activate(id)) return false; Event event{0, now_ns(), "brain", "goal_activate", {{"id", id}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::update_goal_progress(const std::string& id, double progress) { std::unique_lock lock(mutex_); const double bounded = std::clamp(progress, 0.0, 1.0); if (!goals_model_.update_progress(id, bounded)) return false; Event event{0, now_ns(), "brain", "goal_progress", {{"id", id}, {"progress", bounded}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::complete_goal(const std::string& id) { std::unique_lock lock(mutex_); if (!goals_model_.complete(id)) return false; Event event{0, now_ns(), "brain", "goal_complete", {{"id", id}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::abandon_goal(const std::string& id) { std::unique_lock lock(mutex_); if (!goals_model_.abandon(id)) return false; Event event{0, now_ns(), "brain", "goal_abandon", {{"id", id}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::set_goal_priority(const std::string& id, double priority) { std::unique_lock lock(mutex_); const double bounded = std::clamp(priority, 0.0, 1.0); if (!goals_model_.set_priority(id, bounded)) return false; Event event{0, now_ns(), "brain", "goal_priority", {{"id", id}, {"priority", bounded}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
const Goal* Brain::goal(const std::string& id) const noexcept { std::shared_lock lock(mutex_); return goals_model_.get(id); }
std::vector<Goal> Brain::goals() const { std::shared_lock lock(mutex_); return goals_model_.all(); }
std::vector<Goal> Brain::eligible_goals() const { std::shared_lock lock(mutex_); return goals_model_.eligible(state_.cycle); }
void Brain::observe_capability(std::string name, double availability, double performance) { std::unique_lock lock(mutex_); if (name.empty()) return; const double bounded_availability = std::clamp(availability, 0.0, 1.0); const double bounded_performance = std::clamp(performance, 0.0, 1.0); Event event{0, now_ns(), "brain", "capability_observe", {{"name", name}, {"availability", bounded_availability}, {"performance", bounded_performance}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return; self_model_.observe_capability(name, bounded_availability, bounded_performance); ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); }
bool Brain::isolate_capability(const std::string& name) { std::unique_lock lock(mutex_); if (name.empty() || !self_model_.isolate(name)) return false; Event event{0, now_ns(), "brain", "capability_isolate", {{"name", name}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::restore_capability(const std::string& name, double availability, double performance) { std::unique_lock lock(mutex_); const double bounded_availability = std::clamp(availability, 0.0, 1.0); const double bounded_performance = std::clamp(performance, 0.0, 1.0); if (name.empty() || !self_model_.restore(name, bounded_availability, bounded_performance)) return false; Event event{0, now_ns(), "brain", "capability_restore", {{"name", name}, {"availability", bounded_availability}, {"performance", bounded_performance}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::isolate(const std::string& component) { std::unique_lock lock(mutex_); if (component.empty() || !resilience_.isolate(component)) return false; Event event{0, now_ns(), "brain", "resilience_isolate", {{"component", component}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::recover(const std::string& component, double restored_health) { std::unique_lock lock(mutex_); const double health = std::clamp(restored_health, 0.0, 1.0); if (component.empty() || !resilience_.recover(component, health)) return false; Event event{0, now_ns(), "brain", "resilience_recover", {{"component", component}, {"health", health}}}; event.sequence = memory_.append(event); if (event.sequence == 0) { resilience_.isolate(component); return false; } ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
void Brain::register_evolution_parameter(std::string key, double initial) { std::unique_lock lock(mutex_); if (key.empty()) return; Event event{0, now_ns(), "brain", "evolution_register", {{"key", key}, {"initial", initial}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return; evolution_.register_parameter(key, initial); ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); }
void Brain::observe_evolution_fitness(const std::string& key, double fitness) { std::unique_lock lock(mutex_); if (key.empty()) return; Event event{0, now_ns(), "brain", "evolution_fitness", {{"key", key}, {"fitness", fitness}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return; evolution_.observe_fitness(key, fitness); ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); }
std::vector<EvolutionProposal> Brain::evolution_options() const { std::shared_lock lock(mutex_); return evolution_.propose(); }
bool Brain::adopt_evolution(const EvolutionProposal& proposal) {
    (void)proposal;
    // A proposal alone is not evidence of candidate execution or evaluation.
    // Use the experiment-bound adoption path instead.
    return false;
}
bool Brain::rollback_evolution(const std::string& key) { std::unique_lock lock(mutex_); if (key.empty() || !evolution_.rollback(key)) return false; Event event{0, now_ns(), "brain", "evolution_rollback", {{"key", key}}}; event.sequence = memory_.append(event); if (event.sequence == 0) return false; ++state_.events_seen; state_.cycle = event.sequence; sync_self_state(); return true; }
bool Brain::adopt_evolution_experiment(EvolutionExperiment& experiment) {
    std::unique_lock lock(mutex_);
    const auto existing = evolution_history_.for_experiment(experiment.id);
    if (existing.empty()) {
        if (experiment.id.empty() || experiment.proposal.key.empty() || !experiment.candidate_executed ||
            experiment.outcome == ExperimentOutcome::Pending || experiment.outcome == ExperimentOutcome::Invalid ||
            !std::isfinite(experiment.baseline_fitness) || !std::isfinite(experiment.candidate_fitness) ||
            !std::isfinite(experiment.confidence) || experiment.confidence < 0.0 || experiment.confidence > 1.0 ||
            !std::isfinite(experiment.proposal.current) || !std::isfinite(experiment.proposal.proposed) ||
            !std::isfinite(experiment.proposal.expected_gain)) return false;
        EvolutionExperiment verified = experiment;
        if (EvolutionExperimentEngine::evaluate(verified) != experiment.outcome) return false;
        Event evaluation{0, now_ns(), "brain", "evolution_evaluated",
                         {{"experiment_id", experiment.id}, {"key", experiment.proposal.key},
                          {"outcome", static_cast<std::int64_t>(experiment.outcome)},
                          {"baseline", experiment.baseline_fitness}, {"candidate", experiment.candidate_fitness},
                          {"confidence", experiment.confidence},
                          {"proposal_current", experiment.proposal.current},
                          {"proposal_value", experiment.proposal.proposed},
                          {"expected_gain", experiment.proposal.expected_gain},
                          {"minimum_improvement", experiment.minimum_improvement},
                          {"proposal_confidence", experiment.proposal.confidence}}};
        evaluation.sequence = memory_.append(evaluation);
        if (evaluation.sequence == 0) return false;
        ++state_.events_seen;
        state_.cycle = evaluation.sequence;
        if (!evolution_controller_.record_evaluation(experiment)) return false;
    } else if (!evolution_controller_.record_evaluation(experiment)) {
        return false;
    }

    if (!evolution_controller_.adopt(experiment)) return false;
    Event event{0, now_ns(), "brain", "evolution_adopt",
                {{"experiment_id", experiment.id}, {"key", experiment.proposal.key},
                 {"current", experiment.proposal.current}, {"proposed", experiment.proposal.proposed},
                 {"expected_gain", experiment.proposal.expected_gain},
                 {"baseline", experiment.baseline_fitness}, {"candidate", experiment.candidate_fitness},
                 {"confidence", experiment.confidence},
                 {"outcome", static_cast<std::int64_t>(experiment.outcome)},
                 {"minimum_improvement", experiment.minimum_improvement},
                 {"proposal_confidence", experiment.proposal.confidence}}};
    event.sequence = memory_.append(event);
    if (event.sequence == 0) {
        evolution_controller_.rollback(experiment.proposal.key, experiment.id,
                                        "brain_adoption_event_persistence_failed");
        return false;
    }
    ++state_.events_seen;
    state_.cycle = event.sequence;
    sync_self_state();
    return true;
}
CanaryDecision Brain::observe_evolution_canary(const std::string& parameter_key,
                                               const std::string& experiment_id,
                                               CanaryObservation observation) {
    std::unique_lock lock(mutex_);
    const auto decision = evolution_controller_.observe_canary(parameter_key, experiment_id, observation);
    if (decision.rollback) {
        Event event{0, now_ns(), "brain", "evolution_rollback",
                    {{"key", parameter_key}, {"experiment_id", experiment_id},
                     {"reason", decision.reason}, {"observed_delta", decision.mean_delta}}};
        event.sequence = memory_.append(event);
        if (event.sequence != 0) {
            ++state_.events_seen;
            state_.cycle = event.sequence;
            sync_self_state();
        }
    }
    return decision;
}
std::vector<EvolutionHistoryRecord> Brain::evolution_history() const {
    std::shared_lock lock(mutex_);
    return evolution_history_.records();
}

BrainSnapshot Brain::snapshot() const { std::shared_lock lock(mutex_); BrainSnapshot snapshot; snapshot.state = state_; snapshot.self_state = self_state_model_.snapshot(); for (const auto& [_, belief] : beliefs_) snapshot.beliefs.push_back(belief); for (const auto& [_, prediction] : predictions_) snapshot.predictions.push_back(prediction); snapshot.causal_links = causal_.links(); snapshot.goals = goals_model_.all(); return snapshot; }
BrainState Brain::state() const { std::shared_lock lock(mutex_); return state_; }
bool Brain::append_goal_event(const Event& event) { Event persisted = event; persisted.timestamp_ns = persisted.timestamp_ns == 0 ? now_ns() : persisted.timestamp_ns; persisted.sequence = memory_.append(persisted); if (persisted.sequence == 0) return false; ++state_.events_seen; state_.cycle = persisted.sequence; sync_self_state(); return true; }
}
