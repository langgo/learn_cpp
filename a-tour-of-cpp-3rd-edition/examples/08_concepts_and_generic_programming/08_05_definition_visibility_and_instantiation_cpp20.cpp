/*
文件：examples/08_concepts_and_generic_programming/08_05_definition_visibility_and_instantiation_cpp20.cpp
示例：模板定义可见性、实例化与常量求值
作用：在编译期计算整数结果，并在运行期用同一加法模板连接字符串。
知识点：
  - 使用模板时，编译器通常需要找到定义，才能为传入类型检查运算并生成具体函数。
  - constexpr 允许常量求值，但不要求每次调用都在编译期执行。
  - 命名概念限制候选类型，函数体的表达式仍需对实例有效。
背景与标准：
  对应《A Tour of C++》第三版 §8.5，书第 117 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：模板编译模型。
*/

#include <cassert>

import std;

// 这里先给出完整定义；传入 int 时检查整数加法，传入 string 时检查字符串连接。
template<typename T>
constexpr T doubled(T value) { return value + value; }

// count 不大于 0 就返回 0；为正时，循环中的递增和累加不能超出 int 范围。
constexpr int compile_time_sum(int count)
{
    int result = 0;
    for (int value = 1; value <= count; ++value) result += value;
    return result;
}

// 参数先按整数相加，结果再转回 T；有符号加法不能溢出，std::integral 只约束类型。
template<std::integral T>
constexpr T constrained_doubled(T value) { return value + value; }

int main()
{
    // constexpr 变量的初始化要求常量表达式，所以这次循环求和必须在常量求值中完成。
    constexpr auto result = compile_time_sum(4);

    static_assert(result == 10);
    static_assert(constrained_doubled(3) == 6);

    // constexpr 函数也可以在运行期按普通函数调用；string 实例的 + 执行连接而非整数加法。
    const auto text = doubled(std::string{"type"});

    assert(text == "typetype");

    std::cout << "constexpr=" << result << " text=" << text << '\n';
}
