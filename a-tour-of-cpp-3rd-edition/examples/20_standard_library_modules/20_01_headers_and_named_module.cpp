/*
文件：examples/20_standard_library_modules/20_01_headers_and_named_module.cpp
示例：在同一程序中使用头文件和 std 模块
作用：先包含头文件，再导入 std，创建一个含三个整数的 vector，并检查它的大小。
知识点：
  - 头文件和模块提供的 std::vector 是同一个类型。
  - assert 是宏，要由 <cassert> 提供，不能只靠模块导入。
  - 可以逐步把头文件改为模块导入，不必一次改完整个项目。
背景与标准：
对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
教学重点：头文件与标准库具名模块能在同一程序中使用。
*/

// assert 由 <cassert> 提供；只导入模块还不能使用这个宏。
#include <cassert>
#include <vector>

// 先包含头文件，再导入模块，使用的仍是同一个 std::vector 类型。
import std;

int main()
{
    const std::vector<int> values{1, 2, 3};

    assert(values.size() == 3);

    std::cout << "header + std module: true\n";
}
