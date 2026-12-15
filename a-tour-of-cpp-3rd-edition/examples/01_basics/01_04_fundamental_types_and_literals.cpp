/*
文件：examples/01_basics/01_04_fundamental_types_and_literals.cpp
示例：基本类型、数值字面量与对象大小
作用：输出布尔值、字符和不同写法的数字，再显示各类型占多少字节。
知识点：
  - 数字分隔符和二进制字面量从 C++14 起可用，十六进制浮点字面量从 C++17 起可用。
  - sizeof 计算 C++ 字节数，sizeof(char) 始终为 1。
  - CHAR_BIT 和其他类型大小由实现决定，输出只说明本机结果。
背景与标准：
对应《A Tour of C++》第 3 版 §1.4，原书第 5–7 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++17；具体规则见本节文档。
*/

#include <cassert>
#include <climits>

import std;

int main()
{
    const bool ready{true};
    const char letter{'a'};

    // 数字中的单引号用来分组，1'066 的值仍是 1066。
    const int year{1'066};
    const unsigned mask{0b10101010};
    const double pi{0x1.921F'B544'42D1'8P+1};

    // sizeof 计算占多少个 C++ 字节；CHAR_BIT 给出一个字节有多少位。
    static_assert(sizeof(char) == 1, "char is one byte");
    assert(mask == 170 && 0334 == 220);

    std::cout << std::boolalpha << ready << ' ' << letter << ' ' << year << '\n';
    std::cout << "binary = " << mask << ", octal = " << 0334 << '\n';
    std::cout << std::setprecision(8) << "pi = " << pi << '\n';

    // sizeof(char) 保证为 1；其他类型占多少字节只显示本机结果，不作固定值断言。
    std::cout << "sizes = " << sizeof(bool) << ' ' << sizeof(char) << ' '
              << sizeof(int) << ' ' << sizeof(double) << ' ' << sizeof(unsigned)
              << ", CHAR_BIT = " << CHAR_BIT << '\n';
}
