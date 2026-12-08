add_executable(search_tree_tests
    b_tree_test.cpp
    command_runner_test.cpp
    container_contract_test.cpp
    input_test.cpp
    set_adapter_test.cpp
    sorted_vector_test.cpp
    awl_tree_test.cpp
)

target_link_libraries(search_tree_tests PRIVATE
    search_tree_containers search_tree_input GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(search_tree_tests)
