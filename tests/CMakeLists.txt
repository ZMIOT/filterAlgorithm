cmake_minimum_required(VERSION 3.14)

# 简单的测试框架（可以替换为Google Test）
add_executable(test_kalman test_kalman.cpp)
target_link_libraries(test_kalman PRIVATE filter)

add_executable(test_moving_average test_moving_average.cpp)
target_link_libraries(test_moving_average PRIVATE filter)

add_executable(test_low_pass test_low_pass.cpp)
target_link_libraries(test_low_pass PRIVATE filter)

add_executable(test_median test_median.cpp)
target_link_libraries(test_median PRIVATE filter)

# 添加测试
add_test(NAME KalmanTest COMMAND test_kalman)
add_test(NAME MovingAverageTest COMMAND test_moving_average)
add_test(NAME LowPassTest COMMAND test_low_pass)
add_test(NAME MedianTest COMMAND test_median)
