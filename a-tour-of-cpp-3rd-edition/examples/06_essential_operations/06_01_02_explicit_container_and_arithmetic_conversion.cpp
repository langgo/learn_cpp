// 对应《A Tour of C++》第三版 §6.1.2；书内第 73 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Scalar {
public:
    Scalar(double value) : value_{value} {} // 本算术类型有意允许隐式标量转换。
    double value() const noexcept { return value_; }
private:
    double value_;
};

class NumberBuffer {
public:
    explicit NumberBuffer(std::size_t size) : elements_(size) {}
    std::size_t size() const noexcept { return elements_.size(); }
private:
    std::vector<double> elements_;
};

int main() {
    static_assert(std::is_convertible<double, Scalar>::value, "arithmetic conversion");
    static_assert(!std::is_convertible<std::size_t, NumberBuffer>::value, "explicit size");
    const Scalar scalar = 3;
    const NumberBuffer buffer(7); // 直接初始化可以调用 explicit 构造函数。
    assert(buffer.size() == 7);
    std::cout << "scalar=" << scalar.value() << ", buffer size=" << buffer.size() << '\n';
}
