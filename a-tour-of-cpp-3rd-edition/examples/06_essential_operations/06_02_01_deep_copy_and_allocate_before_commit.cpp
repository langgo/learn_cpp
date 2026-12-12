// 对应《A Tour of C++》第三版 §6.2.1；书内第 75 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class RawBuffer {
public:
    RawBuffer() noexcept = default;
    RawBuffer(std::initializer_list<double> values) : size_{values.size()} {
        std::unique_ptr<double[]> fresh{size_ ? new double[size_] : nullptr};
        std::size_t index = 0;
        for (double value : values) { fresh[index++] = value; }
        elements_ = fresh.release(); // 完整初始化后才接管数组。
    }
    RawBuffer(const RawBuffer& other) : size_{other.size_} {
        std::unique_ptr<double[]> fresh{size_ ? new double[size_] : nullptr};
        for (std::size_t index = 0; index < size_; ++index) { fresh[index] = other.elements_[index]; }
        elements_ = fresh.release();
    }
    RawBuffer& operator=(const RawBuffer& other) {
        if (this == &other) { return *this; }
        // 先申请并复制；失败时保留原对象，并自动释放临时资源。
        std::unique_ptr<double[]> fresh{other.size_ ? new double[other.size_] : nullptr};
        for (std::size_t index = 0; index < other.size_; ++index) { fresh[index] = other.elements_[index]; }
        delete[] elements_;
        elements_ = fresh.release();
        size_ = other.size_;
        return *this;
    }
    RawBuffer(RawBuffer&&) = delete;
    RawBuffer& operator=(RawBuffer&&) = delete;
    ~RawBuffer() { delete[] elements_; }
    double& operator[](std::size_t index) { assert(index < size_); return elements_[index]; }
    const double& operator[](std::size_t index) const { assert(index < size_); return elements_[index]; }
    std::size_t size() const noexcept { return size_; }
    const double* data() const noexcept { return elements_; }
private:
    double* elements_ = nullptr; // 本类独占这段数组，必须成套处理复制和析构。
    std::size_t size_ = 0;
};

int main() {
    RawBuffer original{1, 2, 3};
    RawBuffer copy{original};
    RawBuffer assigned{8};
    assigned = original;
    copy[0] = 9;
    const RawBuffer* alias = &assigned;
    assigned = *alias; // 通过别名验证自赋值，不能释放自己的源数组。
    assert(original.data() != copy.data() && assigned.data() != original.data());
    assert(std::abs(original[0] - 1) < 1e-10 && std::abs(copy[0] - 9) < 1e-10);
    assert(assigned.size() == 3);
    std::cout << "original=" << original[0] << ", copy=" << copy[0] << '\n';
    std::cout << "assigned size=" << assigned.size() << ", self assignment=" << assigned[0] << '\n';
}
