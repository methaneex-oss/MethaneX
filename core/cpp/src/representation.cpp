#include "jarvis/core/representation.hpp"

#include <algorithm>
#include <cmath>
#include <functional>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace jarvis::core {
namespace {

constexpr const char* kRepresentationMagic = "JARVIS_PERCEPTION_V1";
constexpr std::size_t kMaximumCollectionSize = 100000;
constexpr std::size_t kMaximumEncodedBytes = 16 * 1024 * 1024;

Modality modality_for(const std::string& source, const std::string& kind) {
    if (source == "voice" || source == "speech") return Modality::speech;
    if (source == "vision" || source == "camera") return Modality::vision;
    if (source == "audio" || source == "microphone") return Modality::audio;
    if (source == "sensor") return Modality::sensor;
    if (source == "system") return Modality::system;
    if (kind == "text" || kind == "command" || kind == "message") return Modality::text;
    return Modality::unknown;
}

std::string node_id(std::uint64_t sequence, const std::string& key) {
    return "n:" + std::to_string(sequence) + ":" + std::to_string(std::hash<std::string>{}(key));
}

bool valid_count(std::size_t count) noexcept {
    return count <= kMaximumCollectionSize;
}

std::string encode_component(const std::string& value) {
    constexpr char hex[] = "0123456789ABCDEF";
    std::string encoded;
    encoded.reserve(value.size());
    for (const unsigned char ch : value) {
        const bool safe = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                          (ch >= '0' && ch <= '9') || ch == '-' || ch == '_';
        if (safe) encoded.push_back(static_cast<char>(ch));
        else {
            encoded.push_back('%');
            encoded.push_back(hex[(ch >> 4) & 0x0F]);
            encoded.push_back(hex[ch & 0x0F]);
        }
    }
    return encoded;
}

void write_scalar(std::ostream& out, const Scalar& value) {
    std::visit([&](const auto& item) {
        using T = std::decay_t<decltype(item)>;
        if constexpr (std::is_same_v<T, std::monostate>) {
            out << "n " << std::quoted(std::string{}) << '\n';
        } else if constexpr (std::is_same_v<T, bool>) {
            out << "b " << std::quoted(item ? std::string("1") : std::string("0")) << '\n';
        } else if constexpr (std::is_same_v<T, std::int64_t>) {
            out << "i " << std::quoted(std::to_string(item)) << '\n';
        } else if constexpr (std::is_same_v<T, double>) {
            out << "d " << std::quoted([&] {
                std::ostringstream value_stream;
                value_stream.imbue(std::locale::classic());
                value_stream << std::setprecision(std::numeric_limits<double>::max_digits10) << item;
                return value_stream.str();
            }()) << '\n';
        } else if constexpr (std::is_same_v<T, std::string>) {
            out << "s " << std::quoted(item) << '\n';
        }
    }, value);
}

bool read_scalar(std::istream& in, Scalar& value) {
    char type{};
    std::string encoded;
    if (!(in >> type >> std::quoted(encoded))) return false;
    switch (type) {
        case 'n':
            if (!encoded.empty()) return false;
            value = std::monostate{};
            return true;
        case 'b':
            if (encoded == "0") value = false;
            else if (encoded == "1") value = true;
            else return false;
            return true;
        case 'i': {
            try {
                std::size_t used = 0;
                const auto parsed = std::stoll(encoded, &used);
                if (used != encoded.size()) return false;
                value = static_cast<std::int64_t>(parsed);
                return true;
            } catch (...) { return false; }
        }
        case 'd': {
            std::istringstream value_stream(encoded);
            value_stream.imbue(std::locale::classic());
            double parsed{};
            if (!(value_stream >> parsed) || !std::isfinite(parsed)) return false;
            value_stream >> std::ws;
            if (!value_stream.eof()) return false;
            value = parsed;
            return true;
        }
        case 's':
            value = std::move(encoded);
            return true;
        default:
            return false;
    }
}

void write_attributes(std::ostream& out, const Attributes& attributes) {
    std::vector<std::string> keys;
    keys.reserve(attributes.size());
    for (const auto& [key, _] : attributes) keys.push_back(key);
    std::sort(keys.begin(), keys.end());
    out << keys.size() << '\n';
    for (const auto& key : keys) {
        out << std::quoted(key) << '\n';
        write_scalar(out, attributes.at(key));
    }
}

bool read_attributes(std::istream& in, Attributes& attributes) {
    std::size_t count{};
    if (!(in >> count) || !valid_count(count)) return false;
    attributes.clear();
    attributes.reserve(count);
    for (std::size_t index = 0; index < count; ++index) {
        std::string key;
        Scalar value;
        if (!(in >> std::quoted(key)) || key.empty() || !read_scalar(in, value)) return false;
        if (!attributes.emplace(std::move(key), std::move(value)).second) return false;
    }
    return true;
}

bool read_evidence(std::istream& in, std::vector<EvidenceSpan>& evidence) {
    std::size_t count{};
    if (!(in >> count) || !valid_count(count)) return false;
    evidence.clear();
    evidence.reserve(count);
    for (std::size_t index = 0; index < count; ++index) {
        EvidenceSpan span;
        if (!(in >> std::quoted(span.source) >> span.sequence >> span.confidence) ||
            !std::isfinite(span.confidence) || span.confidence < 0.0 || span.confidence > 1.0) return false;
        evidence.push_back(std::move(span));
    }
    return true;
}

} // namespace

