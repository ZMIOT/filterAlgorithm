#ifndef LOW_PASS_H
#define LOW_PASS_H

#include "filter_base.h"

namespace filter {

/**
 * @brief 一阶低通滤波器
 *
 * 差分方程: y[n] = alpha * x[n] + (1-alpha) * y[n-1]
 * 其中 alpha = 1 / (1 + 1/(2*pi*fc*Ts))
 *
 * 或等效为: y[n] = y[n-1] + alpha * (x[n] - y[n-1])
 */
class LowPassFilter1 : public SisoFilter {
public:
    /**
     * @brief 构造函数 - 直接指定alpha
     * @param alpha 平滑系数，范围 (0, 1]
     */
    explicit LowPassFilter1(double alpha = 0.2);

    /**
     * @brief 根据截止频率和采样率计算alpha
     * @param cutoff_freq 截止频率 (Hz)
     * @param sample_rate 采样率 (Hz)
     * @return 对应的alpha值
     */
    static double alphaFromCutoff(double cutoff_freq, double sample_rate);

    /**
     * @brief 设置截止频率
     * @param cutoff_freq 截止频率 (Hz)
     * @param sample_rate 采样率 (Hz)
     */
    void setCutoffFrequency(double cutoff_freq, double sample_rate);

    /**
     * @brief 设置alpha值
     */
    void setAlpha(double alpha);

    /**
     * @brief 获取alpha值
     */
    double getAlpha() const { return alpha_; }

    // SisoFilter接口实现
    double process(double input) override;
    void reset() override;
    bool isInitialized() const override { return true; }

private:
    double alpha_;
    double output_;
    bool first_sample_;
};

/**
 * @brief 二阶低通滤波器（Butterworth）
 *
 * 使用双线性变换设计的二阶Butterworth低通滤波器
 */
class LowPassFilter2 : public SisoFilter {
public:
    /**
     * @brief 构造函数
     * @param cutoff_freq 截止频率 (Hz)
     * @param sample_rate 采样率 (Hz)
     */
    LowPassFilter2(double cutoff_freq = 10.0, double sample_rate = 100.0);

    /**
     * @brief 设置滤波器参数
     * @param cutoff_freq 截止频率 (Hz)
     * @param sample_rate 采样率 (Hz)
     */
    void setParameters(double cutoff_freq, double sample_rate);

    // SisoFilter接口实现
    double process(double input) override;
    void reset() override;
    bool isInitialized() const override { return true; }

private:
    void calculateCoefficients();

    double cutoff_freq_;
    double sample_rate_;

    // 系数
    double a0_, a1_, a2_;  // 输出系数
    double b0_, b1_, b2_;  // 输入系数

    // 状态
    double x1_, x2_;  // 历史输入
    double y1_, y2_;  // 历史输出
};

} // namespace filter

#endif // LOW_PASS_H
