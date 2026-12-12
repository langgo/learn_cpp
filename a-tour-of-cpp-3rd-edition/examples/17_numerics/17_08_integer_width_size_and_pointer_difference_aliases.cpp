// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.8；书页 234。
// 重点：精确宽度、至少宽度、对象大小和同数组指针差。
#include <cassert>
#include <cstdint> // INT32_MAX 用于判断精确宽度类型；宏不会由 std 模块导出。
import std;

int main()
{
    // 至少宽度类型有标准要求，不假定它恰为 64 位。
    std::uint_least64_t counter = 100000;
    static_assert(std::numeric_limits<std::uint_least64_t>::digits >= 64,
                  "at least 64 value bits required");
    const int values[]{10, 20, 30, 40};
    // sizeof 的结果类型是 size_t；这里把字节数换算为元素数。
    const std::size_t count = sizeof(values) / sizeof(values[0]);
    // 两指针属于同一数组，差值含符号；结果须能由 ptrdiff_t 表示。
    const std::ptrdiff_t distance = (values + 1) - (values + 3);
    assert(count == 4 && distance == -2 && counter == 100000);
    std::cout << "count=" << count << " backward distance=" << distance
              << " counter=" << counter << '\n';
    // 精确宽度别名是可选的；宏与别名由同一头文件提供。
#ifdef INT32_MAX
    const std::int32_t packet_id = 123;
    static_assert(std::numeric_limits<std::int32_t>::digits == 31, "32-bit signed type");
    std::cout << "int32_t available: id=" << packet_id << '\n';
#else
    std::cout << "int32_t unavailable in this implementation\n";
#endif
}
