/*
文件：examples/10_strings_and_regex/10_03_borrowed_substrings_and_mutable_span.cpp
示例：读取字符串片段，再直接修改原字符
作用：用不同字符串片段拼接结果，按前缀长度输出字符，再通过 span 把 Harold 改成小写。
知识点：
  - string_view 读取已有字符，不复制、不释放，也不会让原字符串活得更久。
  - cat 返回保存了全部拼接字符的 string，调用结束后结果仍可使用。
  - 视图结束的位置不一定有零字符，输出时要同时给出长度。
  - span<char> 可以修改原存储里的字符；它不复制这段存储，也不负责释放。
背景与标准：
  对应《A Tour of C++》第三版 §10.3；原书第 128—130 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// 读取 left 和 right 指向的现有字符，调用期间这些字符必须有效；返回的新 string 自己保存结果。
// 结果的字符不会随着函数内局部变量的销毁而失效。
std::string cat(std::string_view left, std::string_view right)
{
    std::string result{left};
    result += right;
    return result;
}

// 直接把 text 指向的字符改成小写；span 不负责释放，调用期间原来的可写存储必须还在。
void lower(std::span<char> text)
{
    // tolower 只接受 EOF 或 unsigned char 范围内的值；先转换，再把结果转回 char。
    for (char& ch : text)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
}

int main()
{
    using namespace std::literals::string_view_literals;
    std::string king{"Harold"};

    std::cout << cat(king, "William") << '\n' << cat(king, king) << '\n';
    std::cout << cat("Edward", "Stephen"sv) << '\n' << cat("Canute"sv, king) << '\n';
    std::cout << cat({king.data(), 2}, "Henry"sv) << '\n';
    std::cout << cat({king.data(), 2}, {king.data() + 2, 4}) << '\n';

    const std::string_view prefix{king.data(), 2};

    assert(prefix == "Ha");

    // prefix 后面不一定是零字符；同时传入指针和长度，只输出它包含的两个字符。
    std::cout.write(prefix.data(), static_cast<std::streamsize>(prefix.size()));
    std::cout << '\n';

    try { (void)prefix.at(2); }
    catch (const std::out_of_range&) { std::cout << "view at: out_of_range\n"; }

    // 只改 king 里现有的字符，没有换存储；prefix 仍能读取同一位置，也会看到修改。
    lower(std::span<char>{king.data(), king.size()});

    std::cout << king << '\n';
}
