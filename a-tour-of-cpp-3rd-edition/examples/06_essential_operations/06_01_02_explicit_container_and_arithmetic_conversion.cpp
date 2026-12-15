/*
文件：examples/06_essential_operations/06_01_02_explicit_container_and_arithmetic_conversion.cpp
示例：算术转换与 explicit 大小构造
作用：把整数隐式转换为 Scalar，并直接构造指定大小的 NumberBuffer。
知识点：
  - Scalar 没写 explicit，因此可以把 3 自动转换成 Scalar 对象。
  - explicit 构造函数允许直接初始化，阻止普通隐式转换。
  - 容器的大小参数表示元素数量，而非单个元素的数值。
背景与标准：
  对应《A Tour of C++》第三版 §6.1.2；书内第 73 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Scalar {
public:
    // 允许把一个数自动转换成 Scalar，调用者不必显式写出构造。
    Scalar(double value) : value_{value} {}

    double value() const noexcept { return value_; }

private:
    double value_;
};

class NumberBuffer {
public:
    // elements_(size) 创建 size 个元素；传入 7 会得到七个元素，不是一个值为 7 的元素。
    explicit NumberBuffer(std::size_t size) : elements_(size) {}

    std::size_t size() const noexcept { return elements_.size(); }

private:
    std::vector<double> elements_;
};

int main() {
    static_assert(std::is_convertible<double, Scalar>::value, "arithmetic conversion");
    static_assert(!std::is_convertible<std::size_t, NumberBuffer>::value, "explicit size");

    // 3 先转成 double，再由构造函数创建 Scalar；这次转换不需要调用者显式写出来。
    const Scalar scalar = 3;
    const NumberBuffer buffer(7); // 直接初始化可以调用 explicit 构造函数。

    assert(buffer.size() == 7);

    std::cout << "scalar=" << scalar.value() << ", buffer size=" << buffer.size() << '\n';
}