PerceptualRepresentation RepresentationEngine::normalize(const Event& event) const {
    PerceptualRepresentation result;
    result.sequence = event.sequence;
    result.modality = modality_for(event.source, event.kind);
    result.metadata.emplace("source", event.source);
    result.metadata.emplace("kind", event.kind);

    if (event.data.empty()) {
        result.confidence = 0.0;
        return result;
    }

    const double base_confidence = result.modality == Modality::unknown ? 0.35 : 0.7;
    result.nodes.reserve(event.data.size());
    for (const auto& [key, value] : event.data) {
        SemanticNode node;
        node.id = node_id(event.sequence, key);
        node.kind = RepresentationKind::attribute;
        node.label = key;
        node.attributes.emplace("value", value);
        node.confidence = base_confidence;
        node.evidence.push_back(EvidenceSpan{event.source, event.sequence, base_confidence});
        result.nodes.push_back(std::move(node));
    }
    result.confidence = base_confidence;
    return result;
}

bool RepresentationEngine::validate(const PerceptualRepresentation& representation) const noexcept {
    try {
        if (!std::isfinite(representation.confidence) ||
            representation.confidence < 0.0 || representation.confidence > 1.0 ||
            static_cast<unsigned>(representation.modality) >
                static_cast<unsigned>(Modality::system) ||
            !valid_count(representation.nodes.size()) ||
            !valid_count(representation.relations.size()) ||
            !valid_count(representation.metadata.size())) return false;

        for (const auto& [key, value] : representation.metadata) {
            if (key.empty()) return false;
            if (const auto* number = std::get_if<double>(&value);
                number != nullptr && !std::isfinite(*number)) return false;
        }

        std::unordered_set<std::string> node_ids;
        node_ids.reserve(representation.nodes.size());
        for (const auto& node : representation.nodes) {
            if (node.id.empty() || node.label.empty() || !node_ids.insert(node.id).second ||
                static_cast<unsigned>(node.kind) >
                    static_cast<unsigned>(RepresentationKind::attribute) ||
                !std::isfinite(node.confidence) || node.confidence < 0.0 ||
                node.confidence > 1.0 || !valid_count(node.attributes.size()) ||
                !valid_count(node.evidence.size())) return false;

            for (const auto& [key, value] : node.attributes) {
                if (key.empty()) return false;
                if (const auto* number = std::get_if<double>(&value);
                    number != nullptr && !std::isfinite(*number)) return false;
            }
            for (const auto& evidence : node.evidence) {
                if (!std::isfinite(evidence.confidence) ||
                    evidence.confidence < 0.0 || evidence.confidence > 1.0) return false;
            }
        }

        std::unordered_set<std::string> relation_ids;
        relation_ids.reserve(representation.relations.size());
        for (const auto& relation : representation.relations) {
            if (relation.id.empty() || !relation_ids.insert(relation.id).second ||
                !node_ids.contains(relation.subject_id) ||
                !node_ids.contains(relation.object_id) || relation.predicate.empty() ||
                !std::isfinite(relation.confidence) || relation.confidence < 0.0 ||
                relation.confidence > 1.0 || !valid_count(relation.evidence.size())) return false;
            for (const auto& evidence : relation.evidence) {
                if (!std::isfinite(evidence.confidence) ||
                    evidence.confidence < 0.0 || evidence.confidence > 1.0) return false;
            }
        }
        return true;
    } catch (...) {
        return false;
    }
}

std::string RepresentationEngine::serialize(
    const PerceptualRepresentation& representation) const {
    if (!validate(representation)) return {};
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << kRepresentationMagic << '\n'
        << representation.sequence << ' '
        << static_cast<unsigned>(representation.modality) << ' '
        << std::setprecision(std::numeric_limits<double>::max_digits10)
        << representation.confidence << '\n';
    write_attributes(out, representation.metadata);
    out << representation.nodes.size() << '\n';
    for (const auto& node : representation.nodes) {
        out << std::quoted(node.id) << ' '
            << static_cast<unsigned>(node.kind) << ' '
            << std::quoted(node.label) << ' '
            << node.confidence << '\n';
        write_attributes(out, node.attributes);
        out << node.evidence.size() << '\n';
        for (const auto& evidence : node.evidence) {
            out << std::quoted(evidence.source) << ' '
                << evidence.sequence << ' '
                << evidence.confidence << '\n';
        }
    }
    out << representation.relations.size() << '\n';
    for (const auto& relation : representation.relations) {
        out << std::quoted(relation.id) << ' '
            << std::quoted(relation.subject_id) << ' '
            << std::quoted(relation.predicate) << ' '
            << std::quoted(relation.object_id) << ' '
            << relation.confidence << '\n';
        out << relation.evidence.size() << '\n';
        for (const auto& evidence : relation.evidence) {
            out << std::quoted(evidence.source) << ' '
                << evidence.sequence << ' '
                << evidence.confidence << '\n';
        }
    }
    auto encoded = out.str();
    if (encoded.size() > kMaximumEncodedBytes) return {};
    return encoded;
}

