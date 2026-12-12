// 对应《A Tour of C++》§8.6；原书第 91—92 页。
// 教学重点：格式控制：数值基数、浮点精度、持久状态和一次性字段宽度。

#include <cassert>
#include <iomanip>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // 把整数格式变化放在独立流中，避免 hex、oct 的持久状态影响后面的 cout。
    std::ostringstream integers;
    // 默认十进制，hex 和 oct 改变后续整数的基数；输出文本变化，整数值保持不变。
    integers << 1234 << ',' << std::hex << 1234 << ',' << std::oct << 1234;
    assert(integers.str() == "1234,4d2,2322");
    std::cout << integers.str() << '\n';
    // 数值可在编译期初始化，格式化仍发生在运行时；十六进制尾数和指数位数可能因实现而异。
    constexpr double value = 123.456;
    // 依次比较一般、科学、十六进制与固定浮点形式；defaultfloat 显式恢复一般形式。
    // scientific 和 fixed 的精度指小数位数，一般形式指有效数字，hexfloat 不按该精度截短。
    std::cout << value << "; " << std::scientific << value << "; "
              << std::hexfloat << value << "; " << std::fixed << value << "; "
              << std::defaultfloat << value << '\n';
    // precision 持续作用于后续浮点输出，按精度舍入；这项设置不改变整数 123456 的输出。
    std::cout.precision(8);
    std::cout << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    // 减少有效数字会让 1234.56789 显示为 1235；这不是把原浮点对象重新赋值。
    std::cout.precision(4);
    std::cout << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::ostringstream fixed;
    // 独立流中用 setprecision(2) 指定两位小数，后面的 2.5 仍补为 2.50。
    fixed << std::fixed << std::setprecision(2) << 1.25 << ' ' << 2.5;
    assert(fixed.str() == "1.25 2.50");
    std::cout << "sticky fixed: " << fixed.str() << '\n';
    // setw 是下一字段的最小宽度，常在一次格式化后复位；第二个 42 不沿用五列宽度。
    std::cout << std::setw(5) << 42 << '|' << 42 << '\n';
}
