/*
文件：examples/10_strings_and_regex/10_05_own_text_borrow_view_validate_identifier.cpp
示例：让只读视图和可写视图读取同一字符串
作用：检查 first_value 的标识符形式和前五个字符，再通过 span 把首字母改成 F，输出两个对象看到的内容。
知识点：
  - s 创建保存字符的 string，sv 创建读取字面量字符的 string_view。
  - regex_match 检查视图包含的全部字符。
  - string_view 和 span<char> 读取同一段字符；span 改写后，string_view 也能看到变化。
  - 字符串重新分配存储后，旧视图可能失效；本例只改现有首字符。
背景与标准：
  对应《A Tour of C++》第三版 §10.5；原书第 136—136 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    auto owner = "first_value"s;
    const std::string_view view{owner};
    const std::regex identifier{R"([_[:alpha:]]\w*)"};
    const bool accepted = std::regex_match(view.begin(), view.end(), identifier);

    // view.substr 直接读取前五个字符，不会创建新字符串；这里比较结果是否为 first。
    assert(accepted && view.substr(0, 5) == "first"sv);

    // writable 直接改写 owner 的字符；如果字符串增长导致存储换了位置，旧视图就不能再用。
    std::span<char> writable{owner.data(), owner.size()};

    // owner 非空，只改首字符不会换存储，所以 view 也会读到 F。
    writable.front() = 'F';

    std::cout << "owned: " << owner << "; borrowed: " << view << '\n';
}
