/*
文件：examples/09_standard_library/09_03_03_cpp23_module_or_header_access.cpp
示例：导入标准库模块后使用字符串
作用：通过标准库模块创建并输出字符串，再提示模块构建需要工具链配置。
知识点：
  - C++23 的 std 模块让程序能使用 std 中的库声明。
  - 导入模块后，仍要用 std:: 指明名字来源，或在适当作用域引入名字。
  - 模块不提供 assert 宏；程序仍包含 cassert 来取得这个宏。
背景与标准：
  对应《A Tour of C++》第三版 §9.3.3；原书第 123—123 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。
*/

// std 模块不提供 assert 宏，仍要包含 cassert 才能使用它。
#include <cassert>

import std;

int main()
{
    // 本例通过模块取得库声明；要改成头文件构建，需在 CMake 中显式启用对应的兼容配置。
    const std::string message{"standard declarations available"};

    assert(!message.empty());

    std::cout << message << '\n';
    std::cout << "C++23 standard library modules: require toolchain configuration\n";
}
