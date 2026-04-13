cmake_minimum_required(VERSION 3.28)
project(Einherjer)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(CTest)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(main src/main.cpp)
target_compile_features(main PRIVATE cxx_std_26)
target_link_libraries(main PRIVATE SFML::Graphics)

if(BUILD_TESTING)
    add_library(einherjer_core STATIC
        src/core/map/Location.cpp
        src/core/units/Building.cpp
        src/core/units/Formation.cpp
        src/core/map/Map.cpp
    )
    target_compile_features(einherjer_core PUBLIC cxx_std_26)
    target_include_directories(einherjer_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

    function(add_core_unit_test test_name test_source)
        add_executable(${test_name} ${test_source})
        target_compile_features(${test_name} PRIVATE cxx_std_26)
        target_link_libraries(${test_name} PRIVATE einherjer_core)
        add_test(NAME ${test_name} COMMAND ${test_name})
        set_tests_properties(${test_name} PROPERTIES LABELS "core;unit")
    endfunction()

    add_core_unit_test(core_exceptions_test tests/core_exceptions_test.cpp)
    add_core_unit_test(core_location_test tests/location_test.cpp)
    add_core_unit_test(core_building_test tests/building_test.cpp)
    add_core_unit_test(core_formation_test tests/formation_test.cpp)
    add_core_unit_test(core_entity_map_test tests/entity_map_test.cpp)
    add_core_unit_test(core_map_test tests/map_test.cpp)
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
