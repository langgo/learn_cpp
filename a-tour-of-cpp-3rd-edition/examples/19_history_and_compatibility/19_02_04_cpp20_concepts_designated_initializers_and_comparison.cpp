/*
文件：examples/19_history_and_compatibility/19_02_04_cpp20_concepts_designated_initializers_and_comparison.cpp
示例：用 C++20 按成员名初始化，再比较和计算
作用：按 .x、.y 初始化两个 Point，比较它们，再把静态初值 4 传给 twice 得到 8。
知识点：
  - 默认三路比较先比较 x，x 相等时再比较 y。
  - C++20 可按成员名初始化聚合；指定成员的顺序必须与声明顺序一致。
  - concepts 限制整型参数，consteval 要求调用在编译时求值。
  - constinit 保证静态初始化完成，但运行时仍能修改变量。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.4（C++20 Language Features）；原书第 265 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 默认比较先看 x，只有 x 相等时才继续比较 y，顺序来自成员声明。
struct Point {
    int x;
    int y;

    auto operator<=>(const Point&) const = default;
};

// integral 只允许整型实参；本例使用 int，乘二后不能超出 int 范围。
template<std::integral T>
constexpr T twice(T value) { return value * 2; }

// consteval 要求在编译时算出 extent()；因此 count 可以用这个结果完成静态初始化。
consteval int extent() { return 4; }

constinit int count = extent(); // 保证静态初始化，但 count 在运行时仍可修改。
int main()
{
    // 指定 .x、.y 时也要按成员声明顺序写；不能像 C 的指定初始化那样任意调换顺序。
    Point first{.x = 1, .y = 2};
    Point second{.x = 1, .y = 3};
    const int result = twice(count);

    assert(first < second && result == 8);

    std::cout << "ordered=" << std::boolalpha << (first < second) << " twice=" << result << '\n';
}
