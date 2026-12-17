#include "l1_self_model.hpp"

namespace jarvis::l1 {

SelfModel::SelfModel() {}

void SelfModel::set_current_activity(const std::string& activity_id,
                                      const std::string& description,
                                      const std::string& initiator) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    current_activity_ = CurrentActivity{
        activity_id,
        description,
        0,
        "active",
        initiator
    };
}

void SelfModel::complete_activity() {
    std::lock_guard<std::mutex> lock(state_mutex_);
    if (current_activity_.has_value()) {
        current_activity_->status = "completed";
    }
}

void SelfModel::add_goal(const std::string& goal_id,
                          const std::string& description,
                          double priority,
                          uint64_t deadline_ms) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    if (active_goals_.find(goal_id) == active_goals_.end()) {
        active_goals_[goal_id] = ActiveGoal{
            goal_id,
            description,
            priority,
            deadline_ms,
            {},
            "active",
            0
        };
    }
}

void SelfModel::complete_goal(const std::string& goal_id) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto it = active_goals_.find(goal_id);
    if (it != active_goals_.end()) {
        it->second.status = "completed";
    }
}

void SelfModel::abandon_goal(const std::string& goal_id) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto it = active_goals_.find(goal_id);
    if (it != active_goals_.end()) {
        it->second.status = "abandoned";
    }
}

std::vector<ActiveGoal> SelfModel::active_goals() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    std::vector<ActiveGoal> result;
    for (auto& [ref, goal] : active_goals_) {
        if (goal.status == "active") {
            result.push_back(goal);
        }
    }
    return result;
}

void SelfModel::update_capability_state(const std::string& capability_ref,
                                         HealthState health,
                                         double reliability_estimate,
                                         double reliability_measured,
                                         double workload_pressure) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    if (reliability_estimate >= 0)
        capability_states_[capability_ref].reliability_estimate = reliability_estimate;
    if (reliability_measured >= 0)
        capability_states_[capability_ref].reliability_measured = reliability_measured;
    if (static_cast<int>(health) >= 0)
        capability_states_[capability_ref].health = health;
    if (workload_pressure >= 0)
        capability_states_[capability_ref].workload_pressure = workload_pressure;
}

CapabilityState SelfModel::capability_state(const std::string& capability_ref) const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    auto it = capability_states_.find(capability_ref);
    if (it != capability_states_.end()) {
        return it->second;
    }
    return CapabilityState{
        capability_ref,
        HealthState::HEALTHY,
        0.5, 0.5, 0.0, 0
    };
}

void SelfModel::set_health(HealthState health) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    health_ = health;
}

HealthState SelfModel::health() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return health_;
}

void SelfModel::set_workload_pressure(double pressure) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    workload_pressure_ = pressure;
}

double SelfModel::workload_pressure() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return workload_pressure_;
}

SelfModel::CalibrationReport SelfModel::get_calibration_report() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    CalibrationReport report;
    report.health = health_;
    report.workload_pressure = workload_pressure_;
    report.capability_count = static_cast<int>(capability_states_.size());
    int active_count = 0;
    for (auto& [ref, goal] : active_goals_) {
        if (goal.status == "active") active_count++;
    }
    report.active_goal_count = active_count;
    for (auto& [ref, cs] : capability_states_) {
        report.capability_reliability[ref] = {cs.reliability_estimate, cs.reliability_measured};
    }
    return report;
}

SelfModel::StateSnapshot SelfModel::get_state_snapshot() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    StateSnapshot snapshot;
    if (current_activity_.has_value()) {
        snapshot.current_activity = *current_activity_;
    }
    snapshot.active_goals = active_goals();
    snapshot.capability_states = capability_states_;
    snapshot.health = health_;
    snapshot.workload_pressure = workload_pressure_;
    return snapshot;
}

void SelfModel::restore_from_snapshot(const StateSnapshot& snapshot) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    if (snapshot.current_activity.has_value()) {
        current_activity_ = *snapshot.current_activity;
    }
    active_goals_ = {};
    for (auto& goal : snapshot.active_goals) {
        active_goals_[goal.goal_id] = goal;
    }
    capability_states_ = snapshot.capability_states;
    health_ = snapshot.health;
    workload_pressure_ = snapshot.workload_pressure;
}

}  // namespace jarvis::l1