// 对应《A Tour of C++》第三版 §11.9；原书第 150—150 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // path 的构造不访问磁盘；组合路径不等于创建目录或文件。
    const auto path = std::filesystem::path{"project"} / "src" / "lesson.cpp";
    assert(path.filename() == "lesson.cpp" && path.extension() == ".cpp");
    std::cout << "path: " << path.generic_string() << '\n';
    std::cout << "parent: " << path.parent_path().generic_string() << '\n';
    std::cout << "extension: " << path.extension().generic_string() << '\n';
}
