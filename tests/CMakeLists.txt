function(add_einherjer_test test_name test_source test_lib label)
    add_executable(${test_name} ${test_source})
    target_compile_features(${test_name} PRIVATE cxx_std_26)
    
    target_link_libraries(${test_name} PRIVATE ${test_lib})
    
    add_test(NAME ${test_name} COMMAND ${test_name} PROPERTIES LABEL ${label})
endfunction()

add_executable(test_tests test_tests.cpp)
target_compile_features(test_tests PRIVATE cxx_std_26)
add_test(NAME test_tests COMMAND test_tests)