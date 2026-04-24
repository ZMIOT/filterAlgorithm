#include <iostream>
#include <cmath>

#include "filter/moving_average.h"

#define TEST_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "FAILED: " << message << " at line " << __LINE__ << std::endl; \
            return 1; \
        } \
    } while(0)

int test_simple_moving_average() {
    std::cout << "Testing Simple Moving Average..." << std::endl;

    filter::MovingAverage ma(5);

    TEST_ASSERT(ma.getWindowSize() == 5, "Window size should be 5");
    TEST_ASSERT(ma.getFilledCount() == 0, "Filled count should be 0 initially");

    // 测试恒定输入
    for (int i = 0; i < 10; ++i) {
        double output = ma.process(1.0);
        TEST_ASSERT(std::abs(output - 1.0) < 1e-10, "Constant input should give constant output");
    }

    ma.reset();
    TEST_ASSERT(ma.getFilledCount() == 0, "Filled count should be 0 after reset");

    // 测试线性增长输入
    double sum = 0;
    for (int i = 1; i <= 5; ++i) {
        double output = ma.process(static_cast<double>(i));
        sum += i;
        TEST_ASSERT(std::abs(output - sum / i) < 1e-10, "Average calculation incorrect");
    }

    // 窗口填满后
    double output = ma.process(6.0);
    // 缓冲区: 2,3,4,5,6 -> avg = 20/5 = 4
    TEST_ASSERT(std::abs(output - 4.0) < 1e-10, "Sliding window average incorrect");

    std::cout << "  Simple Moving Average tests passed!" << std::endl;
    return 0;
}

int test_exponential_moving_average() {
    std::cout << "Testing Exponential Moving Average..." << std::endl;

    filter::ExponentialMovingAverage ema(1.0);  // alpha = 1.0

    // alpha = 1 应该直接输出输入
    double out = ema.process(5.0);
    TEST_ASSERT(std::abs(out - 5.0) < 1e-10, "EMA with alpha=1 should output input");

    ema.reset();

    // 测试step response
    filter::ExponentialMovingAverage ema2(0.5);
    double values[] = {0, 1, 1, 1, 1};
    double prev = 0;
    for (double v : values) {
        out = ema2.process(v);
        // y[n] = 0.5 * x[n] + 0.5 * y[n-1]
        double expected = 0.5 * v + 0.5 * prev;
        TEST_ASSERT(std::abs(out - expected) < 1e-10, "EMA calculation incorrect");
        prev = out;
    }

    // 测试alphaFromWindowSize
    double alpha = filter::ExponentialMovingAverage::alphaFromWindowSize(9);
    TEST_ASSERT(std::abs(alpha - 0.2) < 1e-10, "Alpha from window size calculation incorrect");

    std::cout << "  Exponential Moving Average tests passed!" << std::endl;
    return 0;
}

int main() {
    std::cout << "=== Running Moving Average Tests ===" << std::endl << std::endl;

    if (test_simple_moving_average() != 0) return 1;
    if (test_exponential_moving_average() != 0) return 1;

    std::cout << std::endl << "All tests passed!" << std::endl;
    return 0;
}
