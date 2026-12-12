// 对应《A Tour of C++》第 3 版 §1.4，原书第 5–7 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
#include <climits>
import std;

int main()
{
    const bool ready{true};
    const char letter{'a'};
    const int year{1'066};
    const unsigned mask{0b10101010};
    const double pi{0x1.921F'B544'42D1'8P+1};
    // sizeof 的单位是 C++ 字节；每个字节的位数由 CHAR_BIT 给出。
    static_assert(sizeof(char) == 1, "char is one byte");
    assert(mask == 170 && 0334 == 220);
    std::cout << std::boolalpha << ready << ' ' << letter << ' ' << year << '\n';
    std::cout << "binary = " << mask << ", octal = " << 0334 << '\n';
    std::cout << std::setprecision(8) << "pi = " << pi << '\n';
    std::cout << "sizes = " << sizeof(bool) << ' ' << sizeof(char) << ' '
              << sizeof(int) << ' ' << sizeof(double) << ' ' << sizeof(unsigned)
              << ", CHAR_BIT = " << CHAR_BIT << '\n';
}