std::optional<PerceptualRepresentation> RepresentationEngine::deserialize(
    const std::string& encoded) const {
    if (encoded.size() > kMaximumEncodedBytes) return std::nullopt;
    try {
        std::istringstream in(encoded);
        in.imbue(std::locale::classic());
        std::string magic;
        PerceptualRepresentation result;
        unsigned modality{};
        if (!std::getline(in, magic) || magic != kRepresentationMagic ||
            !(in >> result.sequence >> modality >> result.confidence) ||
            modality > static_cast<unsigned>(Modality::system)) return std::nullopt;
        result.modality = static_cast<Modality>(modality);
        if (!std::isfinite(result.confidence) || result.confidence < 0.0 ||
            result.confidence > 1.0 || !read_attributes(in, result.metadata)) return std::nullopt;

        std::size_t node_count{};
        if (!(in >> node_count) || !valid_count(node_count)) return std::nullopt;
        result.nodes.reserve(node_count);
        for (std::size_t index = 0; index < node_count; ++index) {
            SemanticNode node;
            unsigned kind{};
            if (!(in >> std::quoted(node.id) >> kind >> std::quoted(node.label) >> node.confidence) ||
                kind > static_cast<unsigned>(RepresentationKind::attribute)) return std::nullopt;
            node.kind = static_cast<RepresentationKind>(kind);
            if (!read_attributes(in, node.attributes) ||
                !read_evidence(in, node.evidence)) return std::nullopt;
            result.nodes.push_back(std::move(node));
        }

        std::size_t relation_count{};
        if (!(in >> relation_count) || !valid_count(relation_count)) return std::nullopt;
        result.relations.reserve(relation_count);
        for (std::size_t index = 0; index < relation_count; ++index) {
            SemanticRelation relation;
            if (!(in >> std::quoted(relation.id) >> std::quoted(relation.subject_id) >>
                  std::quoted(relation.predicate) >> std::quoted(relation.object_id) >>
                  relation.confidence) || !read_evidence(in, relation.evidence)) return std::nullopt;
            result.relations.push_back(std::move(relation));
        }
        in >> std::ws;
        if (!in.eof() || !validate(result)) return std::nullopt;
        return result;
    } catch (...) {
        return std::nullopt;
    }
}


std::unordered_map<std::string, double> RepresentationEngine::attribute_confidences(
    const PerceptualRepresentation& representation) const {
    std::unordered_map<std::string, double> confidences;
    if (!validate(representation)) return confidences;
    std::unordered_map<std::string, std::size_t> label_counts;
    for (const auto& node : representation.nodes) ++label_counts[node.label];
    for (const auto& node : representation.nodes) {
        const auto prefix = "percept.node." + encode_component(node.id);
        for (const auto& [key, _] : node.attributes) {
            confidences.insert_or_assign(
                prefix + ".attribute." + encode_component(key), node.confidence);
        }
        if (label_counts[node.label] == 1 && node.attributes.contains("value")) {
            confidences.insert_or_assign(node.label, node.confidence);
        }
    }
    return confidences;
}

std::optional<MaterializedPerception> RepresentationEngine::materialize(
    Event observation, const PerceptualRepresentation& representation) const {
    if (observation.kind != "observation" || !validate(representation) ||
        representation.sequence == 0 ||
        (representation.nodes.empty() && !observation.data.empty())) return std::nullopt;
    for (const auto& [key, _] : observation.data) {
        if (key == "__perception_v1" || key == "__perception_confidence" ||
            key.rfind("percept.node.", 0) == 0) return std::nullopt;
    }

    std::unordered_map<std::string, std::size_t> label_counts;
    for (const auto& node : representation.nodes) {
        if (node.label == "__perception_v1" ||
            node.label == "__perception_confidence" ||
            node.label.rfind("percept.node.", 0) == 0) return std::nullopt;
        ++label_counts[node.label];
    }

    for (const auto& node : representation.nodes) {
        const auto prefix = "percept.node." + encode_component(node.id);
        for (const auto& [key, value] : node.attributes) {
            observation.data.insert_or_assign(
                prefix + ".attribute." + encode_component(key), value);
        }
        if (label_counts[node.label] == 1) {
            const auto value = node.attributes.find("value");
            if (value != node.attributes.end()) {
                observation.data.insert_or_assign(node.label, value->second);
            }
        }
    }

    const auto encoded = serialize(representation);
    if (encoded.empty()) return std::nullopt;
    observation.data.insert_or_assign("__perception_v1", encoded);
    observation.data.insert_or_assign("__perception_confidence", representation.confidence);
    Event cognitive = cognitive_view(observation);
    return MaterializedPerception{std::move(observation), std::move(cognitive)};
}

Event RepresentationEngine::cognitive_view(Event event) const {
    event.data.erase("__perception_v1");
    event.data.erase("__perception_confidence");
    return event;
}

} // namespace jarvis::core
