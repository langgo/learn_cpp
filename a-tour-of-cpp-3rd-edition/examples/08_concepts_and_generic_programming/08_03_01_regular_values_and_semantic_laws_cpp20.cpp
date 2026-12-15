/*
文件：examples/08_concepts_and_generic_programming/08_03_01_regular_values_and_semantic_laws_cpp20.cpp
示例：常规值概念与拷贝后的独立值
作用：复制受 regular 约束的字符串，修改副本并验证原值保留及字典序比较。
知识点：
  - regular 类型能默认构造、复制和比较相等，复制后还应保持正常的值行为。
  - 概念能检查操作是否可用，但不能证明任何类型的实现都符合全部值规则。
  - string 的副本保存自己的字符；totally_ordered 检查相等和大小比较的接口，也要求比较遵守对应规则。
背景与标准：
  对应《A Tour of C++》第三版 §8.3.1，书第 112 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
*/

#include <cassert>

import std;

// 概念先检查复制和相等比较等操作能不能用；运行时再确认这次字符串复制是否保持原值。
// 复制传入对象，返回一个 T 对象；不是返回原对象的引用。
template<std::regular T>
T copied_value(const T& value) { return value; }

int main()
{
    static_assert(std::regular<std::string>);
    static_assert(std::totally_ordered<std::string>);

    const std::string original = "value";
    auto copy = copied_value(original);

    assert(copy == original);

    // 修改副本后检查原字符串没变；这只验证当前例子，不能证明任意 regular 类型的实现都正确。
    copy[0] = 'V';

    assert(original == "value" && copy == "Value");

    std::cout << original << ' ' << copy << '\n';
    std::cout << std::boolalpha << "ordered=" << (copy < original) << '\n';
}
