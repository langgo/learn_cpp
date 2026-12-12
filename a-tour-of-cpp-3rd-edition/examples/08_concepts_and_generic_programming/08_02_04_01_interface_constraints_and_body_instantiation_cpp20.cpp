// 对应《A Tour of C++》第三版 §8.2.4.1，书第 109 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：定义检查。
#include <cassert>
import std;

// 故意保留原例的不完整接口，供编译失败验证使用。
template<std::equality_comparable T>
bool weak_compare(T first, T second) { return first < second; }

template<typename T>
concept LessComparable = std::equality_comparable<T> && requires(const T& first, const T& second) {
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
