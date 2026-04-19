function(add_core_unit_test test_name test_source)
    add_executable(${test_name} ${test_source})
    target_compile_features(${test_name} PRIVATE cxx_std_26)
    
    # Link the test to our isolated core library
    target_link_libraries(${test_name} PRIVATE einherjer_core)
    
    add_test(NAME ${test_name} COMMAND ${test_name})
    set_tests_properties(${test_name} PROPERTIES LABELS "core;unit")
endfunction()

add_core_unit_test(core_exceptions_test core_exceptions_test.cpp)
add_core_unit_test(core_location_test location_test.cpp)
add_core_unit_test(core_building_test building_test.cpp)
add_core_unit_test(core_formation_test formation_test.cpp)
add_core_unit_test(core_entity_map_test entity_map_test.cpp)
add_core_unit_test(core_map_test map_test.cpp)