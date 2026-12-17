/*
文件：examples/19_history_and_compatibility/19_02_01_cpp11_initialization_lambdas_and_move.cpp
示例：用 C++11 参数包求和，再移动 unique_ptr
作用：对 1、2、3 求和，让 unique_ptr 管理结果，再把释放责任移给另一个指针；lambda 把末元素乘二。
知识点：
  - C++11 的花括号初始化用于容器和动态对象，也能把参数包展开成列表。
  - 移动 unique_ptr 后由目标指针负责释放，源指针保证为空。
  - lambda 写一小段计算，static_assert 在编译时检查条件。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.1（C++11 Language Features）；原书第 263 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 每个实参必须能列表初始化为 int，不能发生窄化；每一步的累加和不能超出 int 范围，没有实参时返回 0。
template<class... Values>
int sum(Values... values)
{
    int total = 0;

    // 先把参数包展开成 initializer_list，再逐个相加；C++11 还没有 C++17 的折叠表达式。
    for (int value : std::initializer_list<int>{values...}) total += value;
    return total;
}

int main()
{
    std::vector<int> values{1, 2, 3};

    // make_unique 从 C++14 才提供；这里直接用 new 创建 int，再交给 unique_ptr，保留 C++11 写法。
    auto owner = std::unique_ptr<int>{new int{sum(1, 2, 3)}};
    auto moved = std::move(owner); // move 后由 moved 负责释放这个 int，owner 保证为空。

    // 这个 lambda 不保存外部变量，只把传入的整数乘二。
    auto multiply = [](int value) { return value * 2; };

    static_assert(sizeof(long long) >= sizeof(int), "integer width ordering");
    assert(!owner && *moved == 6 && multiply(values.back()) == 6);

    std::cout << "sum=" << *moved << " doubled=" << multiply(values.back()) << '\n';
}
