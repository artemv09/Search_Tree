link_libraries(search_tree_containers search_tree_input)

add_executable(search_set set_main.cpp)
add_executable(search_vector vector_main.cpp)
add_executable(search_avl avl_main.cpp)
add_executable(search_btree b_tree_main.cpp)

# foreach(target ...)
#     target_link_libraries(${target} PRIVATE search_tree_containers search_tree_input)
# endforeach()
