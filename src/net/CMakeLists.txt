add_library(einherjer_net STATIC
   NetworkManager.cpp
   packets/Move.cpp
)

target_compile_features(einherjer_net PUBLIC cxx_std_26)
target_include_directories(einherjer_net PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(einherjer_net PUBLIC einherjer_core SFML::Network)