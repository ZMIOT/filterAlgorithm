#include "filter/kalman.h"
#include <cstring>
#include <cmath>

namespace filter {

// ==================== KalmanFilter ====================

KalmanFilter::KalmanFilter(int state_dim, int measure_dim)
    : n_(state_dim), m_(measure_dim), initialized_(false),
      A_(nullptr), B_(nullptr), H_(nullptr), Q_(nullptr), R_(nullptr),
      P_(nullptr), x_(nullptr), K_(nullptr),
      temp_n_n_(nullptr), temp_m_n_(nullptr), temp_m_m_(nullptr) {

    // 分配矩阵内存
    A_ = new double[n_ * n_]();
    H_ = new double[m_ * n_]();
    Q_ = new double[n_ * n_]();
    R_ = new double[m_ * m_]();
    P_ = new double[n_ * n_]();
    x_ = new double[n_]();
    K_ = new double[n_ * m_]();
    temp_n_n_ = new double[n_ * n_]();
    temp_m_n_ = new double[m_ * n_]();
    temp_m_m_ = new double[m_ * m_]();

    // 初始化为单位矩阵或零
    for (int i = 0; i < n_; ++i) {
        A_[i * n_ + i] = 1.0;
        Q_[i * n_ + i] = 0.01;
        P_[i * n_ + i] = 1.0;
    }
    for (int i = 0; i < m_; ++i) {
        R_[i * m_ + i] = 0.1;
    }
}

KalmanFilter::~KalmanFilter() {
    delete[] A_;
    delete[] B_;
    delete[] H_;
    delete[] Q_;
    delete[] R_;
    delete[] P_;
    delete[] x_;
    delete[] K_;
    delete[] temp_n_n_;
    delete[] temp_m_n_;
    delete[] temp_m_m_;
}

KalmanFilter::KalmanFilter(KalmanFilter&& other) noexcept
    : n_(other.n_), m_(other.m_), initialized_(other.initialized_),
      A_(other.A_), B_(other.B_), H_(other.H_), Q_(other.Q_), R_(other.R_),
      P_(other.P_), x_(other.x_), K_(other.K_),
      temp_n_n_(other.temp_n_n_), temp_m_n_(other.temp_m_n_), temp_m_m_(other.temp_m_m_) {
    other.A_ = nullptr;
    other.B_ = nullptr;
    other.H_ = nullptr;
    other.Q_ = nullptr;
    other.R_ = nullptr;
    other.P_ = nullptr;
    other.x_ = nullptr;
    other.K_ = nullptr;
    other.temp_n_n_ = nullptr;
    other.temp_m_n_ = nullptr;
    other.temp_m_m_ = nullptr;
}

KalmanFilter& KalmanFilter::operator=(KalmanFilter&& other) noexcept {
    if (this != &other) {
        delete[] A_;
        delete[] B_;
        delete[] H_;
        delete[] Q_;
        delete[] R_;
        delete[] P_;
        delete[] x_;
        delete[] K_;
        delete[] temp_n_n_;
        delete[] temp_m_n_;
        delete[] temp_m_m_;

        n_ = other.n_;
        m_ = other.m_;
        initialized_ = other.initialized_;
        A_ = other.A_;
        B_ = other.B_;
        H_ = other.H_;
        Q_ = other.Q_;
        R_ = other.R_;
        P_ = other.P_;
        x_ = other.x_;
        K_ = other.K_;
        temp_n_n_ = other.temp_n_n_;
        temp_m_n_ = other.temp_m_n_;
        temp_m_m_ = other.temp_m_m_;

        other.A_ = nullptr;
        other.B_ = nullptr;
        other.H_ = nullptr;
        other.Q_ = nullptr;
        other.R_ = nullptr;
        other.P_ = nullptr;
        other.x_ = nullptr;
        other.K_ = nullptr;
        other.temp_n_n_ = nullptr;
        other.temp_m_n_ = nullptr;
        other.temp_m_m_ = nullptr;
    }
    return *this;
}

void KalmanFilter::setA(const double* A) {
    std::memcpy(A_, A, n_ * n_ * sizeof(double));
}

void KalmanFilter::setB(const double* B) {
    if (B_ == nullptr) {
        B_ = new double[n_ * n_]();  // 假设控制维度等于状态维度
    }
    std::memcpy(B_, B, n_ * n_ * sizeof(double));
}

void KalmanFilter::setH(const double* H) {
    std::memcpy(H_, H, m_ * n_ * sizeof(double));
}

void KalmanFilter::setQ(const double* Q) {
    std::memcpy(Q_, Q, n_ * n_ * sizeof(double));
}

void KalmanFilter::setR(const double* R) {
    std::memcpy(R_, R, m_ * m_ * sizeof(double));
}

void KalmanFilter::setInitialState(const double* x0) {
    std::memcpy(x_, x0, n_ * sizeof(double));
}

void KalmanFilter::setInitialCovariance(const double* P0) {
    std::memcpy(P_, P0, n_ * n_ * sizeof(double));
}

void KalmanFilter::predict() {
    // x = A * x
    double* temp_x = new double[n_];
    matrixMultiply(A_, x_, temp_x, n_, n_, 1);
    std::memcpy(x_, temp_x, n_ * sizeof(double));
    delete[] temp_x;

    // P = A * P * A' + Q
    matrixMultiply(A_, P_, temp_n_n_, n_, n_, n_);
    double* At = new double[n_ * n_];
    matrixTranspose(A_, At, n_, n_);
    matrixMultiply(temp_n_n_, At, P_, n_, n_, n_);
    delete[] At;
    matrixAdd(P_, Q_, P_, n_, n_);
}

void KalmanFilter::predict(const double* u) {
    // x = A * x + B * u
    double* temp_x = new double[n_];
    matrixMultiply(A_, x_, temp_x, n_, n_, 1);
    if (B_ != nullptr) {
        double* Bu = new double[n_];
        matrixMultiply(B_, u, Bu, n_, n_, 1);  // 简化处理
        matrixAdd(temp_x, Bu, x_, n_, 1);
        delete[] Bu;
    } else {
        std::memcpy(x_, temp_x, n_ * sizeof(double));
    }
    delete[] temp_x;

    // P = A * P * A' + Q
    matrixMultiply(A_, P_, temp_n_n_, n_, n_, n_);
    double* At = new double[n_ * n_];
    matrixTranspose(A_, At, n_, n_);
    matrixMultiply(temp_n_n_, At, P_, n_, n_, n_);
    delete[] At;
    matrixAdd(P_, Q_, P_, n_, n_);
}

void KalmanFilter::update(const double* z) {
    // S = H * P * H' + R
    matrixMultiply(H_, P_, temp_m_n_, m_, n_, n_);
    double* Ht = new double[n_ * m_];
    matrixTranspose(H_, Ht, m_, n_);
    matrixMultiply(temp_m_n_, Ht, temp_m_m_, m_, n_, m_);
    matrixAdd(temp_m_m_, R_, temp_m_m_, m_, m_);
    delete[] Ht;

    // K = P * H' * S^-1
    double* Sinv = new double[m_ * m_];
    matrixInverse(temp_m_m_, Sinv, m_);
    matrixMultiply(P_, Ht, temp_n_n_, n_, n_, m_);  // P * H'
    matrixMultiply(temp_n_n_, Sinv, K_, n_, m_, m_);
    delete[] Sinv;

    // x = x + K * (z - H * x)
    double* Hx = new double[m_];
    matrixMultiply(H_, x_, Hx, m_, n_, 1);
    double* y = new double[m_];
    for (int i = 0; i < m_; ++i) {
        y[i] = z[i] - Hx[i];
    }
    double* Ky = new double[n_];
    matrixMultiply(K_, y, Ky, n_, m_, 1);
    for (int i = 0; i < n_; ++i) {
        x_[i] += Ky[i];
    }
    delete[] Hx;
    delete[] y;
    delete[] Ky;

    // P = (I - K * H) * P
    double* KH = new double[n_ * n_]();
    for (int i = 0; i < n_; ++i) {
        for (int j = 0; j < n_; ++j) {
            for (int k = 0; k < m_; ++k) {
                KH[i * n_ + j] += K_[i * m_ + k] * H_[k * n_ + j];
            }
        }
    }
    for (int i = 0; i < n_; ++i) {
        KH[i * n_ + i] = 1.0 - KH[i * n_ + i];
    }
    std::memcpy(temp_n_n_, P_, n_ * n_ * sizeof(double));
    matrixMultiply(KH, temp_n_n_, P_, n_, n_, n_);
    delete[] KH;

    initialized_ = true;
}

void KalmanFilter::getState(double* x) const {
    std::memcpy(x, x_, n_ * sizeof(double));
}

void KalmanFilter::reset() {
    std::memset(x_, 0, n_ * sizeof(double));
    for (int i = 0; i < n_; ++i) {
        for (int j = 0; j < n_; ++j) {
            P_[i * n_ + j] = (i == j) ? 1.0 : 0.0;
        }
    }
    initialized_ = false;
}

void KalmanFilter::process(const double* input, double* output, int size) {
    if (m_ == 1 && n_ == 1) {
        // 简单SISO情况
        double x = isInitialized() ? x_[0] : 0.0;
        for (int i = 0; i < size; ++i) {
            predict();
            double z = input[i];
            update(&z);
            getState(&x);
            output[i] = x;
        }
    } else {
        // 默认处理：假设输入是观测，输出是状态
        for (int i = 0; i < size; ++i) {
            predict();
            update(&input[i * m_]);
            getState(&output[i * n_]);
        }
    }
}

// 矩阵运算辅助函数
void KalmanFilter::matrixMultiply(const double* A, const double* B, double* C,
                                   int rowsA, int colsA, int colsB) {
    for (int i = 0; i < rowsA; ++i) {
        for (int j = 0; j < colsB; ++j) {
            C[i * colsB + j] = 0.0;
            for (int k = 0; k < colsA; ++k) {
                C[i * colsB + j] += A[i * colsA + k] * B[k * colsB + j];
            }
        }
    }
}

void KalmanFilter::matrixTranspose(const double* A, double* At, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            At[j * rows + i] = A[i * cols + j];
        }
    }
}

