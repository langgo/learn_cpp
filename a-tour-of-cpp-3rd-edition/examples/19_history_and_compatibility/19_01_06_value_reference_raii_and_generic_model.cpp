/*
文件：examples/19_history_and_compatibility/19_01_06_value_reference_raii_and_generic_model.cpp
示例：比较容器副本和引用，再用模板求和
作用：复制原向量，用引用给原向量追加 4，再给副本追加 10；用只接受整型的 sum 模板检查原向量和副本的和为 10、16。
知识点：
  - 复制产生独立容器；引用仍指向原容器。
  - vector 保存元素，离开作用域时自动释放，不用手工管理存储。
  - C++20 concepts 在编译时限制元素类型，但不会替你检查整数溢出。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.1.6（The C++ Model）；原书第 262 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 只接受整型元素，直接读取原容器；计算期间其他线程不能修改这些元素。
// 返回元素的和，每一步相加都不能超出 T 的范围；本例 T 是 int。
template<std::integral T>
constexpr T sum(const std::vector<T>& values)
{
    T total = 0;
    for (T value : values) total += value;
    return total;
}

int main()
{
    std::vector<int> original{1, 2, 3}; // vector 保存元素，离开作用域时自动释放存储。
    auto copy = original; // 复制得到独立容器，这叫值语义。
    auto& reference = original; // reference 仍指向 original，修改它就是修改原容器。
    reference.push_back(4);
    copy.push_back(10);

    // sum 直接只读这两份容器，不复制它们，也不修改元素。
    const int first = sum(original);
    const int second = sum(copy);

    assert(first == 10 && second == 16);

    std::cout << "original=" << first << " copy=" << second << '\n';
}
