#include "l0_capability_registry.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace jarvis::l0 {

CapabilityRegistry::CapabilityRegistry(const std::filesystem::path& store_path)
    : store_path_(store_path) {
    load_capabilities();
}

bool CapabilityRegistry::register_capability(const CapabilityDescriptor& cap) {
    std::lock_guard<std::mutex> lock(registry_mutex_);
    capabilities_[cap.capability_ref] = cap;
    persist_capability(cap);
    return true;
}

std::vector<CapabilityDescriptor> CapabilityRegistry::discover(
    const std::string& capability_ref,
    uint64_t min_evidence_count,
    uint64_t sensitivity,
    const std::string& privacy_scope_required
) {
    std::lock_guard<std::mutex> lock(registry_mutex_);

    std::vector<CapabilityDescriptor> result;

    for (auto& [ref, cap] : capabilities_) {
        // Filter: active only
        if (!cap.active) continue;

        // Filter: capability_ref match (if specified)
        if (!capability_ref.empty() && cap.capability_ref != capability_ref) continue;

        // Filter: minimum_evidence_count
        if (min_evidence_count > 0 && cap.minimum_evidence < min_evidence_count) continue;

        // Filter: privacy_scope_required
        if (privacy_scope_required != "any") {
            bool privacy_ok = (cap.privacy_scope == "any" ||
                             cap.privacy_scope == privacy_scope_required);
            if (!privacy_ok) continue;
        }

        result.push_back(cap);
    }

    return result;
}

bool CapabilityRegistry::validate_executor(const std::string& executor_ref) const {
    // Fail-closed: unknown executor → reject
    if (is_builtin_allowlisted(executor_ref)) return true;

    // Then check registered capabilities
    std::lock_guard<std::mutex> lock(registry_mutex_);
    for (auto& [ref, cap] : capabilities_) {
        if (cap.executor_ref == executor_ref && cap.active) {
            return true;
        }
    }

    return false;  // Fail-closed: unknown executor
}

bool CapabilityRegistry::is_builtin_allowlisted(const std::string& executor_ref) {
    // Trusted allowlist — only these executors are permitted
    static const std::vector<std::string> BUILTIN_ALLOWLIST = {
        "builtin:answer_with_evidence",
        "builtin:clarify_or_abstain"
    };

    for (const auto& allowed : BUILTIN_ALLOWLIST) {
        if (allowed == executor_ref) return true;
    }
    return false;
}

void CapabilityRegistry::persist_capability(const CapabilityDescriptor& cap) {
    // Append to journal-backed store for durability
    std::string line;
    line += "ref=" + cap.capability_ref + "\n";
    line += "active=" + (cap.active ? "true" : "false") + "\n";
    line += "version=" + std::to_string(cap.version) + "\n";
    line += "---";

    std::ofstream out(store_path_.string(), std::ios_base::app);
    if (out) {
        out << line;
    }
}

void CapabilityRegistry::load_capabilities() {
    // Load capabilities from journal-backed store
    std::ifstream in(store_path_.string());
    if (!in) return;

    std::string line;
    CapabilityDescriptor cap;
    while (std::getline(in, line)) {
        if (line == "---") {
            // End of one capability entry — register it
            if (!cap.capability_ref.empty()) {
                capabilities_[cap.capability_ref] = cap;
            }
            cap = CapabilityDescriptor();
        } else {
            size_t eq = line.find('=');
            if (eq != std::string::npos) {
                std::string key = line.substr(0, eq);
                std::string val = line.substr(eq + 1);
                if (key == "ref") cap.capability_ref = val;
                else if (key == "active") cap.active = (val == "true");
                else if (key == "version") cap.version = std::stoi(val);
            }
        }
    }
    // Register last entry if file doesn't end with "---"
    if (!cap.capability_ref.empty()) {
        capabilities_[cap.capability_ref] = cap;
    }
}

}  // namespace jarvis::l0