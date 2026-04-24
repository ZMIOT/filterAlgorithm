#include "filter/moving_average.h"
#include <cstring>
#include <cmath>

namespace filter {

// ==================== MovingAverage ====================

MovingAverage::MovingAverage(int window_size)
    : window_size_(window_size), index_(0), filled_count_(0), sum_(0.0), buffer_(nullptr) {
    if (window_size_ > 0) {
        buffer_ = new double[window_size_]();
    }
}

MovingAverage::~MovingAverage() {
    delete[] buffer_;
}

MovingAverage::MovingAverage(MovingAverage&& other) noexcept
    : window_size_(other.window_size_), index_(other.index_),
      filled_count_(other.filled_count_), sum_(other.sum_), buffer_(other.buffer_) {
    other.buffer_ = nullptr;
    other.window_size_ = 0;
}

MovingAverage& MovingAverage::operator=(MovingAverage&& other) noexcept {
    if (this != &other) {
        delete[] buffer_;
        window_size_ = other.window_size_;
        index_ = other.index_;
        filled_count_ = other.filled_count_;
        sum_ = other.sum_;
        buffer_ = other.buffer_;
        other.buffer_ = nullptr;
        other.window_size_ = 0;
    }
    return *this;
}

void MovingAverage::setWindowSize(int window_size) {
    delete[] buffer_;
    window_size_ = window_size;
    index_ = 0;
    filled_count_ = 0;
    sum_ = 0.0;
    if (window_size_ > 0) {
        buffer_ = new double[window_size_]();
    } else {
        buffer_ = nullptr;
    }
}

double MovingAverage::process(double input) {
    if (window_size_ <= 0) return input;

    // 减去最旧的值
    if (filled_count_ == window_size_) {
        sum_ -= buffer_[index_];
    }

    // 存入新值
    buffer_[index_] = input;
    sum_ += input;

    // 更新索引
    index_ = (index_ + 1) % window_size_;
    if (filled_count_ < window_size_) {
        filled_count_++;
    }

    return sum_ / filled_count_;
}

void MovingAverage::reset() {
    index_ = 0;
    filled_count_ = 0;
    sum_ = 0.0;
    if (buffer_) {
        std::memset(buffer_, 0, window_size_ * sizeof(double));
    }
}

// ==================== WeightedMovingAverage ====================

WeightedMovingAverage::WeightedMovingAverage(int window_size, const double* weights)
    : window_size_(window_size), index_(0), filled_count_(0), weight_sum_(0.0),
      buffer_(nullptr), weights_(nullptr) {
    if (window_size_ > 0) {
        buffer_ = new double[window_size_]();
        weights_ = new double[window_size_];
        if (weights) {
            for (int i = 0; i < window_size_; ++i) {
                weights_[i] = weights[i];
                weight_sum_ += weights[i];
            }
        } else {
            // 默认线性权重（最新值权重最高）
            for (int i = 0; i < window_size_; ++i) {
                weights_[i] = window_size_ - i;
                weight_sum_ += weights_[i];
            }
        }
    }
}

WeightedMovingAverage::~WeightedMovingAverage() {
    delete[] buffer_;
    delete[] weights_;
}

WeightedMovingAverage::WeightedMovingAverage(WeightedMovingAverage&& other) noexcept
    : window_size_(other.window_size_), index_(other.index_),
      filled_count_(other.filled_count_), weight_sum_(other.weight_sum_),
      buffer_(other.buffer_), weights_(other.weights_) {
    other.buffer_ = nullptr;
    other.weights_ = nullptr;
    other.window_size_ = 0;
}

WeightedMovingAverage& WeightedMovingAverage::operator=(WeightedMovingAverage&& other) noexcept {
    if (this != &other) {
        delete[] buffer_;
        delete[] weights_;
        window_size_ = other.window_size_;
        index_ = other.index_;
        filled_count_ = other.filled_count_;
        weight_sum_ = other.weight_sum_;
        buffer_ = other.buffer_;
        weights_ = other.weights_;
        other.buffer_ = nullptr;
        other.weights_ = nullptr;
        other.window_size_ = 0;
    }
    return *this;
}

void WeightedMovingAverage::setWeights(const double* weights) {
    if (!weights_) return;
    weight_sum_ = 0.0;
    for (int i = 0; i < window_size_; ++i) {
        weights_[i] = weights[i];
        weight_sum_ += weights[i];
    }
}

double WeightedMovingAverage::process(double input) {
    if (window_size_ <= 0) return input;

    buffer_[index_] = input;
    index_ = (index_ + 1) % window_size_;
    if (filled_count_ < window_size_) {
        filled_count_++;
    }

    double weighted_sum = 0.0;
    double current_weight_sum = 0.0;
    for (int i = 0; i < filled_count_; ++i) {
        int idx = (index_ - 1 - i + window_size_) % window_size_;
        weighted_sum += buffer_[idx] * weights_[i];
        current_weight_sum += weights_[i];
    }

    return weighted_sum / current_weight_sum;
}

void WeightedMovingAverage::reset() {
    index_ = 0;
    filled_count_ = 0;
    if (buffer_) {
        std::memset(buffer_, 0, window_size_ * sizeof(double));
    }
}

// ==================== ExponentialMovingAverage ====================

ExponentialMovingAverage::ExponentialMovingAverage(double alpha)
    : alpha_(alpha), output_(0.0), first_sample_(true) {}

double ExponentialMovingAverage::alphaFromWindowSize(int window_size) {
    if (window_size <= 1) return 1.0;
    return 2.0 / (window_size + 1.0);
}

void ExponentialMovingAverage::setAlpha(double alpha) {
    alpha_ = alpha;
    if (alpha_ <= 0.0) alpha_ = 0.001;
    if (alpha_ > 1.0) alpha_ = 1.0;
}

double ExponentialMovingAverage::process(double input) {
    if (first_sample_) {
        output_ = input;
        first_sample_ = false;
    } else {
        output_ = alpha_ * input + (1.0 - alpha_) * output_;
    }
    return output_;
}

void ExponentialMovingAverage::reset() {
    output_ = 0.0;
    first_sample_ = true;
}

} // namespace filter
