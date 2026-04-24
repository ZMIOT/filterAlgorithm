cmake_minimum_required(VERSION 3.14)

# 示例程序
add_executable(example_kalman kalman_example.cpp)
target_link_libraries(example_kalman PRIVATE filter)

add_executable(example_moving_average moving_average_example.cpp)
target_link_libraries(example_moving_average PRIVATE filter)

add_executable(example_low_pass low_pass_example.cpp)
target_link_libraries(example_low_pass PRIVATE filter)

add_executable(example_median median_example.cpp)
target_link_libraries(example_median PRIVATE filter)

add_executable(example_comparison comparison_example.cpp)
target_link_libraries(example_comparison PRIVATE filter)
