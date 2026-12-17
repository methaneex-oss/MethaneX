// L9 Planning Implementation
#include "l9_planning.hpp"

namespace jarvis::l9 {

PlanningEngine::PlanningEngine() {}

void PlanningEngine::create_plan(const std::string& plan_id, const std::string& objective_ref) {
    std::lock_guard<std::mutex> lock(mutex_);
    Plan p;
    p.plan_id = plan_id;
    p.objective_ref = objective_ref;
    p.status = "planned";
    p.created_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    plans_[plan_id] = p;
}

void PlanningEngine::add_step(const std::string& plan_id, const PlanStep& step) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = plans_.find(plan_id);
    if (it != plans_.end()) {
        it->second.steps.push_back(step);
    }
}

std::string PlanningEngine::next_step(const std::string& plan_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = plans_.find(plan_id);
    if (it == plans_.end()) return "";

    for (auto& step : it->second.steps) {
        if (!step.completed && step_ready(it->second, step)) {
            return step.step_id;
        }
    }
    return "";
}

void PlanningEngine::mark_step_complete(const std::string& plan_id, const std::string& step_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = plans_.find(plan_id);
    if (it != plans_.end()) {
        for (auto& step : it->second.steps) {
            if (step.step_id == step_id) {
                step.completed = true;
            }
        }
    }
}

void PlanningEngine::replan(const std::string& plan_id, const std::string& reason) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = plans_.find(plan_id);
    if (it != plans_.end()) {
        it->second.version++;
        it->second.status = "replanning";
    }
}

std::optional<Plan> PlanningEngine::get_plan(const std::string& plan_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = plans_.find(plan_id);
    if (it != plans_.end()) return it->second;
    return std::nullopt;
}

std::vector<Plan> PlanningEngine::all_plans() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Plan> result;
    for (const auto& [id, plan] : plans_) {
        result.push_back(plan);
    }
    return result;
}

bool PlanningEngine::step_ready(const Plan& plan, const PlanStep& step) const {
    for (const auto& dep : step.dependencies) {
        bool dep_done = false;
        for (const auto& s : plan.steps) {
            if (s.step_id == dep && s.completed) {
                dep_done = true;
                break;
            }
        }
        if (!dep_done) return false;
    }
    return true;
}

}  // namespace jarvis::l9