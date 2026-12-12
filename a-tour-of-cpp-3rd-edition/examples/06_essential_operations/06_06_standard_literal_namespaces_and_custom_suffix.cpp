// 对应《A Tour of C++》第三版 §6.6；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;

constexpr std::complex<double> operator""_imag(long double value) noexcept {
    // 用户定义的后缀以下划线开头；浮点字面量以 long double 传入。
    return {0, static_cast<double>(value)};
}

int main() {
    using namespace std::literals::chrono_literals;
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    using namespace std::literals::complex_literals;
    const auto owned = "Surprise!"s;
    constexpr auto view = "Surprise!"sv;
    constexpr auto duration = 2min + 3s;
    constexpr auto standard = 47.0 + 12.7i;
    constexpr auto custom = 2.0 + 3.0_imag;
    constexpr auto original = 2.7182818 + 6.283185i;
    static_assert(view.size() == 9 && duration.count() == 123, "literal values");
    assert(owned == view && std::abs(standard.imag() - 12.7) < 1e-10);
    std::cout << "string=" << owned << ", view size=" << view.size() << '\n';
    std::cout << "seconds=" << duration.count() << '\n';
    std::cout << "standard=" << standard.real() << ',' << standard.imag() << '\n';
    std::cout << "custom=" << custom.real() << ',' << custom.imag() << '\n';
    std::cout << "original=" << original.real() << ',' << original.imag() << '\n';
}
