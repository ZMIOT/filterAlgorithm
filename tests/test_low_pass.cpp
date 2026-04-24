#include <iostream>
#include <cmath>

#include "filter/low_pass.h"

#define TEST_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "FAILED: " << message << " at line " << __LINE__ << std::endl; \
            return 1; \
        } \
    } while(0)

int test_low_pass_1() {
    std::cout << "Testing First-Order Low Pass Filter..." << std::endl;

    filter::LowPassFilter1 lpf(1.0);  // alpha = 1.0

    // alpha = 1 应该直接输出输入
    double out = lpf.process(5.0);
    TEST_ASSERT(std::abs(out - 5.0) < 1e-10, "LPF with alpha=1 should output input");

    lpf.reset();

    // 测试恒定输入
    filter::LowPassFilter1 lpf2(0.5);
    for (int i = 0; i < 20; ++i) {
        out = lpf2.process(10.0);
    }
    // 经过足够多步后应该接近输入值
    TEST_ASSERT(std::abs(out - 10.0) < 0.01, "LPF should converge to constant input");

    // 测试alphaFromCutoff
    double alpha = filter::LowPassFilter1::alphaFromCutoff(10.0, 100.0);
    TEST_ASSERT(alpha > 0.0 && alpha <= 1.0, "Alpha should be in (0,1]");

    std::cout << "  First-Order LPF tests passed!" << std::endl;
    return 0;
}

int test_low_pass_2() {
    std::cout << "Testing Second-Order Low Pass Filter..." << std::endl;

    filter::LowPassFilter2 lpf(10.0, 100.0);  // 10Hz cutoff @ 100Hz

    // 测试恒定输入
    for (int i = 0; i < 50; ++i) {
        lpf.process(5.0);
    }
    double out = lpf.process(5.0);
    TEST_ASSERT(std::abs(out - 5.0) < 0.01, "2nd order LPF should converge to constant input");

    lpf.reset();

    // 测试step response
    double first = lpf.process(1.0);
    // 第一步输出应该小于输入（滤波器特性）
    TEST_ASSERT(first < 1.0, "First output should be attenuated");

    std::cout << "  Second-Order LPF tests passed!" << std::endl;
    return 0;
}

int main() {
    std::cout << "=== Running Low Pass Filter Tests ===" << std::endl << std::endl;

    if (test_low_pass_1() != 0) return 1;
    if (test_low_pass_2() != 0) return 1;

    std::cout << std::endl << "All tests passed!" << std::endl;
    return 0;
}
