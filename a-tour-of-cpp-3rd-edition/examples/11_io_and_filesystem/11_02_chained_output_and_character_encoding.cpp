/*
文件：examples/11_io_and_filesystem/11_02_chained_output_and_character_encoding.cpp
示例：按类型输出字符或整数
作用：检查连续插入返回原流，再对照 char 字符与存为 int 的字符编码值。
知识点：
  - operator<< 返回原流的引用，所以可以接着写下一个值。
  - 同一个字符存成 int 后会按整数输出，存成 char 则按字符输出。
  - 字符对应的编码值由实现决定，不能把 ASCII 数值当作所有平台的保证。
背景与标准：
  对应《A Tour of C++》第三版 §11.2；原书第 138—139 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    int number{10};
    std::ostringstream output;

    // 每次 << 都返回 output 本身，所以还能接着写下一个值。
    auto& same_stream = (output << "the value of i is " << number << '\n');

    assert(&same_stream == &output);

    std::cout << output.str();

    const int code = 'b';
    const char letter = 'c';

    // code 是 int，输出编码数值；letter 是 char，输出字符 c。
    std::cout << 'a' << code << letter << '\n';

    // b 的编码数值由实现决定；这里只检查 'b' 转成 int 后与 code 相等。
    assert(code == static_cast<int>('b'));

    std::cout << "decimal text: " << 10 << '\n';
}
