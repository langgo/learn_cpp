/*
文件：examples/11_io_and_filesystem/11_03_formatted_tokens_and_whole_lines.cpp
示例：分别读取一个词和完整一行
作用：读取整数和浮点数，对照两种姓名读取方式，处理数字后残留的换行，再读取长字符串。
知识点：
  - 默认 >> 跳过开头空白；读取 string 时，在下一段空白前停止。
  - getline 保留行内空格，并取走行尾换行，但不把换行存进结果。
  - 数字提取后换行还可能留在流中，接着调用 getline 前要先处理它。
  - string 会随输入增长，不会因为预设字符数组太小而越界，但分配仍可能失败。
背景与标准：
  对应《A Tour of C++》第三版 §11.3；原书第 139—141 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::istringstream numbers{" 1234\n12.34e5"};
    int integer = 0;
    double real = 0;
    if (!(numbers >> integer >> real)) return 1;

    assert(integer == 1234 && real > 1000000 && real < 2000000);

    std::cout << "numbers: " << integer << ' ' << real << '\n';

    std::istringstream token_input{"Eric Bloodaxe\n"};
    std::string token;

    // >> 读取 string 时遇到空格就停，只得到 Eric，后面的姓名还留在流里。
    if (!(token_input >> token)) return 1;

    std::cout << "Hello, " << token << "!\n";

    std::istringstream line_input{"Eric Bloodaxe\n"};
    std::string line;

    // getline 读到整行 Eric Bloodaxe，保留中间空格，并取走末尾换行。
    if (!std::getline(line_input, line)) return 1;

    std::cout << "Hello, " << line << "!\n";

    std::istringstream mixed{"7\nnext line\n"};
    int count = 0;
    if (!(mixed >> count)) return 1;

    // 数字 7 后面的换行还没读走；ignore 先跳过这一行剩下的字符和换行。
    mixed.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(mixed, line)) return 1;

    assert(count == 7 && line == "next line");

    std::cout << "after number: " << line << '\n';

    // 这些分号中间没有空白，>> 会把全部 4096 个字符读进同一个 string。
    std::istringstream large{std::string(4096, ';')};
    if (!(large >> token)) return 1;

    assert(token.size() == 4096);

    std::cout << "grown string length: " << token.size() << '\n';
}
