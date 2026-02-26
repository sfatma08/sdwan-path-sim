add_executable(test_policy test_policy.cpp)
target_link_libraries(test_policy PRIVATE sdwan_lib)
add_test(NAME test_policy COMMAND test_policy)

add_executable(test_simulator test_simulator.cpp)
target_link_libraries(test_simulator PRIVATE sdwan_lib)
add_test(NAME test_simulator COMMAND test_simulator)
