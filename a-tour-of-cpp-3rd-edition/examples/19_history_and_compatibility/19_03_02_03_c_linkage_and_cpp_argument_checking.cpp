// 对应《A Tour of C++》第 3 版 §19.3.2.3（Linkage）；原书第 271 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

extern "C" int add_values(int first, int second);
extern "C" int add_values(int first, int second) { return first + second; }
int twice(int value) { return value * 2; }
double twice(double value) { return value * 2; } // C++ 链接允许函数重载。
int main()
{
    const int sum = add_values(2, 3);
    const int doubled = twice(sum);
    assert(sum == 5 && doubled == 10);
    std::cout << "c_linkage_sum=" << sum << " cpp_overload=" << doubled << '\n';
}
