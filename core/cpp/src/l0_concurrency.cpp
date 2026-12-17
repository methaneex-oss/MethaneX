#include "l0_concurrency.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace jarvis::l0 {

EvolutionScheduler::EvolutionScheduler(const std::string& canary_config_path)
    : canary_config_path_(canary_config_path) {
    // Load canary configuration from file
}

std::string EvolutionScheduler::schedule_experiment(const Experiment& exp) {
    std::lock_guard<std::mutex> lock(scheduler_mutex_);
    Experiment new_exp = exp;
    new_exp.start_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    new_exp.status = "scheduled";
    new_exp.experiment_id = "evol-" + std::to_string(new_exp.start_time_ms);
    scheduled_experiments_.push_back(new_exp);
    return new_exp.experiment_id;
}

void EvolutionScheduler::run_pending_experiments() {
    std::lock_guard<std::mutex> lock(scheduler_mutex_);
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    for (auto& exp : scheduled_experiments_) {
        if (exp.status == "scheduled" && now >= exp.start_time_ms) {
            exp.status = "running";
            // Execute experiment in sandbox
            // On completion: compare results, adopt/reject, monitor, rollback if needed
            exp.status = "completed";
        }
    }
}

void EvolutionScheduler::check_canary_health() {
    // CanaryController handles detailed checks
    // This checks for overall subsystem health
    std::lock_guard<std::mutex> lock(scheduler_mutex_);
    for (auto& [subsystem, health] : subsystem_health_) {
        if (health == SubsystemHealth::DEGRADED) {
            // Auto-isolate degraded subsystems
            isolate_subsystem(subsystem, "auto-isolation: degraded health detected");
        }
    }
}

void EvolutionScheduler::isolate_subsystem(const std::string& subsystem_id, const std::string& reason) {
    std::lock_guard<std::mutex> lock(scheduler_mutex_);
    subsystem_health_[subsystem_id] = SubsystemHealth::ISOLATED;
    // In production: suspend subsystem execution, reroute dependencies, preserve unaffected state
}

void EvolutionScheduler::recover_subsystem(const std::string& subsystem_id) {
    std::lock_guard<std::mutex> lock(scheduler_mutex_);
    if (subsystem_health_[subsystem_id] == SubsystemHealth::ISOLATED) {
        subsystem_health_[subsystem_id] = SubsystemHealth::RECOVERING;
        // In production: restart subsystem, verify health, reintegrate
        subsystem_health_[subsystem_id] = SubsystemHealth::HEALTHY;
    }
}

std::map<std::string, SubsystemHealth> EvolutionScheduler::get_subsystem_health() const {
    std::lock_guard<std::mutex> lock(scheduler_mutex_);
    return subsystem_health_;
}

CanaryController::CanaryController(EvolutionScheduler& scheduler)
    : scheduler_(scheduler) {}

void CanaryController::register_canary(const std::string& subsystem_id,
                                        std::function<double()> health_metric_fn,
                                        double isolation_threshold) {
    std::lock_guard<std::mutex> lock(canary_mutex_);
    canaries_[subsystem_id] = Canary{
        subsystem_id,
        std::move(health_metric_fn),
        isolation_threshold,
        0,
        false
    };
}

void CanaryController::check_canaries() {
    std::lock_guard<std::mutex> lock(canary_mutex_);
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    for (auto& [id, canary] : canaries_) {
        if (canary.isolated) continue;
        canary.last_check_ms = now;
        double health = canary.health_metric_fn();
        if (health < canary.isolation_threshold) {
            canary.isolated = true;
            scheduler_.isolate_subsystem(canary.subsystem_id,
                "canary isolation: health=" + std::to_string(health) +
                " < threshold=" + std::to_string(canary.isolation_threshold));
        }
    }
}

void CanaryController::force_isolate(const std::string& subsystem_id, const std::string& reason) {
    std::lock_guard<std::mutex> lock(canary_mutex_);
    if (canaries_.find(subsystem_id) != canaries_.end()) {
        canaries_[subsystem_id].isolated = true;
    }
    scheduler_.isolate_subsystem(subsystem_id, reason);
}

}  // namespace jarvis::l0