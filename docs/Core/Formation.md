# Formation
Formation represents a movable group of units with shared owner, team, vision and map location.

## Formation usage

### Split and merge workflow
Formations can be merged when capacity allows.
They can also split selected unit slots into another formation.

## Methods

Construction:
* Formation()
* Formation(copy)

Identity and position:
* location()
* owner()
* team()
* isOwned(owner)
* inTeam(team)
* atLocation(location)
* move(location)

Visibility support:
* vision()
* getVisibilityCost(tile)

Composition operations:
* canAdd(other)
* addUnits(other)
* canSplit(indices)
* trySplitUnit(indices, out_formation)
* operator+
* operator+=

## Notes

Current implementation defaults:
* owner = 0
* team = 0
* location = (0, 0)
* vision = 10

Capacity is fixed with CAPACITY = 7.

## Example

```cpp
Core::Formation f;
f.move(Core::Location(1, 2));

Core::Formation g;
if (f.canAdd(g)) {
    f += g;
}
```
