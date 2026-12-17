/*
文件：examples/17_numerics/17_08_integer_width_size_and_pointer_difference_aliases.cpp
示例：区分整数至少多少位或恰好多少位，再算数组大小和指针差
作用：使用至少 64 位的计数器，计算四元素数组长度和反向指针差，再根据精确宽度类型是否可用展示 int32_t。
知识点：
  - least 类型保证至少有指定的位数；精确宽度类型要等实现有合适类型时才提供。
  - size_t 用于对象大小，为无符号整数类型。
  - ptrdiff_t 保存带正负号的指针差；两指针要属于同一数组，差值不能超出这个类型的范围。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.8；书页 234。
  重点：区分恰好多少位与至少多少位，计算数组大小和同一数组内的指针差。
*/

#include <cassert>
#include <cstdint> // INT32_MAX 用于判断精确宽度类型；宏不会由 std 模块导出。

import std;

int main()
{
    // 至少宽度类型只保证位数下限，不假定它恰为 64 位。
    std::uint_least64_t counter = 100000;

    static_assert(std::numeric_limits<std::uint_least64_t>::digits >= 64,
                  "at least 64 value bits required");

    const int values[]{10, 20, 30, 40};

    // sizeof 的结果类型是 size_t；这里把字节数换算为元素数。
    // values 此处仍是完整数组，所以 sizeof 得到整个数组大小；退化为指针后不能用此式计算元素个数。
    const std::size_t count = sizeof(values) / sizeof(values[0]);

    // 两指针都在同一数组里，反向相减得到负数；结果不能超出 ptrdiff_t 范围。
    const std::ptrdiff_t distance = (values + 1) - (values + 3);

    assert(count == 4 && distance == -2 && counter == 100000);

    std::cout << "count=" << count << " backward distance=" << distance
              << " counter=" << counter << '\n';

    // 精确宽度别名是可选的；宏与别名由同一头文件提供。
#ifdef INT32_MAX
    // 此声明只在 INT32_MAX 宏存在时编译，避免假定所有实现都提供精确 32 位类型。
    const std::int32_t packet_id = 123;

    static_assert(std::numeric_limits<std::int32_t>::digits == 31, "32-bit signed type");

    std::cout << "int32_t available: id=" << packet_id << '\n';
#else
    std::cout << "int32_t unavailable in this implementation\n";
#endif
}
