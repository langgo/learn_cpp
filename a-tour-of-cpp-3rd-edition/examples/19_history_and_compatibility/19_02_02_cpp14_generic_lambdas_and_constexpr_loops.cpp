/*
文件：examples/19_history_and_compatibility/19_02_02_cpp14_generic_lambdas_and_constexpr_loops.cpp
示例：用 C++14 在编译时循环计算，并让 lambda 持有 unique_ptr
作用：在编译时计算 5 的阶乘；把管理整数 10 的 unique_ptr 移入 lambda，再用泛型 lambda 算出 20。
知识点：
  - C++14 的 constexpr 函数可以有局部变量和循环。
  - 初始化捕获把 unique_ptr 移进 lambda，之后由 lambda 负责释放整数。
  - 泛型 lambda 按实参推导 auto 类型，并选择同类型的变量模板常量。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.2（C++14 Language Features）；原书第 264 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。
*/

#include <cassert>

import std;

// kTwo<T> 给每种类型 T 各存一个 2，不把所有调用都固定成 int。
template<class T> constexpr T kTwo = T{2};

// value 不能为负，每一步乘积不能超出 int 范围；返回 value 的阶乘，既能在编译时算，也能在运行时算。
constexpr int factorial(int value)
{
    int result = 1;
    for (int i = 2; i <= value; ++i) result *= i; // 从 C++14 起，constexpr 函数可以用循环计算。
    return result;
}

int main()
{
    auto owner = std::make_unique<int>(0b1010);

    // 把 unique_ptr 移入 lambda 的 owned 成员，之后由这个 lambda 负责释放整数。
    auto read = [owned = std::move(owner)] { return *owned; };

    // auto 按实参推导参数类型；decltype(value) 让 kTwo 也用这个类型。
    auto twice = [](auto value) { return value * kTwo<decltype(value)>; };

    static_assert(factorial(5) == 120, "constexpr loop");

    const int value = twice(read());

    assert(value == 20 && !owner);

    std::cout << "factorial=" << factorial(5) << " twice=" << value << '\n';
}
