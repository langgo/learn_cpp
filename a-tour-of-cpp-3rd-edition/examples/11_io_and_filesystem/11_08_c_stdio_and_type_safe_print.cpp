/*
文件：examples/11_io_and_filesystem/11_08_c_stdio_and_type_safe_print.cpp
示例：用三种接口打印相同的数据
作用：分别用 printf、format 和 println 输出整数和字符串，再检查 printf 是否成功。
知识点：
  - 调用 printf 时，格式说明与参数类型要由调用者保证一致。
  - printf 成功返回写出的字符数，出错返回负值。
  - format 和 println 能检查格式与类型是否匹配；println 会再输出换行。
  - 本例混用 C 和 C++ 输出，保留默认的标准流同步设置。
背景与标准：
  对应《A Tour of C++》第三版 §11.8；原书第 149—150 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    // 这里同时用 printf 和 C++ 输出，保留默认同步设置来保持相对输出顺序。
    const int result = std::printf("C printf: an int %d and a string '%s'\n", 123, "Hello!");

    // printf 返回写出的字符数，出错时返回负数；返回值不是参数 123。
    if (result < 0) return 1;

    std::cout << std::format("format: an int {} and a string '{}'\n", 123, "Hello!");
    std::println("print: an int {} and a string '{}'", 123, "Hello!");

    // %g 需要 double，不能传 int；这个错误组合会产生未定义行为，这里不实际执行。
    assert(result > 0);
}
