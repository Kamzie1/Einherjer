add_library(einherjer STATIC
    game.cpp
    game.hpp
)

target_compile_features(einherjer PUBLIC cxx_std_26)
target_link_libraries(einherjer PRIVATE einherjer_net einherjer_core einherjer_gui)

target_include_directories(einherjer PUBLIC ${CMAKE_SOURCE_DIR}/src)