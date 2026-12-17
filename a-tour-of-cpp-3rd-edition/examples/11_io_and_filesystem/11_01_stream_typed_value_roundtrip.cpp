/*
文件：examples/11_io_and_filesystem/11_01_stream_typed_value_roundtrip.cpp
示例：把值写成文本，再按类型读回
作用：把 c 和 123 写入内存字符串，按 char 和 int 读回检查，并验证宽字符流写入的结果。
知识点：
  - 插入整数会生成表示它的字符，不是复制整数对象的内存字节。
  - 提取操作按目标类型解析文本，失败时在流中记录状态。
  - ostringstream 保存字符缓冲，str() 返回一份独立字符串。
  - 宽字符流使用 wchar_t；它不保证终端显示效果或某一种 Unicode 编码。
背景与标准：
  对应《A Tour of C++》第三版 §11.1；原书第 137—138 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::ostringstream output;

    // 整数 123 写成字符 1、2、3，不是直接复制 int 在内存中的字节。
    output << 'c' << ' ' << 123;

    // str() 复制出文本，input 用这份文本建立自己的缓冲，再按 char 和 int 读取。
    std::istringstream input{output.str()};
    char letter = '\0';
    int number = 0;
    if (!(input >> letter >> number)) return 1;

    assert(letter == 'c' && number == 123);

    std::cout << "characters: " << output.str() << '\n';
    std::cout << "values: " << letter << ", " << number << '\n';

    // 这里比较内存中的宽字符串，不把它交给窄字符 cout，因此不依赖终端如何显示。
    std::wostringstream wide;

    wide << L'c' << ' ' << 123;

    assert(wide.str() == L"c 123");

    std::cout << "wide character roundtrip: true\n";
}