void KalmanFilter::matrixAdd(const double* A, const double* B, double* C, int rows, int cols) {
    for (int i = 0; i < rows * cols; ++i) {
        C[i] = A[i] + B[i];
    }
}

void KalmanFilter::matrixSub(const double* A, const double* B, double* C, int rows, int cols) {
    for (int i = 0; i < rows * cols; ++i) {
        C[i] = A[i] - B[i];
    }
}

void KalmanFilter::matrixScale(double* A, double scale, int rows, int cols) {
    for (int i = 0; i < rows * cols; ++i) {
        A[i] *= scale;
    }
}

bool KalmanFilter::matrixInverse(const double* A, double* Ainv, int n) {
    // 高斯-约当消元法求逆
    double* temp = new double[n * n];
    std::memcpy(temp, A, n * n * sizeof(double));

    // 初始化为单位矩阵
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            Ainv[i * n + j] = (i == j) ? 1.0 : 0.0;
        }
    }

    for (int i = 0; i < n; ++i) {
        // 找主元
        double maxVal = std::abs(temp[i * n + i]);
        int maxRow = i;
        for (int k = i + 1; k < n; ++k) {
            if (std::abs(temp[k * n + i]) > maxVal) {
                maxVal = std::abs(temp[k * n + i]);
                maxRow = k;
            }
        }

        if (maxVal < 1e-10) {
            delete[] temp;
            return false;  // 矩阵奇异
        }

        // 交换行
        if (maxRow != i) {
            for (int k = 0; k < n; ++k) {
                std::swap(temp[i * n + k], temp[maxRow * n + k]);
                std::swap(Ainv[i * n + k], Ainv[maxRow * n + k]);
            }
        }

        // 归一化
        double div = temp[i * n + i];
        for (int k = 0; k < n; ++k) {
            temp[i * n + k] /= div;
            Ainv[i * n + k] /= div;
        }

        // 消元
        for (int k = 0; k < n; ++k) {
            if (k != i) {
                double factor = temp[k * n + i];
                for (int j = 0; j < n; ++j) {
                    temp[k * n + j] -= factor * temp[i * n + j];
                    Ainv[k * n + j] -= factor * Ainv[i * n + j];
                }
            }
        }
    }

    delete[] temp;
    return true;
}

// ==================== KalmanFilter1D ====================

KalmanFilter1D::KalmanFilter1D(double process_noise, double measurement_noise)
    : q_(process_noise), r_(measurement_noise),
      x_(0.0), p_(1.0), k_(0.0), initialized_(false) {}

void KalmanFilter1D::setNoise(double process_noise, double measurement_noise) {
    q_ = process_noise;
    r_ = measurement_noise;
}

void KalmanFilter1D::setInitialState(double x0, double p0) {
    x_ = x0;
    p_ = p0;
    initialized_ = true;
}

double KalmanFilter1D::process(double input) {
    // 预测
    // x = x (状态转移假设为1)
    p_ = p_ + q_;

    // 更新
    k_ = p_ / (p_ + r_);
    x_ = x_ + k_ * (input - x_);
    p_ = (1.0 - k_) * p_;

    initialized_ = true;
    return x_;
}

void KalmanFilter1D::reset() {
    x_ = 0.0;
    p_ = 1.0;
    k_ = 0.0;
    initialized_ = false;
}

} // namespace filter
