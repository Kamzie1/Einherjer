add_library(einherjer_core STATIC
    map/Location.cpp
    map/Map.cpp
    map/FormationMap.cpp
    units/Building.cpp
    units/Formation.cpp
)

target_compile_features(einherjer_core PUBLIC cxx_std_26)

target_include_directories(einherjer_core PUBLIC ${CMAKE_SOURCE_DIR}/src)