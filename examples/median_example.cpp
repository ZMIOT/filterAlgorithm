#include <iostream>
#include <cmath>
#include <cstdlib>
#include <vector>

#include "filter/median_filter.h"

// 生成带脉冲噪声的信号
double generateSignalWithImpulse(double t, double impulse_prob) {
    double signal = std::sin(2.0 * M_PI * 0.1 * t);

    // 随机脉冲噪声
    double r = static_cast<double>(rand()) / RAND_MAX;
    if (r < impulse_prob) {
        // 正脉冲
        return signal + 3.0;
    } else if (r < 2 * impulse_prob) {
        // 负脉冲
        return signal - 3.0;
    }

    // 添加少量随机噪声
    signal += (static_cast<double>(rand()) / RAND_MAX - 0.5) * 0.1;
    return signal;
}

int main() {
    std::cout << "=== Median Filter Examples ===" << std::endl << std::endl;

    const int num_samples = 50;
    const double dt = 0.1;
    const double impulse_prob = 0.1;  // 10%概率产生脉冲

    // 生成测试数据
    std::vector<double> input(num_samples);
    for (int i = 0; i < num_samples; ++i) {
        input[i] = generateSignalWithImpulse(i * dt, impulse_prob);
    }

    // ===== 标准中值滤波 =====
    std::cout << "1. Standard Median Filter (window=5)" << std::endl;
    std::cout << "-------------------------------------" << std::endl;

    filter::MedianFilter mf(5);

    std::cout << "Sample |   Input    | Median Out | Type" << std::endl;
    std::cout << "-------|------------|------------|------" << std::endl;

    for (int i = 0; i < 20; ++i) {
        double output = mf.process(input[i]);

        // 判断是否是异常值
        std::string type = "normal";
        if (std::abs(input[i] - output) > 1.0) {
            type = "IMPULSE";
        }

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(10);
        std::cout << input[i] << " | ";
        std::cout.width(10);
        std::cout << output << " | ";
        std::cout << type << std::endl;
    }

    // ===== 不同窗口大小比较 =====
    std::cout << std::endl;
    std::cout << "2. Different Window Sizes Comparison" << std::endl;
    std::cout << "-------------------------------------" << std::endl;

    filter::MedianFilter mf3(3);
    filter::MedianFilter mf5(5);
    filter::MedianFilter mf7(7);

    std::cout << "Sample |   Input    | Win=3 | Win=5 | Win=7" << std::endl;
    std::cout << "-------|------------|-------|-------|------" << std::endl;

    for (int i = 0; i < 25; ++i) {
        double out3 = mf3.process(input[i]);
        double out5 = mf5.process(input[i]);
        double out7 = mf7.process(input[i]);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(10);
        std::cout << input[i] << " | ";
        std::cout.width(5);
        std::cout << out3 << " | ";
        std::cout.width(5);
        std::cout << out5 << " | ";
        std::cout.width(5);
        std::cout << out7 << std::endl;
    }

    // ===== 自适应中值滤波 =====
    std::cout << std::endl;
    std::cout << "3. Adaptive Median Filter (max window=9)" << std::endl;
    std::cout << "-----------------------------------------" << std::endl;

    // 生成更密集的脉冲噪声
    std::vector<double> noisy_input(num_samples);
    for (int i = 0; i < num_samples; ++i) {
        noisy_input[i] = generateSignalWithImpulse(i * dt, 0.15);
    }

    filter::MedianFilter mf_std(5);
    filter::AdaptiveMedianFilter amf(9, 3);

    std::cout << "Sample |   Input    | Standard | Adaptive" << std::endl;
    std::cout << "-------|------------|----------|----------" << std::endl;

    for (int i = 0; i < 25; ++i) {
        double out_std = mf_std.process(noisy_input[i]);
        double out_adapt = amf.process(noisy_input[i]);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(10);
        std::cout << noisy_input[i] << " | ";
        std::cout.width(8);
        std::cout << out_std << " | ";
        std::cout.width(8);
        std::cout << out_adapt << std::endl;
    }

    // ===== 中值滤波vs移动平均 =====
    std::cout << std::endl;
    std::cout << "4. Median Filter vs Moving Average (impulse noise)" << std::endl;
    std::cout << "---------------------------------------------------" << std::endl;

    // 使用原始带脉冲噪声的数据
    filter::MedianFilter mf_comp(5);
    // 手动实现简单移动平均来比较
    double ma_buffer[5] = {0};
    int ma_index = 0;
    double ma_sum = 0;

    std::cout << "Sample |   Input    | Median | Moving Avg" << std::endl;
    std::cout << "-------|------------|--------|------------" << std::endl;

    for (int i = 0; i < 20; ++i) {
        double med_out = mf_comp.process(input[i]);

        // 简单移动平均
        ma_sum -= ma_buffer[ma_index];
        ma_buffer[ma_index] = input[i];
        ma_sum += ma_buffer[ma_index];
        ma_index = (ma_index + 1) % 5;
        int count = (i < 4) ? (i + 1) : 5;
        double ma_out = ma_sum / count;

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(10);
        std::cout << input[i] << " | ";
        std::cout.width(6);
        std::cout << med_out << " | ";
        std::cout.width(10);
        std::cout << ma_out << std::endl;
    }

    std::cout << std::endl << "Median filter examples completed!" << std::endl;
    std::cout << "Note: Median filter is excellent at removing impulse noise" << std::endl;
    std::cout << "      while preserving edge information better than averaging." << std::endl;

    return 0;
}
