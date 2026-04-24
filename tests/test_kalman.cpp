#include <iostream>
#include <cmath>
#include <cstdlib>

#include "filter/kalman.h"

// 简单的测试断言宏
#define TEST_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "FAILED: " << message << " at line " << __LINE__ << std::endl; \
            return 1; \
        } \
    } while(0)

int test_kalman_1d() {
    std::cout << "Testing KalmanFilter1D..." << std::endl;

    filter::KalmanFilter1D kf(0.01, 0.1);

    // 测试初始状态
    TEST_ASSERT(!kf.isInitialized(), "Should not be initialized initially");

    // 处理一些数据
    double values[] = {1.0, 1.1, 0.9, 1.0, 1.05, 0.95, 1.0};
    for (double v : values) {
        kf.process(v);
    }

    TEST_ASSERT(kf.isInitialized(), "Should be initialized after processing");

    // 重置测试
    kf.reset();
    TEST_ASSERT(!kf.isInitialized(), "Should not be initialized after reset");

    std::cout << "  KalmanFilter1D tests passed!" << std::endl;
    return 0;
}

int test_kalman_multi_dim() {
    std::cout << "Testing KalmanFilter (multi-dimensional)..." << std::endl;

    filter::KalmanFilter kf(2, 1);

    TEST_ASSERT(kf.getStateDim() == 2, "State dimension should be 2");
    TEST_ASSERT(kf.getMeasureDim() == 1, "Measure dimension should be 1");
    TEST_ASSERT(!kf.isInitialized(), "Should not be initialized initially");

    // 设置简单的1D跟踪参数
    double A[4] = {1.0, 0.1, 0.0, 1.0};
    double H[2] = {1.0, 0.0};
    double Q[4] = {0.1, 0.0, 0.0, 0.01};
    double R[1] = {0.5};
    double x0[2] = {0.0, 1.0};

    kf.setA(A);
    kf.setH(H);
    kf.setQ(Q);
    kf.setR(R);
    kf.setInitialState(x0);

    // 处理一些观测
    for (int i = 0; i < 10; ++i) {
        double measurement = static_cast<double>(i) + (rand() % 100 - 50) / 100.0;
        kf.predict();
        kf.update(&measurement);
    }

    TEST_ASSERT(kf.isInitialized(), "Should be initialized after update");

    double state[2];
    kf.getState(state);
    TEST_ASSERT(state[0] > 0, "Position should be positive");

    // 测试重置
    kf.reset();
    TEST_ASSERT(!kf.isInitialized(), "Should not be initialized after reset");

    std::cout << "  KalmanFilter tests passed!" << std::endl;
    return 0;
}

int main() {
    std::cout << "=== Running Kalman Filter Tests ===" << std::endl << std::endl;

    srand(42);  // 固定随机种子以便复现

    if (test_kalman_1d() != 0) return 1;
    if (test_kalman_multi_dim() != 0) return 1;

    std::cout << std::endl << "All tests passed!" << std::endl;
    return 0;
}
