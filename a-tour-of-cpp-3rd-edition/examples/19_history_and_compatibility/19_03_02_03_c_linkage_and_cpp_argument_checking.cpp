/*
文件：examples/19_history_and_compatibility/19_03_02_03_c_linkage_and_cpp_argument_checking.cpp
示例：指定 C 链接，再按 C++ 规则检查调用
作用：调用 C 链接的 add_values 得到 5，再根据 int 实参选择 twice 的 int 重载，得到 10。
知识点：
  - extern "C" 指定函数的语言链接，函数体仍按 C++ 编译。
  - C 链接不关闭类型检查，调用仍要满足声明中的参数类型。
  - C++ 链接允许同名重载；实参是 int 时，本例选择 int 版本。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.3.2.3（Linkage）；原书第 271 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 声明和定义都指定 C 链接；调用时仍要按声明检查两个 int 参数。
extern "C" int add_values(int first, int second);
extern "C" int add_values(int first, int second) { return first + second; }

// twice 使用 C++ 链接，所以可以定义两个同名函数，分别接收 int 和 double。
int twice(int value) { return value * 2; }

double twice(double value) { return value * 2; }

int main()
{
    const int sum = add_values(2, 3);

    // sum 是 int，传给接收 int 的 twice 最合适，因此选择这个重载。
    const int doubled = twice(sum);

    assert(sum == 5 && doubled == 10);

    std::cout << "c_linkage_sum=" << sum << " cpp_overload=" << doubled << '\n';
}
