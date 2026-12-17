/*
文件：examples/11_io_and_filesystem/11_07_stream_families_and_concrete_move.cpp
示例：通过通用流接口写入，再移动字符串流
作用：把 42 写入字符串流，检查它不能复制但能移动，并验证宽字符字符串流。
知识点：
  - 函数接收 ostream 引用，可写入不同具体流，不复制或接管流对象。
  - ostringstream 不能复制，但可以移动给另一个具体字符串流。
  - 检查移动后的目标内容，不假定源流仍保存原字符。
  - wostringstream 使用宽字符，str() 返回 wstring。
背景与标准：
  对应《A Tour of C++》第三版 §11.7；原书第 146—147 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

// 把整数写入调用者提供的流，可以是字符串流或文件流；调用期间该流必须仍然存活。
void write_value(std::ostream& output, int value)
{
    output << value;
}

int main()
{
    static_assert(!std::is_copy_constructible<std::ostringstream>::value, "streams cannot be copied");
    static_assert(std::is_move_constructible<std::ostringstream>::value, "concrete string streams can move");

    std::ostringstream original;
    write_value(original, 42);

    // 可以把这个字符串流移动给另一个对象；标准 cout 不能用同样方式按值移动。
    std::ostringstream moved{std::move(original)};

    // 只检查 moved 中的内容是 42，不假定 original 移动后还保存哪些字符。
    assert(moved.str() == "42");

    std::cout << "moved concrete stream: " << moved.str() << '\n';

    std::wostringstream wide;

    wide << L"wide";

    assert(wide.str() == L"wide");

    std::cout << "wide family: true\n";
}
