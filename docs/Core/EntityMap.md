# EntityMap
EntityMap is a thin wrapper over unordered_map<Location, T> with additional filtered iterators for gameplay logic.

## EntityMap usage

### A way to store entities with their location
EntityMap provides fast lookup by Location and lightweight filtering by owner/team/location range.
Template parameter T must satisfy Entity concept, so it needs to implement:
* isOwned(owner)
* inTeam(team)

### Filtering
EntityMap provides view-based iterators so you can iterate lazily without copying data.

## Methods

Basic map operations:
* contains(location) - checks if map contains location (if entity exists at location)
* at(location) - returns entity reference, throws when key does not exist
* operator[](location) - returns reference and default-constructs value for missing key
* emplace(location, entity) - inserts one location-entity pair
* erase(location) - removes entity at location
* insert_range(iterable) - inserts range of key-value pairs

Iterators:
* begin / end
* iterMine(owner) - iterates over my entities
* iterTeam(team) - iterates over entities in selected team
* iterEnemy(team) - iterates over entities outside selected team
* iterInLocationsFormations(locations) - iterates over values in span of locations
* iterInLocations(locations) - iterates over key-value pairs in span of locations

Both const and non-const overloads are available for all filter iterators.

## Examples

```cpp
Core::EntityMap<Core::Formation> fmap;

fmap.emplace(Core::Location(0, 0), Core::Formation{});
fmap.emplace(Core::Location(1, 0), Core::Formation{});

for (auto &f : fmap.iterTeam(0)) {
    // iterate all entities from team 0
}

std::array<Core::Location, 1> only_one{Core::Location(0, 0)};
for (auto &pair : fmap.iterInLocations(only_one)) {
    // pair.first = Location, pair.second = Formation
}
```

## Notes

EntityMap itself does not implement gameplay rules.
It is a storage/filter helper used by Map and other game logic layers.
