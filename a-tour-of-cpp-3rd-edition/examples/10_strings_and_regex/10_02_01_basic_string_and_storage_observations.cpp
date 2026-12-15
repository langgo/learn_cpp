/*
文件：examples/10_strings_and_regex/10_02_01_basic_string_and_storage_observations.cpp
示例：查看字符串容量和不同编码的长度
作用：输出两个字符串的长度和容量，再检查同一中文文本在 UTF-8、16、32 中占几个代码单元。
知识点：
  - string 就是 basic_string<char> 的别名。
  - size 计算已存入的代码单元，capacity 是当前存储能容纳的数量。
  - 短字符串是否放在对象内部、最多能放多长，由标准库实现决定。
  - u8string、u16string、u32string 分别存储 char8_t、char16_t、char32_t；代码单元数量不等于看到的字符数量。
背景与标准：
  对应《A Tour of C++》第三版 §10.2.1；原书第 127—128 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    static_assert(std::is_same_v<std::string, std::basic_string<char>>);

    std::string short_text{"Annemarie"};
    std::string long_text{"Annemarie Stroustrup"};

    // 容量是当前标准库的运行结果，不能据此规定短字符串最多多长或怎样存储。
    std::cout << "short size/capacity: " << short_text.size() << '/' << short_text.capacity() << '\n';
    std::cout << "long size/capacity: " << long_text.size() << '/' << long_text.capacity() << '\n';

    // 本例两个汉字各占三个 UTF-8 代码单元；其他字符可能占不同数量。
    const std::u8string utf8{u8"中文"};
    const std::u16string utf16{u"中文"};
    const std::u32string utf32{U"中文"};

    assert(utf8.size() == 6 && utf16.size() == 2 && utf32.size() == 2);

    // size 数的是代码单元；同一段中文在 UTF-8 中占的字节数比看到的汉字数多。
    std::cout << "code units UTF-8/16/32: " << utf8.size() << '/' << utf16.size() << '/' << utf32.size() << '\n';
}
