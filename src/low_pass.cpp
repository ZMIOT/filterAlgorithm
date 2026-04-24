#include "filter/low_pass.h"
#include <cmath>

namespace filter {

// ==================== LowPassFilter1 ====================

LowPassFilter1::LowPassFilter1(double alpha)
    : alpha_(alpha), output_(0.0), first_sample_(true) {
    if (alpha_ <= 0.0) alpha_ = 0.001;
    if (alpha_ > 1.0) alpha_ = 1.0;
}

double LowPassFilter1::alphaFromCutoff(double cutoff_freq, double sample_rate) {
    if (sample_rate <= 0.0 || cutoff_freq <= 0.0) return 1.0;
    if (cutoff_freq >= sample_rate / 2.0) return 1.0;  // 奈奎斯特限制

    double rc = 1.0 / (2.0 * M_PI * cutoff_freq);
    double dt = 1.0 / sample_rate;
    return dt / (rc + dt);
}

void LowPassFilter1::setCutoffFrequency(double cutoff_freq, double sample_rate) {
    alpha_ = alphaFromCutoff(cutoff_freq, sample_rate);
}

void LowPassFilter1::setAlpha(double alpha) {
    alpha_ = alpha;
    if (alpha_ <= 0.0) alpha_ = 0.001;
    if (alpha_ > 1.0) alpha_ = 1.0;
}

double LowPassFilter1::process(double input) {
    if (first_sample_) {
        output_ = input;
        first_sample_ = false;
    } else {
        output_ = alpha_ * input + (1.0 - alpha_) * output_;
    }
    return output_;
}

void LowPassFilter1::reset() {
    output_ = 0.0;
    first_sample_ = true;
}

// ==================== LowPassFilter2 ====================

LowPassFilter2::LowPassFilter2(double cutoff_freq, double sample_rate)
    : cutoff_freq_(cutoff_freq), sample_rate_(sample_rate),
      x1_(0.0), x2_(0.0), y1_(0.0), y2_(0.0) {
    calculateCoefficients();
}

void LowPassFilter2::setParameters(double cutoff_freq, double sample_rate) {
    cutoff_freq_ = cutoff_freq;
    sample_rate_ = sample_rate;
    calculateCoefficients();
    reset();
}

void LowPassFilter2::calculateCoefficients() {
    if (sample_rate_ <= 0.0 || cutoff_freq_ <= 0.0) {
        // 直通
        b0_ = 1.0; b1_ = 0.0; b2_ = 0.0;
        a0_ = 1.0; a1_ = 0.0; a2_ = 0.0;
        return;
    }

    if (cutoff_freq_ >= sample_rate_ / 2.0) {
        cutoff_freq_ = sample_rate_ / 2.0 - 1.0;
    }

    // 双线性变换设计二阶Butterworth低通
    double c = 1.0 / std::tan(M_PI * cutoff_freq_ / sample_rate_);
    double c2 = c * c;
    double sqrt2_c = 1.414213562 * c;

    double a0_inv = 1.0 / (1.0 + sqrt2_c + c2);

    b0_ = a0_inv;
    b1_ = 2.0 * a0_inv;
    b2_ = a0_inv;

    a0_ = 1.0;  // 归一化
    a1_ = 2.0 * a0_inv * (1.0 - c2);
    a2_ = a0_inv * (1.0 - sqrt2_c + c2);
}

double LowPassFilter2::process(double input) {
    double output = b0_ * input + b1_ * x1_ + b2_ * x2_
                    - a1_ * y1_ - a2_ * y2_;

    // 更新状态
    x2_ = x1_;
    x1_ = input;
    y2_ = y1_;
    y1_ = output;

    return output;
}

void LowPassFilter2::reset() {
    x1_ = x2_ = 0.0;
    y1_ = y2_ = 0.0;
}

} // namespace filter
