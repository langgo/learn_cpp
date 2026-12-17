/*
文件：examples/11_io_and_filesystem/11_10_checked_stream_conversion_and_formatting.cpp
示例：确认整数读入成功后，再格式化输出
作用：首次 I/O 前关闭 C 与 C++ 标准流的同步，从字符串读入 42，检查结果并输出格式化文本。
知识点：
  - sync_with_stdio(false) 关闭 C 与 C++ 标准流的同步，调用时间选在首次 I/O 前。
  - 先检查提取是否成功，再使用读入的整数。
  - format 返回一个字符串，不改变 cout 后续的格式设置。
背景与标准：
  对应《A Tour of C++》第三版 §11.10；原书第 154—156 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    // 本例只使用 C++ I/O，首次读写前关闭与 C stdio 的同步。
    std::ios_base::sync_with_stdio(false);
    std::istringstream input{"42"};
    int value = 0;

    // 先检查 >> 是否读成功；即使 value 已初始化为 0，也不能省掉检查。
    if (!(input >> value)) return 1;
    const auto output = std::format("checked value: {}", value);

    assert(value == 42 && output == "checked value: 42");

    std::cout << output << '\n';
}
