// 对应《A Tour of C++》第 3 版 §1.4.2，原书第 8–9 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    double d1 = 2.3;
    double d2{2.3};
    double d3 = {2.3};
    const std::complex<double> real = 1;
    const std::complex<double> z2{d1, d2};
    const std::complex<double> z3 = {d1, d2};
    const std::vector<int> values{1, 2, 3, 4, 5, 6};
    // auto 避免重复写类型；使用 = 的列表初始化则得到 initializer_list。
    auto integer = 123;
    auto flag{true};
    auto list = {1, 2, 3};
    static_assert(std::is_same<decltype(integer), int>::value, "int deduced");
    static_assert(std::is_same<decltype(flag), bool>::value, "bool deduced");
    assert(values.size() == 6 && list.size() == 3);
    std::cout << "double forms = " << d1 << ' ' << d2 << ' ' << d3 << '\n';
    std::cout << "complex = " << real << ' ' << z2 << ' ' << z3 << '\n';
    std::cout << std::boolalpha << "auto = " << integer << ' ' << flag
              << ", list size = " << list.size() << '\n';
}
