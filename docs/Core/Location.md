# Important
If you want to know more about hex grid coordinate systems see: https://www.redblobgames.com/grids/hexagons/

# Location
Location module contains all coordinate helpers for hex-grid logic. It supports normal x,y notation and cubic/axial notation used for distance and neighbour calculations.

## Location usage

### Coordinate systems
Use Location for gameplay operations on map tiles.
Use cubicLocation and axialLocation for conversion and math where hex-grid formulas are simpler.
    
### Validation and conversions
Before using a location as an index or map key, check if it is valid for map dimensions(this.isValid(X, Y)->bool).
If you need distance or direction logic, convert to cubic representation.

## Methods

You can create locations with:
* default constructor
* (x, y) constructor
* cubic constructor

Getters and helpers:
* toInt(cols)
    * returns 1D row-major index for tile storage(in this way tiles are stored in Map)
* isValid(maxX, maxY)
    * checks if location is inside map bounds
* neighbours
    * returns 6 adjacent hexes
* inRange
    * checks if location is inside provided span
* toCubic
    * converts x,y notation to cubic
* cubicToLocation
    * converts cubic notation to x,y

Direction helpers:
* all_directions
* rotate_direction
* get_opposite_direction

Global functions:
* set_neighbours
* get_neighbours
* are_neighbours
* distance

## Notes

Hash for Location is defined in std namespace, so Location can be used in unordered_map.

## Example

```cpp
Core::Location a(2, 2);
Core::Location b(3, 2);

if (Core::are_neighbours(a, b)) {
    auto d = Core::distance(a, b); // 1
}

for (const auto &n : a.neighbours()) {
    // process 6 adjacent tiles
}
```
