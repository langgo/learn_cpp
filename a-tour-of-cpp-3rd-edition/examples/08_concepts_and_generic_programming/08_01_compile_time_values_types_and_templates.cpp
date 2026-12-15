/*
文件：examples/08_concepts_and_generic_programming/08_01_compile_time_values_types_and_templates.cpp
示例：类型、值与模板作为编译期实参
作用：计算三角数作为固定数组长度，并把元素类型、数量和容器模板组合生成重复序列。
知识点：
  - repeat 同时接收 int 这种类型、3 这种数值，以及 vector 这种类模板。
  - constexpr 结果可用作 array 的编译期长度。
  - 模板类型和值在编译时确定，但创建 vector、申请内存仍可以在运行时发生。
背景与标准：
  对应《A Tour of C++》第三版 §8.1，书第 103 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：引言。
*/

#include <cassert>

import std;

// Container 接收 vector 这样的模板；Container<T> 必须能用 (N,value) 创建 N 个元素，然后返回这个新容器。
template<typename T, std::size_t N, template<typename...> class Container>
Container<T> repeat(const T& value)
{
    // 值参数 N 参与具体实例的构造，不需要保存运行期类型标签。
    return Container<T>(N, value);
}

// 按 size_t 计算三角数；N+1 和中间乘积不能超出 size_t 的范围，否则会发生无符号回绕，结果不再是数学上的三角数。
template<std::size_t N>
constexpr std::size_t triangle() { return N * (N + 1) / 2; }

int main()
{
    constexpr auto total = triangle<4>();

    static_assert(total == 10);

    // 数量 3 是模板实参，但 vector 的内存分配发生在这次运行期构造中。
    auto values = repeat<int, 3, std::vector>(7);

    assert(values.size() == 3 && values.front() == 7);

    std::array<int, total> fixed{};

    std::cout << "compile-time=" << fixed.size() << " repeated=" << values.size() << '\n';
}
