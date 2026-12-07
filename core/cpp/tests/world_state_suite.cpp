#include "jarvis/core/world_state.hpp"

#include <cassert>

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
