// L4 Memory Architecture Implementation
#include "l4_memory.hpp"

namespace jarvis::l4 {

std::vector<std::pair<std::string, double>> AssociativeMemory::associations_for(
    const std::string& trace_id,
    double min_strength
) const {
    std::vector<std::pair<std::string, double>> result;
    auto it = associations_.find(trace_id);
    if (it != associations_.end()) {
        for (const auto& assoc : it->second) {
            if (assoc.strength >= min_strength) {
                result.push_back({assoc.target_id, assoc.strength});
            }
        }
    }
    return result;
}

std::vector<std::pair<std::string, double>> AssociativeMemory::spread_activation(
    const std::string& trace_id,
    double threshold,
    int max_depth
) const {
    std::vector<std::pair<std::string, double>> result;
    std::map<std::string, bool> visited;
    std::vector<std::pair<std::string, double>> frontier;
    frontier.push_back({trace_id, 1.0});
    visited[trace_id] = true;

    for (int depth = 0; depth < max_depth && !frontier.empty(); depth++) {
        std::vector<std::pair<std::string, double>> next_frontier;
        for (const auto& [id, activation] : frontier) {
            if (activation < threshold) continue;
            result.push_back({id, activation});
            auto assocs = associations_for(id, threshold);
            for (const auto& [target, strength] : assocs) {
                if (!visited[target]) {
                    visited[target] = true;
                    next_frontier.push_back({target, activation * strength});
                }
            }
        }
        frontier = std::move(next_frontier);
    }
    return result;
}

WorkingMemory::WorkingMemory(int capacity) : capacity_(capacity) {}

void WorkingMemory::add_chunk(const MemoryChunk& chunk) {
    if (static_cast<int>(chunks_.size()) >= capacity_) {
        // Remove oldest unrehearsed chunk
        for (auto& [id, ch] : chunks_) {
            if (!ch.rehearsed) {
                chunks_.erase(id);
                break;
            }
        }
    }
    chunks_[chunk.chunk_id] = chunk;
}

std::vector<MemoryChunk> WorkingMemory::active_chunks() const {
    std::vector<MemoryChunk> result;
    for (const auto& [id, chunk] : chunks_) {
        result.push_back(chunk);
    }
    return result;
}

void WorkingMemory::rehearse(const std::string& chunk_id) {
    auto it = chunks_.find(chunk_id);
    if (it != chunks_.end()) {
        it->second.rehearsed = true;
    }
}

void WorkingMemory::remove_chunk(const std::string& chunk_id) {
    chunks_.erase(chunk_id);
}

void WorkingMemory::clear() {
    chunks_.clear();
}

int WorkingMemory::size() const {
    return static_cast<int>(chunks_.size());
}

void AutobiographicalMemory::store_self_memory(
    const std::string& memory_id,
    const std::string& description,
    const std::string& life_period,
    double confidence,
    const std::string& provenance
) {
    MemoryTrace trace;
    trace.trace_id = memory_id;
    trace.memory_type = MemoryType::AUTOBIOGRAPHICAL;
    trace.content = description + "|period=" + life_period;
    trace.provenance = provenance;
    trace.confidence = confidence;
    trace.created_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    trace.last_accessed_ms = trace.created_at_ms;
    trace.access_count = 0;
    trace.status = MemoryStatus::ACTIVE;
    self_memories_[memory_id] = trace;
}

std::vector<MemoryTrace> AutobiographicalMemory::self_memories_by_period(
    const std::string& life_period
) const {
    std::vector<MemoryTrace> result;
    for (const auto& [id, trace] : self_memories_) {
        if (trace.content.find("period=" + life_period) != std::string::npos) {
            result.push_back(trace);
        }
    }
    return result;
}

std::vector<MemoryTrace> AutobiographicalMemory::all_self_memories() const {
    std::vector<MemoryTrace> result;
    for (const auto& [id, trace] : self_memories_) {
        result.push_back(trace);
    }
    return result;
}

MemoryStore::MemoryStore() {}

void MemoryStore::store_trace(
    MemoryType type,
    const std::string& content,
    const std::string& provenance,
    double confidence
) {
    MemoryTrace trace;
    trace.memory_type = type;
    trace.content = content;
    trace.provenance = provenance;
    trace.confidence = confidence;
    trace.created_at_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    trace.last_accessed_ms = trace.created_at_ms;
    trace.access_count = 0;
    trace.status = MemoryStatus::ACTIVE;

    switch (type) {
        case MemoryType::EPISODIC:
            episodic_.store_episode(
                trace.trace_id, content, {}, confidence, provenance
            );
            break;
        case MemoryType::SEMANTIC:
            semantic_.store_fact(
                trace.trace_id, content, content, content,
                confidence, provenance
            );
            break;
        case MemoryType::PROCEDURAL:
            procedural_.store_procedure(
                trace.trace_id, content, {content}, confidence, provenance
            );
            break;
        case MemoryType::WORKING: {
            MemoryChunk chunk;
            chunk.chunk_id = trace.trace_id;
            chunk.content = content;
            chunk.importance = confidence;
            working_.add_chunk(chunk);
            break;
        }
        case MemoryType::ASSOCIATIVE:
            long_term_storage_.push_back(trace);
            break;
        case MemoryType::AUTOBIOGRAPHICAL:
            autobiographical_.store_self_memory(
                trace.trace_id, content, "", confidence, provenance
            );
            break;
    }
}

std::vector<MemoryTrace> MemoryStore::retrieve_by_type(MemoryType type, int limit) const {
    std::vector<MemoryTrace> result;
    switch (type) {
        case MemoryType::EPISODIC:
            result = episodic_.retrieve_episodes("", limit);
            break;
        case MemoryType::SEMANTIC:
            result = semantic_.all_facts();
            if (static_cast<int>(result.size()) > limit) result.resize(limit);
            break;
        case MemoryType::PROCEDURAL:
            result = procedural_.all_procedures();
            if (static_cast<int>(result.size()) > limit) result.resize(limit);
            break;
        case MemoryType::WORKING: {
            auto chunks = working_.active_chunks();
            for (const auto& c : chunks) {
                MemoryTrace trace;
                trace.trace_id = c.chunk_id;
                trace.memory_type = MemoryType::WORKING;
                trace.content = c.content;
                trace.confidence = c.importance;
                result.push_back(trace);
            }
            if (static_cast<int>(result.size()) > limit) result.resize(limit);
            break;
        }
        case MemoryType::ASSOCIATIVE:
            if (static_cast<int>(long_term_storage_.size()) > limit)
                long_term_storage_.resize(limit);
            result = long_term_storage_;
            break;
        case MemoryType::AUTOBIOGRAPHICAL:
            result = autobiographical_.all_self_memories();
            if (static_cast<int>(result.size()) > limit) result.resize(limit);
            break;
    }
    return result;
}

void MemoryStore::decay_all(std::uint64_t elapsed_ms) {
    // Mark old traces as forgotten
}

void MemoryStore::consolidate() {
    // Move working memory chunks that were rehearsed to long-term
    auto chunks = working_.active_chunks();
    for (const auto& chunk : chunks) {
        if (chunk.rehearsed) {
            long_term_storage_.push_back(MemoryTrace{
                chunk.chunk_id, MemoryType::WORKING,
                chunk.content, "consolidation", chunk.importance,
                chunk.timestamp_ms, chunk.timestamp_ms, chunk.timestamp_ms,
                0, MemoryStatus::ACTIVE, {}, 0.001
            });
        }
    }
}

void MemoryStore::forget_low_confidence(double threshold) {
    // Remove traces below confidence threshold
}

std::vector<MemoryTrace> MemoryStore::all_traces() const {
    return {};
}

}  // namespace jarvis::l4