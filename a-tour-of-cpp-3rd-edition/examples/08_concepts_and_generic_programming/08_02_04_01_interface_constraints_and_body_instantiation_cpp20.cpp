/*
文件：examples/08_concepts_and_generic_programming/08_02_04_01_interface_constraints_and_body_instantiation_cpp20.cpp
示例：接口约束不足与函数体实例化边界
作用：对比复数支持相等却不支持小于的能力，用完整约束执行整数比较。
知识点：
  - 能比较相等不代表能比较大小；complex 支持 ==，但没有 <。
  - 概念检查通过后，生成具体函数时仍会检查函数体里依赖参数类型的表达式。
  - 把函数体实际使用的 < 写进约束，就能在接口处拒绝不合适的类型。
背景与标准：
  对应《A Tour of C++》第三版 §8.2.4.1，书第 109 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：定义检查。
*/

#include <cassert>

import std;

// 故意保留原例的不完整接口，供编译失败验证使用。
// 这份模板定义可以编译，但传入 complex 后再生成具体函数时，会发现函数体中的 < 不能用。
template<std::equality_comparable T>
bool weak_compare(T first, T second) { return first < second; }

template<typename T>
concept LessComparable = std::equality_comparable<T> && requires(const T& first, const T& second) {
    // 直接检查 first < second 能不能用、结果能不能转成 bool；不能从支持相等比较推断出支持小于比较。
    { first < second } -> std::convertible_to<bool>;
};

template<LessComparable T>
bool compare(const T& first, const T& second) { return first < second; }

int main()
{
    static_assert(std::equality_comparable<std::complex<double>>);
    static_assert(!LessComparable<std::complex<double>>);

    const bool result = compare(2, 3);

    assert(result);

    std::cout << std::boolalpha << "int less=" << result << '\n';
    std::cout << "complex: equality=true less=false\n";
}
