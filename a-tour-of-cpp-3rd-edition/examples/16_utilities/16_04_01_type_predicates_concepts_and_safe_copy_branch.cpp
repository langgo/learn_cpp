// 对应《A Tour of C++》第 3 版 §16.4.1（Type Predicates）；书页 218。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
template<typename T>
concept Arithmetic = std::is_arithmetic_v<T>;
template<Arithmetic T>
struct Complex { T real; T imaginary; };
template<typename T, std::size_t Size>
void copy_values(const std::array<T, Size>& source, std::array<T, Size>& target)
{
    // 本示例要求两数组不重叠；仅给现有对象复制表示。
    if constexpr (std::is_trivially_copyable_v<T>) {
        if constexpr (Size != 0) std::memcpy(target.data(), source.data(), Size * sizeof(T));
    } else {
        for (std::size_t i = 0; i < Size; ++i) target[i] = source[i];
    }
}
int main()
{
    static_assert(Arithmetic<int> && !Arithmetic<std::string>);
    Complex<int> value{2, 3};
    std::array<int, 2> source{1, 2};
    std::array<int, 2> target{};
    copy_values(source, target);
    std::array<std::string, 2> words{"Ada", "Reg"};
    std::array<std::string, 2> copied{};
    copy_values(words, copied);
    assert(target == source && copied == words);
    std::cout << "arithmetic=" << value.real << ',' << value.imaginary
              << " copied=" << target[1] << ',' << copied[0] << '\n';
}
