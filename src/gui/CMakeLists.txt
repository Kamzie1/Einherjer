add_library(einherjer_gui STATIC
   Map.cpp 
   MapCamera.cpp
   Formation.cpp
)

target_compile_features(einherjer_gui PUBLIC cxx_std_26)
target_include_directories(einherjer_gui PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(einherjer_gui PUBLIC einherjer_core SFML::Graphics)