// 对应《A Tour of C++》第三版 §11.7.1；原书第 147—147 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // unitbuf 在每次输出操作后刷新；这不代表 cerr 完全没有缓冲。
    const bool errors_flush = (std::cerr.flags() & std::ios_base::unitbuf) != 0;
    const bool input_tied = std::cin.tie() == &std::cout;
    assert(errors_flush && input_tied);
    std::cout << std::boolalpha << "cerr unitbuf: " << errors_flush << '\n';
    std::cout << "cin tied to cout: " << input_tied << '\n';
    std::cout << "roles: cout=output cerr=errors clog=logs cin=input\n";
}
