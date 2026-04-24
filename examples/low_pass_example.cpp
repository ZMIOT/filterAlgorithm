#include <iostream>
#include <cmath>
#include <cstdlib>
#include <vector>

#include "filter/low_pass.h"

// 生成带高频噪声的信号
double generateNoisySignal(double t, double signal_freq, double noise_freq) {
    double signal = std::sin(2.0 * M_PI * signal_freq * t);
    double noise = 0.3 * std::sin(2.0 * M_PI * noise_freq * t);
    double random_noise = (static_cast<double>(rand()) / RAND_MAX - 0.5) * 0.1;
    return signal + noise + random_noise;
}

int main() {
    std::cout << "=== Low Pass Filter Examples ===" << std::endl << std::endl;

    const double sample_rate = 100.0;  // 100 Hz
    const double dt = 1.0 / sample_rate;
    const int num_samples = 200;

    // 信号参数：有用信号1Hz，噪声10Hz
    const double signal_freq = 1.0;
    const double noise_freq = 10.0;

    std::cout << "Signal: " << signal_freq << "Hz sine wave" << std::endl;
    std::cout << "Noise: " << noise_freq << "Hz high frequency + random" << std::endl;
    std::cout << "Sample rate: " << sample_rate << "Hz" << std::endl;
    std::cout << std::endl;

    // ===== 一阶低通滤波器 =====
    std::cout << "1. First-Order Low Pass Filter" << std::endl;
    std::cout << "-------------------------------" << std::endl;

    // 使用不同截止频率
    filter::LowPassFilter1 lpf1_1hz(0);  // 将在后面设置
    lpf1_1hz.setCutoffFrequency(1.0, sample_rate);  // 1Hz截止

    filter::LowPassFilter1 lpf1_5hz;
    lpf1_5hz.setCutoffFrequency(5.0, sample_rate);  // 5Hz截止

    std::cout << "Cutoff 1Hz: alpha = " << lpf1_1hz.getAlpha() << std::endl;
    std::cout << "Cutoff 5Hz: alpha = " << lpf1_5hz.getAlpha() << std::endl;
    std::cout << std::endl;

    std::cout << "Time |    Input    | LPF(1Hz) | LPF(5Hz)" << std::endl;
    std::cout << "-----|-------------|----------|----------" << std::endl;

    for (int i = 0; i < 100; i += 5) {
        double t = i * dt;
        double input = generateNoisySignal(t, signal_freq, noise_freq);
        double out1 = lpf1_1hz.process(input);
        double out5 = lpf1_5hz.process(input);

        std::cout.width(4);
        std::cout << t << " | ";
        std::cout.width(11);
        std::cout << input << " | ";
        std::cout.width(8);
        std::cout << out1 << " | ";
        std::cout.width(8);
        std::cout << out5 << std::endl;
    }

    // ===== 二阶低通滤波器 =====
    std::cout << std::endl;
    std::cout << "2. Second-Order Butterworth Low Pass Filter" << std::endl;
    std::cout << "--------------------------------------------" << std::endl;

    filter::LowPassFilter2 lpf2(2.0, sample_rate);  // 2Hz截止

    lpf1_1hz.reset();
    lpf2.reset();

    std::cout << "Comparing 1st order vs 2nd order (cutoff ~2Hz)" << std::endl;
    std::cout << std::endl;
    std::cout << "Time |    Input    | 1st Order | 2nd Order" << std::endl;
    std::cout << "-----|-------------|-----------|------------" << std::endl;

    for (int i = 0; i < 100; i += 5) {
        double t = i * dt;
        double input = generateNoisySignal(t, signal_freq, noise_freq);
        double out1 = lpf1_1hz.process(input);
        double out2 = lpf2.process(input);

        std::cout.width(4);
        std::cout << t << " | ";
        std::cout.width(11);
        std::cout << input << " | ";
        std::cout.width(9);
        std::cout << out1 << " | ";
        std::cout.width(10);
        std::cout << out2 << std::endl;
    }

    // ===== 阶跃响应测试 =====
    std::cout << std::endl;
    std::cout << "3. Step Response Comparison" << std::endl;
    std::cout << "----------------------------" << std::endl;

    filter::LowPassFilter1 lpf_step1(0.2);
    filter::LowPassFilter2 lpf_step2(10.0, 100.0);  // 10Hz @ 100Hz

    std::cout << "Step response (0 -> 1 at t=0)" << std::endl;
    std::cout << std::endl;
    std::cout << "Sample | 1st Order | 2nd Order" << std::endl;
    std::cout << "-------|-----------|------------" << std::endl;

    for (int i = 0; i < 30; ++i) {
        double input = 1.0;  // 阶跃输入
        double out1 = lpf_step1.process(input);
        double out2 = lpf_step2.process(input);

        std::cout.width(6);
        std::cout << i << " | ";
        std::cout.width(9);
        std::cout << out1 << " | ";
        std::cout.width(10);
        std::cout << out2 << std::endl;
    }

    std::cout << std::endl << "Low pass filter examples completed!" << std::endl;

    return 0;
}
