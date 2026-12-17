/*
文件：examples/14_ranges/14_05_01_type_common_comparison_and_callable_concepts.cpp
示例：公共类型与比较关系的形式和语义
作用：检查不同类型能用哪个公共类型；再用 1 和 3 说明比较器可能把两个不同值看作同一组，而 == 仍为 false。
知识点：
  - common_type_t 给出两种类型可共同使用的类型；common_with 还检查转换和引用关系。
  - regular 检查复制与相等比较等要求，three_way_comparable 检查三向比较要求。
  - concept 能检查表达式是否可用，却不能证明所有值都遵守比较规则。
  - 比较器两个方向都返回 false，说明它把两项看作等价；不代表 == 必须返回 true。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.5.1，原书第 190—192 页。
*/

#include <cassert>

import std;

struct BigInt {
    long value;

    BigInt(long number = 0) : value{number} {}

    auto operator<=>(const BigInt&) const = default;
};

namespace std {
template<> struct common_type<BigInt, long> { using type = BigInt; };

template<> struct common_type<long, BigInt> { using type = BigInt; };
}

// 这个自定义 Boolean 只检查列出的表达式能否使用，不是标准库公开的概念，也没有检查全部布尔规则。
template<class B>
concept Boolean = requires(B left, B right) {
    left = true; left = false; left = (left == right);
    left = (left != right); left = !left; left = (left = right);
};

int main()
{
    static_assert(std::common_with<int, double>);
    static_assert(std::same_as<std::common_type_t<int, double>, double>);
    static_assert(std::common_with<BigInt, long>);
    static_assert(std::regular<BigInt> && std::three_way_comparable<BigInt>);
    static_assert(Boolean<bool>);

    const std::common_type_t<std::string, const char*> first{"alpha"}, second{"beta"};

    assert(first < second);

    std::common_type_t<BigInt, long> value{42L};

    std::cout << "common value=" << value.value << '\n';

    // 这里按 %2 的余数分组；负奇数余数可能是 -1，因此完整 int 输入不只有奇、偶两组。
    auto parity_equal = [](int left, int right) { return left % 2 == right % 2; };
    auto by_parity = [](int left, int right) { return left % 2 < right % 2; };

    static_assert(std::equivalence_relation<decltype(parity_equal), int, int>);
    static_assert(std::strict_weak_order<decltype(by_parity), int, int>);

    // 上面的概念检查不能证明比较规则始终正确；这里再检查 1、3 和 2 的具体结果。
    assert(parity_equal(1, 3) && !by_parity(1, 3) && !by_parity(3, 1));
    assert(1 != 3 && !by_parity(2, 2));

    std::cout << "comparator equivalent=" << std::boolalpha
              << (!by_parity(1, 3) && !by_parity(3, 1)) << " equality=" << (1 == 3) << '\n';
}
