#ifndef MEDIAN_FILTER_H
#define MEDIAN_FILTER_H

#include "filter_base.h"

namespace filter {

/**
 * @brief 中值滤波器
 *
 * 对最近N个样本取中值，有效去除椒盐噪声
 */
class MedianFilter : public SisoFilter {
public:
    /**
     * @brief 构造函数
     * @param window_size 窗口大小（奇数效果最佳）
     */
    explicit MedianFilter(int window_size = 5);

    /**
     * @brief 析构函数
     */
    ~MedianFilter();

    /**
     * @brief 禁止拷贝
     */
    MedianFilter(const MedianFilter&) = delete;
    MedianFilter& operator=(const MedianFilter&) = delete;

    /**
     * @brief 允许移动
     */
    MedianFilter(MedianFilter&& other) noexcept;
    MedianFilter& operator=(MedianFilter&& other) noexcept;

    /**
     * @brief 设置窗口大小
     * @note 这会重置滤波器
     */
    void setWindowSize(int window_size);

    /**
     * @brief 获取窗口大小
     */
    int getWindowSize() const { return window_size_; }

    // SisoFilter接口实现
    double process(double input) override;
    void reset() override;
    bool isInitialized() const override { return window_size_ > 0; }

private:
    void insertSort(double value);
    double findMedian() const;

    int window_size_;
    int index_;
    int filled_count_;
    double* buffer_;      // 循环缓冲区
    double* sorted_;      // 排序后的副本
};

/**
 * @brief 自适应中值滤波器
 *
 * 根据局部统计特性自动调整窗口大小
 */
class AdaptiveMedianFilter : public SisoFilter {
public:
    /**
     * @brief 构造函数
     * @param max_window_size 最大窗口大小
     * @param initial_window_size 初始窗口大小
     */
    AdaptiveMedianFilter(int max_window_size = 9, int initial_window_size = 3);

    /**
     * @brief 析构函数
     */
    ~AdaptiveMedianFilter();

    /**
     * @brief 禁止拷贝
     */
    AdaptiveMedianFilter(const AdaptiveMedianFilter&) = delete;
    AdaptiveMedianFilter& operator=(const AdaptiveMedianFilter&) = delete;

    /**
     * @brief 允许移动
     */
    AdaptiveMedianFilter(AdaptiveMedianFilter&& other) noexcept;
    AdaptiveMedianFilter& operator=(AdaptiveMedianFilter&& other) noexcept;

    // SisoFilter接口实现
    double process(double input) override;
    void reset() override;
    bool isInitialized() const override { return max_window_size_ > 0; }

private:
    double computeMedian(int current_window_size);

    int max_window_size_;
    int current_window_size_;
    int index_;
    double* buffer_;
    double* temp_buffer_;
};

} // namespace filter

#endif // MEDIAN_FILTER_H
