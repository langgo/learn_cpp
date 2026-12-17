/*
文件：examples/11_io_and_filesystem/11_09_portable_filesystem_path_navigation.cpp
示例：组成路径并取出文件名、父目录和扩展名
作用：连接 project、src 和 lesson.cpp，检查文件名与扩展名，再输出路径、父路径和扩展名。
知识点：
  - 构造和连接 path 只处理路径文本，不创建或查询磁盘文件。
  - operator/ 按路径组件连接，并按路径规则处理分隔符。
  - filename、parent_path 和 extension 分别取出文件名、父路径和扩展名。
  - generic_string 用通用分隔符显示路径，平台的原生存储形式仍可能不同。
背景与标准：
  对应《A Tour of C++》第三版 §11.9；原书第 150—150 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    // 这里仅组成路径文本，没有访问磁盘，也没有创建目录或文件。
    const auto path = std::filesystem::path{"project"} / "src" / "lesson.cpp";

    assert(path.filename() == "lesson.cpp" && path.extension() == ".cpp");

    // generic_string 用通用分隔符 / 显示路径，便于看清连接后的各个组件。
    std::cout << "path: " << path.generic_string() << '\n';
    std::cout << "parent: " << path.parent_path().generic_string() << '\n';
    std::cout << "extension: " << path.extension().generic_string() << '\n';
}
