/*
文件：examples/11_io_and_filesystem/11_07_05_osyncstream_atomic_messages.cpp
示例：让两个线程各写一条完整消息
作用：两个线程把消息写入同一个字符串缓冲，等线程结束后检查消息，再排序显示。
知识点：
  - osyncstream 先保存本次写入的字符，在销毁时把这段内容一起写到目标缓冲。
  - 同一目标的全部并发写入都经过同步流时，每段内容不会被其他写入拆开。
  - join 等线程结束后，主线程再读取目标缓冲。
  - 两条消息谁先写完没有固定顺序，检查时只要求消息完整。
背景与标准：
  对应《A Tour of C++》第三版 §11.7.5；原书第 149—149 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::ostringstream target;
    // 每次调用把一条完整消息写入 target；所有调用结束前，target 必须还在。
    // 所有同时写入这个缓冲区的操作都要经过 osyncstream，才能保证消息不会被其他写入拆开。
    const auto write_message = [&target](int number) {
        // 每次调用有自己的 output，先保存本条消息，函数返回时销毁 output 并一起写出。
        std::osyncstream output{target};
        output << "worker " << number << ": complete\n";
    };
    std::thread first{write_message, 1};
    std::thread second{write_message, 2};
    first.join();
    second.join();

    // 等两个线程都结束后才读取 target，避免读取时还有线程正在写入。
    std::istringstream input{target.str()};
    std::array<std::string, 2> lines;
    if (!std::getline(input, lines[0]) || !std::getline(input, lines[1])) return 1;
    std::string extra;
    const bool extra_read = static_cast<bool>(std::getline(input, extra));

    assert(!extra_read);

    // 两条消息谁先写入不固定；检查完整性后，先排序再显示。
    std::sort(lines.begin(), lines.end());

    assert(lines[0] == "worker 1: complete" && lines[1] == "worker 2: complete");

    for (const auto& line : lines) std::cout << line << '\n';
    std::cout << "complete synchronized messages: 2\n";
}
