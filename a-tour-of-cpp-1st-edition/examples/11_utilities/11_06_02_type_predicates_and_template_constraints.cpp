// 对应《A Tour of C++》§11.6.2（Type Predicates）；原书第 130 页。
// 重点：用类型谓词限制模板参数，检查基类关系和虚析构属性。

#include <iostream>
#include <string>
#include <type_traits>

template<typename T>
constexpr bool is_arithmetic_type()
{
    // C++11 谓词提供 ::value，constexpr 包装提供函数调用形式。
    return std::is_arithmetic<T>::value;
}

template<typename Scalar>
class NumberPair {
    // 实例化时拒绝非算术标量；这不是 C++20 concept。
    static_assert(is_arithmetic_type<Scalar>(), "arithmetic scalar required");
public:
    // 只示范类型条件，不代表 std::complex 支持所有算术类型。
    NumberPair(Scalar real, Scalar imaginary) : real_{real}, imaginary_{imaginary} {}
    Scalar real() const { return real_; }
    Scalar imaginary() const { return imaginary_; }
private:
    Scalar real_;
    Scalar imaginary_;
};

struct Base {
    virtual ~Base() = default;
};
struct Derived : Base {};

int main()
{
    // int 是算术类型，string 不是；结论在编译期取得。
    static_assert(is_arithmetic_type<int>(), "int is arithmetic");
    static_assert(!is_arithmetic_type<std::string>(), "string is not arithmetic");
    NumberPair<int> value{3, 4};
    std::cout << std::boolalpha;
    std::cout << "int=" << is_arithmetic_type<int>() << " string=" << is_arithmetic_type<std::string>() << '\n';
    // 基类关系为真，不保证公开且无歧义的指针转换。
    std::cout << "base_of=" << std::is_base_of<Base, Derived>::value << '\n';
    // 虚析构是类型属性，无需分配对象就能查询。
    std::cout << "virtual_destructor=" << std::has_virtual_destructor<Base>::value << '\n';
    std::cout << "real=" << value.real() << " imaginary=" << value.imaginary() << '\n';
}
