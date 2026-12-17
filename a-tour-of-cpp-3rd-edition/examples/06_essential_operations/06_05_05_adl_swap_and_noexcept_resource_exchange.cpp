/*
文件：examples/06_essential_operations/06_05_05_adl_swap_and_noexcept_resource_exchange.cpp
示例：通过 ADL 选择专用无异常交换
作用：使用非限定 swap 交换两个 Buffer 的资源，验证首元素和 noexcept 声明。
知识点：
  - 把 swap 与 Buffer 放在同一命名空间，非限定调用就能通过 ADL 找到它。
  - using std::swap 保留通用版本，再让编译器选择同名的专用 swap。
  - 默认分配器下，vector 交换地址和大小等存储信息，不必逐个复制元素。
背景与标准：
  对应《A Tour of C++》第三版 §6.5.5；书内第 84 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不使用模块导入时，运行补充的最低标准为 C++11。
*/

#include <cassert>

import std;

namespace learning {
class Buffer {
public:
    Buffer(std::initializer_list<int> values) : values_{values} {}

    int first() const { return values_.at(0); }
    // 这里使用默认分配器，交换 vector 的存储信息，不逐个复制元素，也不抛异常。
    void swap(Buffer& other) noexcept { values_.swap(other.values_); }

private:
    std::vector<int> values_;
};

// 这个自由函数调用成员 swap；算法只需调用它就能交换 Buffer，不必知道数组如何保存。
void swap(Buffer& left, Buffer& right) noexcept { left.swap(right); }
}

int main() {
    learning::Buffer left{1, 2};
    learning::Buffer right{8, 9, 10};

    // 后面写 swap(left,right)，不指定命名空间；这样既能找到 std::swap，也能通过 ADL 找到 learning::swap。
    using std::swap;

    static_assert(noexcept(swap(left, right)), "resource exchange must not throw");

    swap(left, right); // ADL 选中 Buffer 所在命名空间的专用 swap。

    assert(left.first() == 8 && right.first() == 1);

    std::cout << "left=" << left.first() << ", right=" << right.first() << '\n';
}
