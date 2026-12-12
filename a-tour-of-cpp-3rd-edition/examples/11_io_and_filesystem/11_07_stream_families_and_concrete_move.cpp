// 对应《A Tour of C++》第三版 §11.7；原书第 146—147 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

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
    // 具体字符串流可移动；标准 cout 对象不能按值转移。
    std::ostringstream moved{std::move(original)};
    assert(moved.str() == "42");
    std::cout << "moved concrete stream: " << moved.str() << '\n';
    std::wostringstream wide;
    wide << L"wide";
    assert(wide.str() == L"wide");
    std::cout << "wide family: true\n";
}
