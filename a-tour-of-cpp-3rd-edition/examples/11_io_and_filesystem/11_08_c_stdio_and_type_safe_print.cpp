// 对应《A Tour of C++》第三版 §11.8；原书第 149—150 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // 本例混用 printf 与 C++ 输出，保留默认 C/C++ 流同步以确定输出顺序。
    const int result = std::printf("C printf: an int %d and a string '%s'\n", 123, "Hello!");
    if (result < 0) return 1;
    std::cout << std::format("format: an int {} and a string '{}'\n", 123, "Hello!");
    std::println("print: an int {} and a string '{}'", 123, "Hello!");
    // 不执行错误的 %g/int 组合；类型不匹配会产生未定义行为。
    assert(result > 0);
}
