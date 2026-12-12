// 对应《A Tour of C++》第 3 版 §19.3.1（C and C++ Are Siblings）；原书第 268 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

struct Record {
    int id;
    std::string name; // 使用 C++ 用户类型时，结构体成员遵循各自类型的值语义。
};
int main()
{
    Record original{1, "first"};
    Record copy = original;
    copy.name = "second";
    assert(original.name == "first" && copy.name == "second");
    std::cout << original.id << ':' << original.name << ' ' << copy.id << ':' << copy.name << '\n';
}
