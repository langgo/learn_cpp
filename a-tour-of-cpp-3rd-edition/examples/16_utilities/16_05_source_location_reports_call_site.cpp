/*
文件：examples/16_utilities/16_05_source_location_reports_call_site.cpp
示例：用 source_location 默认参数记录日志调用位置
作用：调用日志函数显示文件、行列和函数信息，并检查返回位置非零且文件名具有源码后缀。
知识点：
  - 把 current() 放在默认参数里，省略该参数时就记录调用日志的那一行。
  - source_location 保存源码位置；在日志函数体内调用 current()，记录的是日志函数内部那一行。
  - 输出的文件路径、列号和函数名写法可能随编译器和构建方式变化。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.5（source_location）；书页 222。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 输出传入的消息并返回源码位置，不保存 message；调用期间消息字符必须还在。
// 不传位置参数就记录调用处；传了位置参数就使用给定的位置。
std::source_location log(std::string_view message,
                        std::source_location location = std::source_location::current())
{
    std::cout << location.file_name() << ':' << location.line() << ':' << location.column()
              << ' ' << location.function_name() << " | " << message << '\n';

    return location;
}

int main()
{
    // 这里没传位置参数，所以记录下面调用 log 的那一行；传入位置时就使用给定的位置。
    const auto location = log("hello");

    assert(location.line() != 0 && std::string_view{location.file_name()}.ends_with(".cpp"));

    // 文件路径、列号和函数名的具体写法由实现决定，不用断言检查固定拼写。
}
