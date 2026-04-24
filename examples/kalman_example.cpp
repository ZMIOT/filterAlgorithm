#include <iostream>
#include <cmath>
#include <cstdlib>

#include "filter/kalman.h"

// 生成带噪声的正弦信号
double generateNoisySignal(double t, double noise_level) {
    double signal = std::sin(2.0 * M_PI * 0.1 * t);  // 0.1Hz正弦波
    double noise = (static_cast<double>(rand()) / RAND_MAX - 0.5) * 2.0 * noise_level;
    return signal + noise;
}

int main() {
    std::cout << "=== Kalman Filter Example ===" << std::endl << std::endl;

    // ===== 1D卡尔曼滤波示例 =====
    std::cout << "1. One-Dimensional Kalman Filter" << std::endl;
    std::cout << "---------------------------------" << std::endl;

    filter::KalmanFilter1D kf1d(0.01, 0.1);  // 过程噪声Q=0.01, 观测噪声R=0.1
    kf1d.setInitialState(0.0, 1.0);

    std::cout << "Sample | Input (noisy) | Output (filtered)" << std::endl;
    std::cout << "-------|---------------|------------------" << std::endl;

    for (int i = 0; i < 20; ++i) {
        double t = i * 0.1;
        double measurement = generateNoisySignal(t, 0.3);
        double filtered = kf1d.process(measurement);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(13);
        std::cout << measurement << " | ";
        std::cout.width(17);
        std::cout << filtered << std::endl;
    }

    // ===== 多维卡尔曼滤波示例（简单运动模型） =====
    std::cout << std::endl;
    std::cout << "2. Multi-Dimensional Kalman Filter (Position Tracking)" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 状态: [position, velocity]'
    // 观测: [position]'
    filter::KalmanFilter kf(2, 1);

    // 时间步长
    double dt = 0.1;

    // 设置状态转移矩阵 A = [[1, dt], [0, 1]]
    double A[4] = {1.0, dt, 0.0, 1.0};
    kf.setA(A);

    // 设置观测矩阵 H = [1, 0]
    double H[2] = {1.0, 0.0};
    kf.setH(H);

    // 设置过程噪声 Q
    double Q[4] = {0.1, 0.0, 0.0, 0.01};
    kf.setQ(Q);

    // 设置观测噪声 R
    double R[1] = {0.5};
    kf.setR(R);

    // 初始状态 [position=0, velocity=1]
    double x0[2] = {0.0, 1.0};
    kf.setInitialState(x0);

    std::cout << "Time | Measured Pos | Estimated Pos | Estimated Vel" << std::endl;
    std::cout << "-----|--------------|---------------|----------------" << std::endl;

    for (int i = 0; i < 30; ++i) {
        double t = i * dt;
        // 真实位置：匀速运动 + 少量加速度变化
        double true_pos = t + 0.05 * t * t;
        double measurement = true_pos + (static_cast<double>(rand()) / RAND_MAX - 0.5) * 0.5;

        kf.predict();
        kf.update(&measurement);

        double state[2];
        kf.getState(state);

        std::cout.width(4);
        std::cout << t << " | ";
        std::cout.width(12);
        std::cout << measurement << " | ";
        std::cout.width(13);
        std::cout << state[0] << " | ";
        std::cout.width(15);
        std::cout << state[1] << std::endl;
    }

    std::cout << std::endl << "Kalman filter examples completed!" << std::endl;

    return 0;
}
