cmake_minimum_required(VERSION 3.28)
project(Einherjer)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 1. Fetch Third-Party Libraries globally
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_subdirectory(src/core)
add_subdirectory(src/gui)
add_subdirectory(src/net)
add_subdirectory(src/game)

add_executable(main src/main.cpp)
target_compile_features(main PRIVATE cxx_std_26)

target_link_libraries(main PRIVATE einherjer)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)