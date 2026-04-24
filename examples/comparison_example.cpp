#include <iostream>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <iomanip>

#include "filter/kalman.h"
#include "filter/moving_average.h"
#include "filter/low_pass.h"
#include "filter/median_filter.h"

// 生成复合噪声信号：高斯噪声 + 脉冲噪声 + 高频噪声
double generateCompositeNoiseSignal(double t) {
    double signal = std::sin(2.0 * M_PI * 0.1 * t);

    // 高斯噪声
    double gaussian_noise = (static_cast<double>(rand()) / RAND_MAX - 0.5) * 0.3;

    // 高频噪声
    double high_freq_noise = 0.2 * std::sin(2.0 * M_PI * 5.0 * t);

    // 脉冲噪声 (5% 概率)
    double r = static_cast<double>(rand()) / RAND_MAX;
    double impulse_noise = 0.0;
    if (r < 0.05) impulse_noise = 2.0;
    else if (r < 0.10) impulse_noise = -2.0;

    return signal + gaussian_noise + high_freq_noise + impulse_noise;
}

int main() {
    std::cout << "=== Filter Algorithm Comparison ===" << std::endl << std::endl;

    const int num_samples = 100;
    const double dt = 0.1;

    // 生成测试信号
    std::vector<double> input(num_samples);
    std::vector<double> ground_truth(num_samples);
    for (int i = 0; i < num_samples; ++i) {
        double t = i * dt;
        input[i] = generateCompositeNoiseSignal(t);
        ground_truth[i] = std::sin(2.0 * M_PI * 0.1 * t);
    }

    // 创建各种滤波器
    filter::KalmanFilter1D kf(0.01, 0.1);
    filter::MovingAverage ma(10);
    filter::ExponentialMovingAverage ema(0.2);
    filter::LowPassFilter1 lpf1;
    lpf1.setCutoffFrequency(0.5, 10.0);  // 0.5Hz @ 10Hz 采样
    filter::MedianFilter mf(5);

    // 输出表头
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Time |  Input  |  Truth  | Kalman | MovAvg |  EMA   | LowPass | Median" << std::endl;
    std::cout << "-----|---------|---------|--------|--------|--------|---------|--------" << std::endl;

    // 处理数据
    for (int i = 0; i < num_samples; i += 5) {
        double kf_out = kf.process(input[i]);
        double ma_out = ma.process(input[i]);
        double ema_out = ema.process(input[i]);
        double lpf_out = lpf1.process(input[i]);
        double mf_out = mf.process(input[i]);

        std::cout.width(4);
        std::cout << i * dt << " | ";
        std::cout.width(7);
        std::cout << input[i] << " | ";
        std::cout.width(7);
        std::cout << ground_truth[i] << " | ";
        std::cout.width(6);
        std::cout << kf_out << " | ";
        std::cout.width(6);
        std::cout << ma_out << " | ";
        std::cout.width(6);
        std::cout << ema_out << " | ";
        std::cout.width(7);
        std::cout << lpf_out << " | ";
        std::cout.width(6);
        std::cout << mf_out << std::endl;
    }

    // 计算统计指标
    std::cout << std::endl << "=== Performance Statistics (RMSE) ===" << std::endl;
    std::cout << "------------------------------------" << std::endl;

    // 重置滤波器
    kf.reset();
    ma.reset();
    ema.reset();
    lpf1.reset();
    mf.reset();

    double rmse_kf = 0, rmse_ma = 0, rmse_ema = 0, rmse_lpf = 0, rmse_mf = 0;
    int skip = 10;  // 跳过初始瞬态

    for (int i = 0; i < num_samples; ++i) {
        double kf_out = kf.process(input[i]);
        double ma_out = ma.process(input[i]);
        double ema_out = ema.process(input[i]);
        double lpf_out = lpf1.process(input[i]);
        double mf_out = mf.process(input[i]);

        if (i >= skip) {
            double error = ground_truth[i];
            rmse_kf += (kf_out - error) * (kf_out - error);
            rmse_ma += (ma_out - error) * (ma_out - error);
            rmse_ema += (ema_out - error) * (ema_out - error);
            rmse_lpf += (lpf_out - error) * (lpf_out - error);
            rmse_mf += (mf_out - error) * (mf_out - error);
        }
    }

    int count = num_samples - skip;
    std::cout << "Kalman Filter (1D):  " << std::sqrt(rmse_kf / count) << std::endl;
    std::cout << "Moving Average (10): " << std::sqrt(rmse_ma / count) << std::endl;
    std::cout << "Exponential MA:      " << std::sqrt(rmse_ema / count) << std::endl;
    std::cout << "Low Pass Filter:     " << std::sqrt(rmse_lpf / count) << std::endl;
    std::cout << "Median Filter (5):   " << std::sqrt(rmse_mf / count) << std::endl;

    std::cout << std::endl << "=== Filter Characteristics ===" << std::endl;
    std::cout << "-----------------------------" << std::endl;
    std::cout << "Kalman Filter:   Best for Gaussian noise, requires noise model" << std::endl;
    std::cout << "Moving Average:  Simple, effective for random noise, introduces lag" << std::endl;
    std::cout << "Exponential MA:  Low memory, adjustable response speed" << std::endl;
    std::cout << "Low Pass Filter: Good for high-frequency noise removal" << std::endl;
    std::cout << "Median Filter:   Best for impulse/salt-pepper noise" << std::endl;

    return 0;
}
