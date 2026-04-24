#include <iostream>
#include <cmath>
#include <cstdlib>
#include <vector>

#include "filter/moving_average.h"

// 生成测试信号
double generateSignal(double t) {
    // 基础信号 + 高频噪声
    double signal = std::sin(2.0 * M_PI * 0.05 * t);  // 低频正弦
    double noise = (static_cast<double>(rand()) / RAND_MAX - 0.5) * 0.5;
    return signal + noise;
}

int main() {
    std::cout << "=== Moving Average Filter Examples ===" << std::endl << std::endl;

    const int num_samples = 50;
    const double dt = 0.1;

    // 生成测试数据
    std::vector<double> time(num_samples);
    std::vector<double> input(num_samples);
    for (int i = 0; i < num_samples; ++i) {
        time[i] = i * dt;
        input[i] = generateSignal(time[i]);
    }

    // ===== 简单移动平均 =====
    std::cout << "1. Simple Moving Average (window=5)" << std::endl;
    std::cout << "------------------------------------" << std::endl;

    filter::MovingAverage sma(5);

    std::cout << "Sample |   Input   |  SMA Output  | Filled Count" << std::endl;
    std::cout << "-------|-----------|--------------|-------------" << std::endl;

    for (int i = 0; i < 15; ++i) {
        double output = sma.process(input[i]);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(9);
        std::cout << input[i] << " | ";
        std::cout.width(12);
        std::cout << output << " | ";
        std::cout.width(11);
        std::cout << sma.getFilledCount() << std::endl;
    }

    sma.reset();

    // ===== 加权移动平均 =====
    std::cout << std::endl;
    std::cout << "2. Weighted Moving Average (linear weights)" << std::endl;
    std::cout << "--------------------------------------------" << std::endl;

    filter::WeightedMovingAverage wma(5);  // 默认线性权重

    std::cout << "Sample |   Input   |  WMA Output" << std::endl;
    std::cout << "-------|-----------|-------------" << std::endl;

    for (int i = 0; i < 15; ++i) {
        double output = wma.process(input[i]);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(9);
        std::cout << input[i] << " | ";
        std::cout.width(11);
        std::cout << output << std::endl;
    }

    // ===== 指数移动平均 =====
    std::cout << std::endl;
    std::cout << "3. Exponential Moving Average (alpha=0.3)" << std::endl;
    std::cout << "------------------------------------------" << std::endl;

    filter::ExponentialMovingAverage ema(0.3);

    std::cout << "Sample |   Input   |  EMA Output" << std::endl;
    std::cout << "-------|-----------|-------------" << std::endl;

    for (int i = 0; i < 15; ++i) {
        double output = ema.process(input[i]);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(9);
        std::cout << input[i] << " | ";
        std::cout.width(11);
        std::cout << output << std::endl;
    }

    // 比较不同alpha值的影响
    std::cout << std::endl;
    std::cout << "4. Comparison of Different Alpha Values" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    filter::ExponentialMovingAverage ema_fast(0.5);   // 快速响应
    filter::ExponentialMovingAverage ema_slow(0.1);   // 平滑但延迟

    std::cout << "Sample |   Input   | EMA(a=0.5) | EMA(a=0.1)" << std::endl;
    std::cout << "-------|-----------|------------|------------" << std::endl;

    for (int i = 0; i < 20; ++i) {
        double out_fast = ema_fast.process(input[i]);
        double out_slow = ema_slow.process(input[i]);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(9);
        std::cout << input[i] << " | ";
        std::cout.width(10);
        std::cout << out_fast << " | ";
        std::cout.width(10);
        std::cout << out_slow << std::endl;
    }

    std::cout << std::endl << "Moving average examples completed!" << std::endl;

    return 0;
}
