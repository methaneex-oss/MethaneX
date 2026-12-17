// L8 Goals Implementation
#include "l8_goals.hpp"

namespace jarvis::l8 {

GoalManager::GoalManager() {}

void GoalManager::create_goal(
    const std::string& goal_id,
    const std::string& description,
    double priority,
    uint64_t deadline_ms,
    const std::vector<std::string>& dependencies
) {
    std::lock_guard<std::mutex> lock(mutex_);
    Goal g;
    g.goal_id = goal_id;
    g.description = description;
    g.priority = priority;
    g.deadline_ms = deadline_ms;
    g.dependencies = dependencies;
    g.status = "active";
    g.created_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    goals_[goal_id] = g;
}

void GoalManager::update_status(const std::string& goal_id, const std::string& status) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = goals_.find(goal_id);
    if (it != goals_.end()) {
        it->second.status = status;
        it->second.last_updated_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
}

void GoalManager::update_progress(const std::string& goal_id, double progress) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = goals_.find(goal_id);
    if (it != goals_.end()) {
        it->second.progress = progress;
    }
}

void GoalManager::add_dependency(const std::string& goal_id, const std::string& dependency_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = goals_.find(goal_id);
    if (it != goals_.end()) {
        it->second.dependencies.push_back(dependency_id);
    }
}

void GoalManager::complete_goal(const std::string& goal_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = goals_.find(goal_id);
    if (it != goals_.end()) {
        it->second.status = "completed";
        it->second.progress = 1.0;
        it->second.completed_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
}

void GoalManager::abandon_goal(const std::string& goal_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = goals_.find(goal_id);
    if (it != goals_.end()) {
        it->second.status = "abandoned";
    }
}

std::vector<Goal> GoalManager::active_goals() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Goal> result;
    for (const auto& [id, goal] : goals_) {
        if (goal.status == "active") result.push_back(goal);
    }
    return result;
}

std::vector<Goal> GoalManager::all_goals() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Goal> result;
    for (const auto& [id, goal] : goals_) {
        result.push_back(goal);
    }
    return result;
}

std::optional<Goal> GoalManager::get_goal(const std::string& goal_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = goals_.find(goal_id);
    if (it != goals_.end()) return it->second;
    return std::nullopt;
}

std::vector<Goal> GoalManager::ready_goals() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Goal> result;
    for (const auto& [id, goal] : goals_) {
        if (goal.status == "active" && dependencies_satisfied(goal)) {
            result.push_back(goal);
        }
    }
    return result;
}

bool GoalManager::has_conflict(const std::string& goal_id) const {
    // Check if goal conflicts with any active goal
    return false; // simplified
}

bool GoalManager::dependencies_satisfied(const Goal& goal) const {
    for (const auto& dep : goal.dependencies) {
        auto it = goals_.find(dep);
        if (it == goals_.end() || it->second.status != "completed") {
            return false;
        }
    }
    return true;
}

}  // namespace jarvis::l8