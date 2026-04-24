#include "filter/median_filter.h"
#include <cstring>
#include <algorithm>

namespace filter {

// ==================== MedianFilter ====================

MedianFilter::MedianFilter(int window_size)
    : window_size_(window_size), index_(0), filled_count_(0),
      buffer_(nullptr), sorted_(nullptr) {
    if (window_size_ > 0) {
        buffer_ = new double[window_size_]();
        sorted_ = new double[window_size_];
    }
}

MedianFilter::~MedianFilter() {
    delete[] buffer_;
    delete[] sorted_;
}

MedianFilter::MedianFilter(MedianFilter&& other) noexcept
    : window_size_(other.window_size_), index_(other.index_),
      filled_count_(other.filled_count_),
      buffer_(other.buffer_), sorted_(other.sorted_) {
    other.buffer_ = nullptr;
    other.sorted_ = nullptr;
    other.window_size_ = 0;
}

MedianFilter& MedianFilter::operator=(MedianFilter&& other) noexcept {
    if (this != &other) {
        delete[] buffer_;
        delete[] sorted_;
        window_size_ = other.window_size_;
        index_ = other.index_;
        filled_count_ = other.filled_count_;
        buffer_ = other.buffer_;
        sorted_ = other.sorted_;
        other.buffer_ = nullptr;
        other.sorted_ = nullptr;
        other.window_size_ = 0;
    }
    return *this;
}

void MedianFilter::setWindowSize(int window_size) {
    delete[] buffer_;
    delete[] sorted_;
    window_size_ = window_size;
    index_ = 0;
    filled_count_ = 0;
    if (window_size_ > 0) {
        buffer_ = new double[window_size_]();
        sorted_ = new double[window_size_];
    } else {
        buffer_ = nullptr;
        sorted_ = nullptr;
    }
}

double MedianFilter::process(double input) {
    if (window_size_ <= 0) return input;

    // 存入新值
    buffer_[index_] = input;
    index_ = (index_ + 1) % window_size_;
    if (filled_count_ < window_size_) {
        filled_count_++;
    }

    return findMedian();
}

double MedianFilter::findMedian() const {
    // 复制到排序数组
    std::memcpy(sorted_, buffer_, filled_count_ * sizeof(double));
    // 排序
    std::sort(sorted_, sorted_ + filled_count_);

    if (filled_count_ % 2 == 1) {
        return sorted_[filled_count_ / 2];
    } else {
        int mid = filled_count_ / 2;
        return (sorted_[mid - 1] + sorted_[mid]) / 2.0;
    }
}

void MedianFilter::reset() {
    index_ = 0;
    filled_count_ = 0;
    if (buffer_) {
        std::memset(buffer_, 0, window_size_ * sizeof(double));
    }
}

// ==================== AdaptiveMedianFilter ====================

AdaptiveMedianFilter::AdaptiveMedianFilter(int max_window_size, int initial_window_size)
    : max_window_size_(max_window_size),
      current_window_size_(initial_window_size),
      index_(0), buffer_(nullptr), temp_buffer_(nullptr) {
    if (max_window_size_ > 0) {
        buffer_ = new double[max_window_size_]();
        temp_buffer_ = new double[max_window_size_];
    }
    if (current_window_size_ > max_window_size_) {
        current_window_size_ = max_window_size_;
    }
    if (current_window_size_ < 1) {
        current_window_size_ = 1;
    }
}

AdaptiveMedianFilter::~AdaptiveMedianFilter() {
    delete[] buffer_;
    delete[] temp_buffer_;
}

AdaptiveMedianFilter::AdaptiveMedianFilter(AdaptiveMedianFilter&& other) noexcept
    : max_window_size_(other.max_window_size_),
      current_window_size_(other.current_window_size_),
      index_(other.index_),
      buffer_(other.buffer_), temp_buffer_(other.temp_buffer_) {
    other.buffer_ = nullptr;
    other.temp_buffer_ = nullptr;
    other.max_window_size_ = 0;
}

AdaptiveMedianFilter& AdaptiveMedianFilter::operator=(AdaptiveMedianFilter&& other) noexcept {
    if (this != &other) {
        delete[] buffer_;
        delete[] temp_buffer_;
        max_window_size_ = other.max_window_size_;
        current_window_size_ = other.current_window_size_;
        index_ = other.index_;
        buffer_ = other.buffer_;
        temp_buffer_ = other.temp_buffer_;
        other.buffer_ = nullptr;
        other.temp_buffer_ = nullptr;
        other.max_window_size_ = 0;
    }
    return *this;
}

double AdaptiveMedianFilter::computeMedian(int current_window_size) {
    int half_win = current_window_size / 2;
    int start = (index_ - current_window_size + max_window_size_) % max_window_size_;

    // 收集当前窗口的值
    for (int i = 0; i < current_window_size; ++i) {
        int idx = (start + i) % max_window_size_;
        temp_buffer_[i] = buffer_[idx];
    }

    // 排序找中值
    std::sort(temp_buffer_, temp_buffer_ + current_window_size);
    return temp_buffer_[current_window_size / 2];
}

double AdaptiveMedianFilter::process(double input) {
    if (max_window_size_ <= 0) return input;

    // 存入环形缓冲区
    buffer_[index_] = input;
    index_ = (index_ + 1) % max_window_size_;

    // 从当前窗口大小开始，如果中值等于极值则扩大窗口
    for (int win = current_window_size_; win <= max_window_size_; win += 2) {
        double median = computeMedian(win);

        // 找出当前窗口的最小和最大值
        double min_val = temp_buffer_[0];
        double max_val = temp_buffer_[win - 1];

        // 如果中值不是极值，则使用这个中值
        if (median > min_val && median < max_val) {
            current_window_size_ = win;
            return median;
        }
    }

    // 如果所有窗口中值都是极值，返回输入值
    current_window_size_ = current_window_size_; // 保持原大小
    return input;
}

void AdaptiveMedianFilter::reset() {
    index_ = 0;
    current_window_size_ = 3; // 重置为初始大小
    if (current_window_size_ > max_window_size_) {
        current_window_size_ = max_window_size_;
    }
    if (buffer_) {
        std::memset(buffer_, 0, max_window_size_ * sizeof(double));
    }
}

} // namespace filter
