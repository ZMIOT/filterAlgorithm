#ifndef FILTER_BASE_H
#define FILTER_BASE_H

namespace filter {

/**
 * @brief 滤波器基类
 *
 * 所有滤波算法的抽象基类，定义统一接口
 */
class FilterBase {
public:
    virtual ~FilterBase() = default;

    /**
     * @brief 重置滤波器状态
     */
    virtual void reset() = 0;

    /**
     * @brief 检查滤波器是否已初始化
     */
    virtual bool isInitialized() const = 0;
};

/**
 * @brief 单输入单输出(SISO)滤波器接口
 */
class SisoFilter : public FilterBase {
public:
    /**
     * @brief 处理单个输入样本
     * @param input 输入值
     * @return 滤波后的输出值
     */
    virtual double process(double input) = 0;
};

/**
 * @brief 多输入多输出(MIMO)滤波器接口
 */
class MimoFilter : public FilterBase {
public:
    /**
     * @brief 处理向量输入
     * @param input 输入向量
     * @param output 输出向量（由调用者分配）
     * @param size 向量大小
     */
    virtual void process(const double* input, double* output, int size) = 0;
};

} // namespace filter

#endif // FILTER_BASE_H
