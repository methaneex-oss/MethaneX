#include "jarvis/core/representation.hpp"

#include <cassert>
#include <cmath>
#include <limits>

using namespace jarvis::core;

int main() {
    RepresentationEngine engine;
    Event event{42, 123, "voice", "command", {{"intent", std::string{"weather"}}, {"urgent", true}}};
    const auto representation = engine.normalize(event);

    assert(representation.sequence == 42);
    assert(representation.modality == Modality::speech);
    assert(representation.nodes.size() == 2);
    assert(representation.confidence > 0.0 && representation.confidence <= 1.0);
    assert(engine.validate(representation));

    Event empty{43, 124, "unknown", "", {}};
    const auto unknown = engine.normalize(empty);
    assert(unknown.modality == Modality::unknown);
    assert(unknown.nodes.empty());
    assert(unknown.confidence == 0.0);
    assert(engine.validate(unknown));

    auto invalid = representation;
    invalid.confidence = 2.0;
    assert(!engine.validate(invalid));

    PerceptualRepresentation structured;
    structured.sequence = 987654321;
    structured.modality = Modality::vision;
    structured.confidence = 0.875;
    structured.metadata = {
        {"source", std::string("camera with spaces")},
        {"frame", std::int64_t{17}},
        {"verified", true},
        {"optional", std::monostate{}}
    };
    SemanticNode subject;
    subject.id = "entity:person-1";
    subject.kind = RepresentationKind::entity;
    subject.label = "person";
    subject.attributes = {
        {"name", std::string("A \"quoted\" label\nsecond line")},
        {"score", 0.987654321012345},
        {"active", true},
        {"value", 35.0}
    };
    subject.confidence = 0.91;
    subject.evidence.push_back(EvidenceSpan{"camera", 987654321, 0.91});
    SemanticNode object;
    object.id = "entity:door-2";
    object.kind = RepresentationKind::entity;
    object.label = "door";
    object.attributes.emplace("open", false);
    object.confidence = 0.83;
    object.evidence.push_back(EvidenceSpan{"camera", 987654321, 0.83});
    structured.nodes = {subject, object};
    SemanticRelation relation;
    relation.id = "relation:near-1";
    relation.subject_id = subject.id;
    relation.predicate = "standing near";
    relation.object_id = object.id;
    relation.confidence = 0.79;
    relation.evidence.push_back(EvidenceSpan{"camera", 987654321, 0.79});
    structured.relations.push_back(relation);

    const auto encoded = engine.serialize(structured);
    assert(!encoded.empty());
    const auto decoded = engine.deserialize(encoded);
    assert(decoded.has_value());
    assert(engine.validate(*decoded));
    assert(engine.serialize(*decoded) == encoded);
    assert(decoded->sequence == structured.sequence);
    assert(decoded->modality == structured.modality);
    assert(decoded->confidence == structured.confidence);
    assert(decoded->metadata == structured.metadata);
    assert(decoded->nodes.size() == structured.nodes.size());
    assert(decoded->nodes[0].id == subject.id);
    assert(decoded->nodes[0].attributes == subject.attributes);
    assert(decoded->nodes[0].evidence.size() == 1);
    assert(decoded->nodes[0].evidence[0].confidence == 0.91);
    assert(decoded->nodes[1].attributes == object.attributes);
    assert(decoded->relations.size() == 1);
    assert(decoded->relations[0].subject_id == subject.id);
    assert(decoded->relations[0].predicate == relation.predicate);
    assert(decoded->relations[0].object_id == object.id);
    assert(decoded->relations[0].confidence == relation.confidence);
    assert(!engine.deserialize(encoded + "unexpected-trailing-data").has_value());

    const auto confidences = engine.attribute_confidences(structured);
    assert(std::abs(confidences.at("person") - 0.91) < 1e-12);
    assert(std::abs(confidences.at(
        "percept.node.entity%3Aperson-1.attribute.name") - 0.91) < 1e-12);
    Event raw_observation{0, 123, "camera", "observation",
                          {{"raw_note", std::string("frame 17")}}};
    const auto materialized = engine.materialize(raw_observation, structured);
    assert(materialized.has_value());
    assert(materialized->persisted_event.data.contains("__perception_v1"));
    assert(materialized->persisted_event.data.contains("__perception_confidence"));
    assert(!materialized->cognitive_event.data.contains("__perception_v1"));
    assert(!materialized->cognitive_event.data.contains("__perception_confidence"));
    assert(std::get<double>(materialized->cognitive_event.data.at("person")) == 35.0);
    assert(std::get<std::string>(materialized->cognitive_event.data.at(
        "percept.node.entity%3Aperson-1.attribute.name")) ==
        "A \"quoted\" label\nsecond line");

    auto non_finite = structured;
    non_finite.nodes.front().confidence = std::numeric_limits<double>::quiet_NaN();
    assert(!engine.validate(non_finite));
    assert(engine.serialize(non_finite).empty());

    auto dangling_relation = structured;
    dangling_relation.relations.front().object_id = "missing-node";
    assert(!engine.validate(dangling_relation));
    auto duplicate_node = structured;
    duplicate_node.nodes.push_back(duplicate_node.nodes.front());
    assert(!engine.validate(duplicate_node));

    return 0;
}
