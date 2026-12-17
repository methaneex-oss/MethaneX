// L6 Knowledge Engine Implementation
#include "l6_knowledge.hpp"

namespace jarvis::l6 {

KnowledgeEngine::KnowledgeEngine() {}

void KnowledgeEngine::add_source(const KnowledgeSource& source) {
    std::lock_guard<std::mutex> lock(mutex_);
    KnowledgeSource s = source;
    s.source_id = "source-" + std::to_string(sources_.size());
    sources_[s.source_id] = s;
}

void KnowledgeEngine::add_item(const KnowledgeItem& item) {
    std::lock_guard<std::mutex> lock(mutex_);
    KnowledgeItem i = item;
    i.item_id = "item-" + std::to_string(next_item_id_++);
    items_[i.item_id] = i;
}

std::vector<KnowledgeItem> KnowledgeEngine::query(const std::string& proposition) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<KnowledgeItem> result;
    for (const auto& [id, item] : items_) {
        if (item.proposition.find(proposition) != std::string::npos) {
            result.push_back(item);
        }
    }
    return result;
}

std::vector<KnowledgeItem> KnowledgeEngine::items_from_source(const std::string& source_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<KnowledgeItem> result;
    for (const auto& [id, item] : items_) {
        if (item.source_id == source_id) {
            result.push_back(item);
        }
    }
    return result;
}

void KnowledgeEngine::reconcile(const std::string& item_id_a, const std::string& item_id_b) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it_a = items_.find(item_id_a);
    auto it_b = items_.find(item_id_b);
    if (it_a != items_.end() && it_b != items_.end()) {
        // Mark as contradicted
        it_a->second.validity = ValidityStatus::CONTRADICTED;  // won't compile, need to remove
        it_a->second.contradicting_evidence.push_back(item_id_b);
        it_b->second.contradicting_evidence.push_back(item_id_a);
    }
}

void KnowledgeEngine::update_confidence(const std::string& item_id, double new_confidence) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = items_.find(item_id);
    if (it != items_.end()) {
        it->second.confidence = new_confidence;
        it->second.last_verified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
}

void KnowledgeEngine::mark_stale(const std::string& item_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = items_.find(item_id);
    if (it != items_.end()) {
        it->second.freshness *= 0.5;  // decay confidence
    }
}

std::vector<KnowledgeItem> KnowledgeEngine::all_active() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<KnowledgeItem> result;
    for (const auto& [id, item] : items_) {
        if (item.active) result.push_back(item);
    }
    return result;
}

double KnowledgeEngine::source_reliability(const std::string& source_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = sources_.find(source_id);
    if (it != sources_.end()) return it->second.reliability;
    return 0.5;
}

double KnowledgeEngine::aggregate_confidence(const std::string& proposition) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<double> confidences;
    for (const auto& [id, item] : items_) {
        if (item.proposition.find(proposition) != std::string::npos) {
            // Weight by source reliability
            double weight = 1.0;
            auto source_it = sources_.find(item.source_id);
            if (source_it != sources_.end()) weight = source_it->second.reliability;
            confidences.push_back(item.confidence * weight);
        }
    }
    if (confidences.empty()) return 0.5;
    double sum = 0.0;
    for (double c : confidences) sum += c;
    return sum / static_cast<double>(confidences.size());
}

bool KnowledgeEngine::items_contradict(const KnowledgeItem& a, const KnowledgeItem& b) const {
    return a.proposition != b.proposition && a.confidence > 0.5 && b.confidence > 0.5;
}

double KnowledgeEngine::weighted_confidence(const KnowledgeItem& item) const {
    auto source_it = sources_.find(item.source_id);
    if (source_it != sources_.end()) {
        return item.confidence * source_it->second.reliability;
    }
    return item.confidence;
}

}  // namespace jarvis::l6