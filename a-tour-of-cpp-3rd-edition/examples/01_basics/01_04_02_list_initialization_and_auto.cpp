/*
文件：examples/01_basics/01_04_02_list_initialization_and_auto.cpp
示例：列表初始化与 auto 推导差异
作用：比较 double、complex 和 vector 怎样初始化，再检查 auto 用单个值或列表会得到什么类型。
知识点：
  - 花括号初始化会拒绝窄化转换，防止某些数值信息丢失。
  - 用花括号列出 vector 元素，与按元素数量构造的任务不同。
  - auto x = {…} 得到 initializer_list；按当前规则，auto x{一个元素} 从该元素推导类型。
背景与标准：
对应《A Tour of C++》第 3 版 §1.4.2，原书第 8–9 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++17；具体规则见本节文档。
*/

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

    // 这六个值都会成为元素；这里没有按“元素数量和重复值”构造容器。
    const std::vector<int> values{1, 2, 3, 4, 5, 6};

    // 编译器根据 123 推导出 int，auto 省去再次写类型名。
    auto integer = 123;

    // 按当前规则，auto flag{true} 从单个元素推导出 bool。
    auto flag{true};

    // 这里使用 = 和花括号，list 推导为 initializer_list<int>，保存一个初值列表。
    auto list = {1, 2, 3};

    static_assert(std::is_same<decltype(integer), int>::value, "int deduced");
    static_assert(std::is_same<decltype(flag), bool>::value, "bool deduced");
    assert(values.size() == 6 && list.size() == 3);

    std::cout << "double forms = " << d1 << ' ' << d2 << ' ' << d3 << '\n';
    std::cout << "complex = " << real << ' ' << z2 << ' ' << z3 << '\n';
    std::cout << std::boolalpha << "auto = " << integer << ' ' << flag
              << ", list size = " << list.size() << '\n';
}
