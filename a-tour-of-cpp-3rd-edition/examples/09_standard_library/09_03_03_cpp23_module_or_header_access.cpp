// 对应《A Tour of C++》第三版 §9.3.3；原书第 123—123 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // 本例实际导入标准库模块；兼容头文件构建由 CMake 显式启用。
    const std::string message{"standard declarations available"};
    assert(!message.empty());
    std::cout << message << '\n';
    std::cout << "C++23 standard library modules: require toolchain configuration\n";
}
