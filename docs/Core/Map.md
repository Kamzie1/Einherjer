# Map
The idea is to separate game logic from graphics. This is useful for server mode, because server does not need rendering and can operate only on gameplay state.

## Map class usage

### Multiplayer
Map is stored on server in full form.
Client receives only visible part by using getVisibleMap(team).
Client can cache already seen tiles and draw fogged terrain for tiles that are not currently visible.

### Singleplayer
Map can be used together with visibility metadata table per tile:
* visible now
* seen before

Renderer can then decide if tile/formation/building should be drawn as visible, fogged, or hidden.

### Spectator
In multiplayer spectator can receive full map.
In singleplayer spectator visibility metadata can be treated as always visible.

## Methods

You can initialize map with:
* rows, cols (creates map filled with zero tiles)
* vector<tile_t>
* vector<vector<tile_t>>
* initializer_list<initializer_list<tile_t>>

Tile/entity getters:
* getTile(location)
    * returns tile_t value at location
* getFormation(location)
    * returns optional Formation* (or nullopt when no formation exists)
* getBuilding(location)
    * returns optional Building* (or nullopt when no building exists)

Path and visibility:
* dijikstra(start, points, cost_function, available_tile_function)
    * returns reachable locations with remaining points
* getVisibleMap(team)
    * builds map that contains only currently visible information for selected team

State update:
* tryMoveFormation(formation, location)
    * moves formation when target tile is valid and movement/merge is possible

## Notes

Map stores entities in two internal containers:
* EntityMap<Formation>
* EntityMap<Building>

Both containers are filtered by team/ownership/location when building team-specific view.

## Example

```cpp
Core::Map map(2, 2, {{1, 2}, {3, 4}});
auto tile = map.getTile(Core::Location(1, 0)); // 2

auto visible = map.getVisibleMap(0);
auto reachable = map.dijikstra(
    Core::Location(0, 0),
    3,
    [](Core::tile_t) { return 1; },
    [](Core::Location) { return true; }
);
```

