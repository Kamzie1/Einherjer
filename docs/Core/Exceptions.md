# Exceptions
Core exceptions provide a small custom error hierarchy used by core logic.

## Exception usage

### Base exception
Core::error stores a string message and exposes it through what().

### Domain exception
Core::incorrectLocation extends Core::error and is used for invalid cubic coordinates where q + r + s != 0.

## Types

* error
    * generic core exception with message
* incorrectLocation
    * map/location specific validation exception

## Notes

Location conversion code throws incorrectLocation when cubic invariants are broken.

## Example

```cpp
try {
    Core::cubicLocation bad(1, 1, 1);
} catch (const Core::incorrectLocation &e) {
    // handle invalid cubic coordinates
}
```
