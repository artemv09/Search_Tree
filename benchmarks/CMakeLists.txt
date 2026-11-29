add_executable(benchmark_mixed benchmark_mixed.cpp)
target_link_libraries(benchmark_mixed PRIVATE search_tree_containers benchmark::benchmark CLI11::CLI11)
