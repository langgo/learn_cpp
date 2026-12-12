// 对应《A Tour of C++》第三版 §9.3；原书第 121—121 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // 头文件提供声明，std:: 指明声明所属命名空间。
    const std::list<std::string> messages{"War is Peace", "Freedom is Slavery"};
    assert(messages.size() == 2);
    std::cout << messages.front() << '\n';
}
