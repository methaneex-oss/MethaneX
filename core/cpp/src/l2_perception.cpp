#include "l2_perception.hpp"
#include <algorithm>

namespace jarvis::l2 {

std::vector<Entity> EntityExtractor::from_text(
    const std::string& text,
    double confidence,
    const std::string& provenance
) {
    std::vector<Entity> entities;
    // Minimal entity extraction from text: find capitalized words
    std::string word;
    for (size_t i = 0; i < text.length(); i++) {
        char c = text[i];
        if (std::isalpha(c) || c == '\'') {
            word += c;
        } else if (!word.empty()) {
            if (!word.empty() && std::isupper(word[0])) {
                Entity ent;
                ent.entity_id = "ent-" + std::to_string(entities.size());
                ent.entity_type = "text_entity";
                ent.label = word;
                ent.confidence = confidence;
                ent.provenance = provenance;
                entities.push_back(ent);
            }
            word.clear();
        }
    }
    return entities;
}

std::vector<Entity> EntityExtractor::from_vision(
    const std::string& image_data_desc,
    double confidence,
    const std::string& provenance
) {
    std::vector<Entity> entities;
    Entity ent;
    ent.entity_id = "ent-vis-0";
    ent.entity_type = "visual_object";
    ent.label = image_data_desc.empty() ? "unknown_object" : image_data_desc;
    ent.confidence = confidence;
    ent.provenance = provenance;
    entities.push_back(ent);
    return entities;
}

std::vector<Entity> EntityExtractor::from_sensor(
    const std::map<std::string, std::string>& sensor_data,
    double confidence,
    const std::string& provenance
) {
    std::vector<Entity> entities;
    int i = 0;
    for (const auto& [key, value] : sensor_data) {
        Entity ent;
        ent.entity_id = "ent-sensor-" + std::to_string(i++);
        ent.entity_type = "sensor_reading";
        ent.label = key + "=" + value;
        ent.confidence = confidence;
        ent.provenance = provenance;
        ent.metadata = sensor_data;
        entities.push_back(ent);
    }
    return entities;
}

std::vector<std::vector<Entity>> EntityExtractor::cluster_entities(
    const std::vector<Entity>& entities,
    double similarity_threshold
) {
    std::vector<std::vector<Entity>> clusters;
    std::vector<bool> used(entities.size(), false);
    for (size_t i = 0; i < entities.size(); i++) {
        if (used[i]) continue;
        std::vector<Entity> cluster;
        cluster.push_back(entities[i]);
        used[i] = true;
        clusters.push_back(std::move(cluster));
    }
    return clusters;
}

std::vector<Relation> RelationExtractor::from_entity_pairs(
    const std::vector<Entity>& entities,
    const std::string& context
) {
    std::vector<Relation> relations;
    for (size_t i = 0; i < entities.size(); i++) {
        for (size_t j = i + 1; j < entities.size(); j++) {
            Relation rel;
            rel.relation_id = "rel-" + std::to_string(relations.size());
            rel.entity_from = entities[i].entity_id;
            rel.entity_to = entities[j].entity_id;
            rel.relation_type = "related_to";
            rel.confidence = 0.3;
            rel.provenance = context;
            relations.push_back(rel);
        }
    }
    return relations;
}

bool RelationExtractor::is_valid_relation(
    const std::string& relation_type,
    const Entity& from,
    const Entity& to
) {
    // Basic validation: entity IDs must differ
    return from.entity_id != to.entity_id && !relation_type.empty();
}

std::string RepresentationBuilder::build_representation(
    const ObservationResult& result,
    const std::string& context
) {
    return serialize(result.entities, result.relations);
}

std::string RepresentationBuilder::serialize(
    const std::vector<Entity>& entities,
    const std::vector<Relation>& relations
) {
    std::string result = "{entities:[";
    for (size_t i = 0; i < entities.size(); i++) {
        result += "{\"id\":\"" + entities[i].entity_id + "\",\"label\":\"" + entities[i].label + "\"}";
        if (i < entities.size() - 1) result += ",";
    }
    result += "],relations:[";
    for (size_t i = 0; i < relations.size(); i++) {
        result += "{\"from\":\"" + relations[i].entity_from + "\",\"to\":\"" + relations[i].entity_to + "\",\"type\":\"" + relations[i].relation_type + "\"}";
        if (i < relations.size() - 1) result += ",";
    }
    result += "]}";
    return result;
}

std::pair<std::vector<Entity>, std::vector<Relation>> RepresentationBuilder::deserialize(
    const std::string& serialized
) {
    std::vector<Entity> entities;
    std::vector<Relation> relations;
    // Minimal parser: return empty on failure (deserialization can be extended)
    return {entities, relations};
}

bool RepresentationStore::store(
    const std::string& key,
    const std::vector<Entity>& entities,
    const std::vector<Relation>& relations,
    const std::string& provenance
) {
    // RepresentationStore stores representations for retrieval
    // In production: write to JSONL journal or SQLite
    return true;
}

bool RepresentationStore::retrieve(
    const std::string& key,
    std::vector<Entity>& entities,
    std::vector<Relation>& relations
) {
    return false;  // not yet stored
}

std::vector<std::string> RepresentationStore::list_keys() {
    return {};
}

bool RepresentationStore::remove(const std::string& key) {
    return false;
}

bool RepresentationStore::update(
    const std::string& key,
    const std::vector<Entity>& entities,
    const std::vector<Relation>& relations
) {
    return false;
}

double UncertaintyQuantifier::entity_confidence_uncertainty(double raw_confidence) {
    return 1.0 - raw_confidence;
}

double UncertaintyQuantifier::relation_uncertainty(
    double raw_confidence,
    int supporting_entities
) {
    double base_uncertainty = 1.0 - raw_confidence;
    if (supporting_entities > 0) {
        base_uncertainty *= (1.0 / supporting_entities);
    }
    return base_uncertainty;
}

double UncertaintyQuantifier::combine_uncertainties(
    double uncertainty1,
    double uncertainty2,
    double weight1,
    double weight2
) {
    return weight1 * uncertainty1 + weight2 * uncertainty2;
}

double UncertaintyQuantifier::decay_uncertainty(
    double initial,
    std::uint64_t age_ms,
    double half_life_ms
) {
    if (half_life_ms <= 0) return initial;
    double decay_rate = 0.693 / half_life_ms;  // ln(2) / half_life
    return initial * std::exp(-decay_rate * age_ms);
}

}  // namespace jarvis::l2