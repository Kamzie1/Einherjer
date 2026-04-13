# Building
Building represents a static map entity with owner, team and location.

## Building usage

## Methods

Construction:
* Building()

Identity and position:
* location()
* owner()
* team()
* isOwned(owner)
* inTeam(team)

## Notes

Current implementation defaults:
* owner = 0
* team = 0
* location = (0, 0)

## Example

```cpp
Core::Building b;
if (b.isOwned(0)) {
    // building belongs to owner 0
}
```
