/*
文件：examples/06_essential_operations/06_05_conventional_callable_and_container_interfaces.cpp
示例：可调用对象与标准算法约定
作用：用保存倍数的 Scale 原地变换整数序列，再通过 accumulate 求和。
知识点：
  - Scale 保存倍数，用 operator() 让 transform 像调用函数一样使用它。
  - 本例把 transform 的结果写回 values 中已有的元素；仅 reserve 不会创建可写入的元素。
  - accumulate 的初值决定累加器类型与起始值。
背景与标准：
  对应《A Tour of C++》第三版 §6.5；书内第 81 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Scale {
public:
    explicit Scale(int factor) : factor_{factor} {}

    // 返回 value 与保存倍数的乘积，不改变保存的倍数；结果不能超出 int 的范围，noexcept 不会检查溢出。
    int operator()(int value) const noexcept { return value * factor_; }

private:
    int factor_;
};

int main() {
    std::vector<int> values{1, 2, 3};
    // transform 对每个元素调用 Scale，把结果写回原位置；这些位置已经有元素。
    std::transform(values.begin(), values.end(), values.begin(), Scale{2});

    // 初值 0 的类型是 int，因此累加器也使用 int，不会自动改为更宽的类型。
    const int total = std::accumulate(values.begin(), values.end(), 0);

    assert(total == 12 && values.size() == 3);

    std::cout << "size=" << values.size() << ", transformed sum=" << total << '\n';
}
