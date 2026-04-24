#ifndef KALMAN_H
#define KALMAN_H

#include "filter_base.h"

namespace filter {

/**
 * @brief 标准卡尔曼滤波器
 *
 * 离散时间线性卡尔曼滤波器实现
 *
 * 状态方程: x(k) = A*x(k-1) + B*u(k) + w(k)
 * 观测方程: z(k) = H*x(k) + v(k)
 *
 * 其中 w ~ N(0, Q), v ~ N(0, R)
 */
class KalmanFilter : public MimoFilter {
public:
    /**
     * @brief 构造函数
     * @param state_dim 状态维度 n
     * @param measure_dim 观测维度 m
     */
    KalmanFilter(int state_dim, int measure_dim);

    /**
     * @brief 析构函数
     */
    ~KalmanFilter();

    /**
     * @brief 禁止拷贝
     */
    KalmanFilter(const KalmanFilter&) = delete;
    KalmanFilter& operator=(const KalmanFilter&) = delete;

    /**
     * @brief 允许移动
     */
    KalmanFilter(KalmanFilter&& other) noexcept;
    KalmanFilter& operator=(KalmanFilter&& other) noexcept;

    /**
     * @brief 设置状态转移矩阵 A (n x n)
     */
    void setA(const double* A);

    /**
     * @brief 设置控制矩阵 B (n x p)
     */
    void setB(const double* B);

    /**
     * @brief 设置观测矩阵 H (m x n)
     */
    void setH(const double* H);

    /**
     * @brief 设置过程噪声协方差 Q (n x n)
     */
    void setQ(const double* Q);

    /**
     * @brief 设置观测噪声协方差 R (m x m)
     */
    void setR(const double* R);

    /**
     * @brief 设置初始状态 x0 (n x 1)
     */
    void setInitialState(const double* x0);

    /**
     * @brief 设置初始误差协方差 P0 (n x n)
     */
    void setInitialCovariance(const double* P0);

    /**
     * @brief 预测步骤 (无控制输入)
     */
    void predict();

    /**
     * @brief 预测步骤 (有控制输入)
     * @param u 控制输入向量 (p x 1)
     */
    void predict(const double* u);

    /**
     * @brief 更新步骤
     * @param z 观测向量 (m x 1)
     */
    void update(const double* z);

    /**
     * @brief 获取当前状态
     * @param x 输出状态向量 (n x 1)
     */
    void getState(double* x) const;

    /**
     * @brief 获取状态维度
     */
    int getStateDim() const { return n_; }

    /**
     * @brief 获取观测维度
     */
    int getMeasureDim() const { return m_; }

    // FilterBase接口实现
    void reset() override;
    bool isInitialized() const override { return initialized_; }
    void process(const double* input, double* output, int size) override;

private:
    int n_;              // 状态维度
    int m_;              // 观测维度
    bool initialized_;

    // 矩阵 (使用行优先存储)
    double* A_;          // n x n 状态转移矩阵
    double* B_;          // n x p 控制矩阵 (可为nullptr)
    double* H_;          // m x n 观测矩阵
    double* Q_;          // n x n 过程噪声
    double* R_;          // m x m 观测噪声
    double* P_;          // n x n 误差协方差
    double* x_;          // n x 1 状态向量
    double* K_;          // n x m 卡尔曼增益 (临时)
    double* temp_n_n_;   // n x n 临时矩阵
    double* temp_m_n_;   // m x n 临时矩阵
    double* temp_m_m_;   // m x m 临时矩阵

    // 矩阵运算辅助函数
    void matrixMultiply(const double* A, const double* B, double* C,
                        int rowsA, int colsA, int colsB);
    void matrixTranspose(const double* A, double* At, int rows, int cols);
    void matrixAdd(const double* A, const double* B, double* C, int rows, int cols);
    void matrixSub(const double* A, const double* B, double* C, int rows, int cols);
    void matrixScale(double* A, double scale, int rows, int cols);
    bool matrixInverse(const double* A, double* Ainv, int n);
};

/**
 * @brief 简单一维卡尔曼滤波器
 *
 * 针对一维信号的简化实现，无需矩阵运算
 */
class KalmanFilter1D : public SisoFilter {
public:
    /**
     * @brief 构造函数
     * @param process_noise 过程噪声 Q
     * @param measurement_noise 观测噪声 R
     */
    KalmanFilter1D(double process_noise = 0.01, double measurement_noise = 0.1);

    /**
     * @brief 设置噪声参数
     */
    void setNoise(double process_noise, double measurement_noise);

    /**
     * @brief 设置初始状态
     */
    void setInitialState(double x0, double p0 = 1.0);

    // SisoFilter接口实现
    double process(double input) override;
    void reset() override;
    bool isInitialized() const override { return initialized_; }

private:
    double q_;           // 过程噪声
    double r_;           // 观测噪声
    double x_;           // 状态估计
    double p_;           // 误差协方差
    double k_;           // 卡尔曼增益
    bool initialized_;
};

} // namespace filter

#endif // KALMAN_H
