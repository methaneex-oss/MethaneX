#include "jarvis/core/world_state.hpp"

#include <cassert>
#include <stdexcept>
#include <variant>

using namespace jarvis::core;

int main() {
    WorldState world;

    // Facts created from events must retain the event's temporal provenance.
    WorldState chronology;
    chronology.apply(Event{1, 100, "sensor", "observation", {{"temperature", 25.0}}});
    auto first_fact = chronology.snapshot().facts;
    assert(first_fact.size() == 1);
    assert(first_fact.front().first_sequence == 1);
    assert(first_fact.front().updated_sequence == 1);

    chronology.apply(Event{2, 200, "sensor", "observation", {{"temperature", 25.0}}});
    const auto updated_fact = chronology.snapshot().facts.front();
    assert(updated_fact.first_sequence == 1);
    assert(updated_fact.updated_sequence == 2);
    assert(updated_fact.observations == 2);
    assert(chronology.at(1).has_value());
    assert(chronology.at(1)->facts.front().updated_sequence == 1);
    assert(chronology.at(2).has_value());
    assert(chronology.at(2)->facts.front().updated_sequence == 2);

    // Direct fact/relation updates carry their own event provenance. Historical
    // lookup must not label those snapshots with sequence zero or the last
    // WorldState::apply() sequence.
    WorldState observed_chronology;
    observed_chronology.observe(Fact{"sensor", "temperature", 20.0, 0.8, 1, 1, 1, false});
    observed_chronology.observe(Fact{"sensor", "temperature", 21.0, 0.9, 1, 2, 2, false});
    assert(observed_chronology.at(1).has_value());
    assert(observed_chronology.at(2).has_value());
    assert(observed_chronology.at(1)->facts.front().updated_sequence == 1);
    assert(std::get<double>(observed_chronology.at(1)->facts.front().value) == 20.0);
    assert(observed_chronology.at(2)->facts.front().updated_sequence == 2);
    assert(std::get<double>(observed_chronology.at(2)->facts.front().value) == 21.0);
    assert(std::get<double>(observed_chronology.at(2)->facts.front().value) == 21.0);

    // Event application is append-only: duplicate or out-of-order sequence
    // numbers must not corrupt the chronology assumed by at(sequence).
    WorldState ordered;
    ordered.apply(Event{2, 200, "sensor", "observation", {{"temperature", 20.0}}});
    bool rejected_older = false;
    try {
        ordered.apply(Event{1, 100, "sensor", "observation", {{"temperature", 10.0}}});
    } catch (const std::invalid_argument&) {
        rejected_older = true;
    }
    assert(rejected_older);
    bool rejected_duplicate = false;
    try {
        ordered.apply(Event{2, 201, "sensor", "observation", {{"temperature", 30.0}}});
    } catch (const std::invalid_argument&) {
        rejected_duplicate = true;
    }
    assert(rejected_duplicate);
    assert(ordered.history().size() == 1);
    assert(std::get<double>(ordered.snapshot().facts.front().value) == 20.0);
    assert(std::get<double>(ordered.at(2)->facts.front().value) == 20.0);
    ordered.apply(Event{3, 300, "sensor", "observation", {{"temperature", 20.0}}});
    assert(ordered.history().size() == 2);
    assert(ordered.at(2)->facts.front().updated_sequence == 2);
    assert(ordered.at(3)->facts.front().updated_sequence == 3);
    assert(std::get<double>(ordered.at(3)->facts.front().value) == 20.0);

    Event first{1, 100, "sensor", "observation", {{"temperature", 25.0}}};
    world.apply(first);
    auto current = world.snapshot();
    assert(current.sequence == 1);
    assert(current.timestamp_ns == 100);
    assert(!current.facts.empty());

    world.observe(Fact{"room", "temperature", 25.0, 0.9, 1});
    world.relate(Relation{"room", "contains", "sensor", 0.8});
    current = world.snapshot();
    assert(current.facts.size() >= 2);

    const auto history = world.history();
    assert(history.size() == 1);
    assert(history.front().source == "sensor");

    const auto historical = world.at(1);
    assert(historical.has_value());
    assert(historical->sequence == 1);

    assert(!world.at(0).has_value());
    world.clear();
    assert(world.history().empty());
    assert(world.snapshot().facts.empty());
    return 0;
}
