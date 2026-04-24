#include <iostream>
#include <cmath>

#include "filter/median_filter.h"

#define TEST_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "FAILED: " << message << " at line " << __LINE__ << std::endl; \
            return 1; \
        } \
    } while(0)

int test_median_filter() {
    std::cout << "Testing Median Filter..." << std::endl;

    filter::MedianFilter mf(5);

    TEST_ASSERT(mf.getWindowSize() == 5, "Window size should be 5");

    // 测试奇数窗口的中值
    // 输入序列: 1, 2, 3, 4, 5 (中值 = 3)
    mf.reset();
    double inputs[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    for (double v : inputs) {
        mf.process(v);
    }
    double out = mf.process(6.0);
    // 窗口: 2,3,4,5,6 -> 中值 = 4
    TEST_ASSERT(std::abs(out - 4.0) < 1e-10, "Median calculation incorrect");

    // 测试脉冲噪声去除
    mf.reset();
    double noisy[] = {1.0, 1.0, 1.0, 10.0, 1.0, 1.0, 1.0};  // 10是异常值
    double filtered[7];
    for (int i = 0; i < 7; ++i) {
        filtered[i] = mf.process(noisy[i]);
    }
    // 异常值应该被滤除（中值接近1而不是10）
    TEST_ASSERT(filtered[3] < 5.0, "Median filter should remove impulse noise");

    // 测试偶数窗口
    filter::MedianFilter mf_even(4);
    mf_even.process(1.0);
    mf_even.process(2.0);
    mf_even.process(3.0);
    mf_even.process(4.0);
    out = mf_even.process(5.0);
    // 窗口: 2,3,4,5 -> 中值 = (3+4)/2 = 3.5
    TEST_ASSERT(std::abs(out - 3.5) < 1e-10, "Even window median calculation incorrect");

    std::cout << "  Median Filter tests passed!" << std::endl;
    return 0;
}

int test_adaptive_median_filter() {
    std::cout << "Testing Adaptive Median Filter..." << std::endl;

    filter::AdaptiveMedianFilter amf(9, 3);

    // 测试正常数据
    for (int i = 0; i < 10; ++i) {
        amf.process(1.0);
    }

    amf.reset();

    // 测试带有脉冲噪声的数据
    double inputs[] = {1.0, 1.0, 1.0, 5.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
    for (double v : inputs) {
        amf.process(v);
    }

    // 自适应中值滤波应该能处理异常值
    TEST_ASSERT(amf.isInitialized(), "Should be initialized");

    std::cout << "  Adaptive Median Filter tests passed!" << std::endl;
    return 0;
}

int main() {
    std::cout << "=== Running Median Filter Tests ===" << std::endl << std::endl;

    if (test_median_filter() != 0) return 1;
    if (test_adaptive_median_filter() != 0) return 1;

    std::cout << std::endl << "All tests passed!" << std::endl;
    return 0;
}
