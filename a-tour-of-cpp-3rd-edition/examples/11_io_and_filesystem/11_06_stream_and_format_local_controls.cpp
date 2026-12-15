/*
文件：examples/11_io_and_filesystem/11_06_stream_and_format_local_controls.cpp
示例：对照流精度与单个字段的格式
作用：把两个 12.345 写成两位小数，再用 format 只限制第一个字段，比较两个结果。
知识点：
  - fixed 和 setprecision 共同设置小数位数，之后的浮点输出也按这个设置。
  - format 中的 .2f 只控制这一个字段，下一字段使用自己的格式。
  - format 返回一份 string，之后可以保存或输出这份字符结果。
背景与标准：
  对应《A Tour of C++》第三版 §11.6；原书第 143—143 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::ostringstream stream;

    // 流里设置两位小数后，两个值都按这个设置；format 只限制写有 .2f 的字段。
    stream << std::fixed << std::setprecision(2) << 12.345 << ' ' << 12.345;

    // 第一个字段输出两位小数，第二个字段没有这个限制，仍输出 12.345。
    const auto formatted = std::format("{:.2f} {}", 12.345, 12.345);

    assert(stream.str() == "12.35 12.35" && formatted == "12.35 12.345");

    std::cout << "stream: " << stream.str() << '\n' << "format: " << formatted << '\n';
}
