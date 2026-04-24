#ifndef MOVING_AVERAGE_H
#define MOVING_AVERAGE_H

#include "filter_base.h"

namespace filter {

/**
 * @brief 简单移动平均滤波器
 *
 * 对最近N个样本取算术平均
 */
class MovingAverage : public SisoFilter {
public:
    /**
     * @brief 构造函数
     * @param window_size 窗口大小 N
     */
    explicit MovingAverage(int window_size = 10);

    /**
     * @brief 析构函数
     */
    ~MovingAverage();

    /**
     * @brief 禁止拷贝
     */
    MovingAverage(const MovingAverage&) = delete;
    MovingAverage& operator=(const MovingAverage&) = delete;

    /**
     * @brief 允许移动
     */
    MovingAverage(MovingAverage&& other) noexcept;
    MovingAverage& operator=(MovingAverage&& other) noexcept;

    /**
     * @brief 设置窗口大小
     * @note 这会重置滤波器
     */
    void setWindowSize(int window_size);

    /**
     * @brief 获取窗口大小
     */
    int getWindowSize() const { return window_size_; }

    /**
     * @brief 获取当前已填充的样本数
     */
    int getFilledCount() const { return filled_count_; }

    // SisoFilter接口实现
    double process(double input) override;
    void reset() override;
    bool isInitialized() const override { return window_size_ > 0; }

private:
    int window_size_;
    int index_;
    int filled_count_;
    double sum_;
    double* buffer_;
};

/**
 * @brief 加权移动平均滤波器
 *
 * 允许为不同位置的样本设置不同权重
 */
class WeightedMovingAverage : public SisoFilter {
public:
    /**
     * @brief 构造函数
     * @param window_size 窗口大小
     * @param weights 权重数组（从最新到最旧），如果为nullptr则使用线性权重
     */
    WeightedMovingAverage(int window_size = 10, const double* weights = nullptr);

    /**
     * @brief 析构函数
     */
    ~WeightedMovingAverage();

    /**
     * @brief 禁止拷贝
     */
    WeightedMovingAverage(const WeightedMovingAverage&) = delete;
    WeightedMovingAverage& operator=(const WeightedMovingAverage&) = delete;

    /**
     * @brief 允许移动
     */
    WeightedMovingAverage(WeightedMovingAverage&& other) noexcept;
    WeightedMovingAverage& operator=(WeightedMovingAverage&& other) noexcept;

    /**
     * @brief 设置权重
     * @param weights 权重数组，长度必须等于窗口大小
     */
    void setWeights(const double* weights);

    // SisoFilter接口实现
    double process(double input) override;
    void reset() override;
    bool isInitialized() const override { return window_size_ > 0; }

private:
    int window_size_;
    int index_;
    int filled_count_;
    double weight_sum_;
    double* buffer_;
    double* weights_;
};

/**
 * @brief 指数移动平均滤波器 (EMA)
 *
 * 对历史数据赋予指数递减的权重
 * y[n] = alpha * x[n] + (1-alpha) * y[n-1]
 */
class ExponentialMovingAverage : public SisoFilter {
public:
    /**
     * @brief 构造函数
     * @param alpha 平滑因子，范围 (0, 1]，越接近1响应越快
     */
    explicit ExponentialMovingAverage(double alpha = 0.3);

    /**
     * @brief 根据窗口大小计算alpha值
     * @param window_size 等效窗口大小
     * @return alpha = 2 / (window_size + 1)
     */
    static double alphaFromWindowSize(int window_size);

    /**
     * @brief 设置平滑因子
     */
    void setAlpha(double alpha);

    /**
     * @brief 获取平滑因子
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

} // namespace filter

#endif // MOVING_AVERAGE_H
