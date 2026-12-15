/*
文件：examples/06_essential_operations/06_06_standard_literal_namespaces_and_custom_suffix.cpp
示例：标准字面量后缀与自定义虚部后缀
作用：构造字符串、视图、时长和复数，比较标准后缀与自定义后缀的结果。
知识点：
  - 先引入对应的字面量命名空间，才能使用 s、sv、min、i 等标准后缀。
  - s 创建自己保存字符的 string；sv 创建只使用已有字符、不负责释放的 string_view。
  - chrono 混合时长按公共周期运算，自定义浮点后缀接收 long double。
背景与标准：
  对应《A Tour of C++》第三版 §6.6；书内第 84 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 自己的后缀要以下划线开头；这里把传入的 long double 当作虚部，实部设为 0。
constexpr std::complex<double> operator""_imag(long double value) noexcept {
    return {0, static_cast<double>(value)};
}

int main() {
    using namespace std::literals::chrono_literals;
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    using namespace std::literals::complex_literals;
    const auto owned = "Surprise!"s;

    // view 只使用字面量里的字符，不负责释放；字面量一直存在到程序结束，所以这里不会引用失效数据。
    constexpr auto view = "Surprise!"sv;

    // 分钟与秒先转换到公共秒周期，所以这里 count() 表示 123 秒。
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
