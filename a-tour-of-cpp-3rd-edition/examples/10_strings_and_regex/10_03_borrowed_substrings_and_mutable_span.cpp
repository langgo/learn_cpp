// 对应《A Tour of C++》第三版 §10.3；原书第 128—130 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

std::string cat(std::string_view left, std::string_view right)
{
    // 结果必须拥有拼接内容；不能返回指向局部字符串的视图。
    std::string result{left};
    result += right;
    return result;
}
void lower(std::span<char> text)
{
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
    // 视图末尾不保证有零，输出时必须使用其长度。
    std::cout.write(prefix.data(), static_cast<std::streamsize>(prefix.size()));
    std::cout << '\n';
    try { (void)prefix.at(2); }
    catch (const std::out_of_range&) { std::cout << "view at: out_of_range\n"; }
    lower(std::span<char>{king.data(), king.size()});
    std::cout << king << '\n';
}
