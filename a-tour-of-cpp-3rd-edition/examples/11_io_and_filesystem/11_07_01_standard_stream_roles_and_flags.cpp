/*
文件：examples/11_io_and_filesystem/11_07_01_standard_stream_roles_and_flags.cpp
示例：检查标准流的输出用途和刷新设置
作用：检查 cerr 是否设置 unitbuf、cin 是否绑定 cout，再输出检查结果和标准流用途。
知识点：
  - cout 输出普通信息，cerr 输出错误，clog 输出日志，cin 读取输入。
  - cerr 默认设置 unitbuf，正常输出操作结束时会请求把缓冲内容送出。
  - cin 默认绑定 cout，常见输入操作前会先刷新 cout，使提示先送出。
背景与标准：
  对应《A Tour of C++》第三版 §11.7.1；原书第 147—147 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    // unitbuf 要求正常输出操作后送出缓冲内容；不能因此断定 cerr 没有缓冲区。
    const bool errors_flush = (std::cerr.flags() & std::ios_base::unitbuf) != 0;

    // cin 绑定 cout，读取前先刷新 cout，让已经写出的输入提示先送出。
    const bool input_tied = std::cin.tie() == &std::cout;

    assert(errors_flush && input_tied);

    std::cout << std::boolalpha << "cerr unitbuf: " << errors_flush << '\n';
    std::cout << "cin tied to cout: " << input_tied << '\n';
    std::cout << "roles: cout=output cerr=errors clog=logs cin=input\n";
}
