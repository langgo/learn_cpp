// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5.1，原书第 190—192 页。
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
    auto parity_equal = [](int left, int right) { return left % 2 == right % 2; };
    auto by_parity = [](int left, int right) { return left % 2 < right % 2; };
    static_assert(std::equivalence_relation<decltype(parity_equal), int, int>);
    static_assert(std::strict_weak_order<decltype(by_parity), int, int>);
    // 概念表达式只检查调用形式；此处另行检查一组实际语义关系。
    assert(parity_equal(1, 3) && !by_parity(1, 3) && !by_parity(3, 1));
    assert(1 != 3 && !by_parity(2, 2));
    std::cout << "comparator equivalent=" << std::boolalpha
              << (!by_parity(1, 3) && !by_parity(3, 1)) << " equality=" << (1 == 3) << '\n';
}
