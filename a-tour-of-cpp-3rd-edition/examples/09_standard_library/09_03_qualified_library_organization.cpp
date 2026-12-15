/*
文件：examples/09_standard_library/09_03_qualified_library_organization.cpp
示例：用 std:: 写清标准库名字的来源
作用：用字符串链表保存两条消息，检查元素个数并输出第一条。
知识点：
  - list<std::string> 中的每个 string 保存并管理自己的字符。
  - 模块或头文件提供声明，std:: 指明名字属于哪个命名空间。
  - front() 读取第一个元素，容器不能为空；本例一开始就放入两个元素。
背景与标准：
  对应《A Tour of C++》第三版 §9.3；原书第 121—121 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    // 模块提供这些声明，std:: 告诉编译器使用标准库中的名字。
    const std::list<std::string> messages{"War is Peace", "Freedom is Slavery"};

    assert(messages.size() == 2);

    // front() 不检查容器是否为空；这里已经放入两条消息，所以能读取第一条。
    std::cout << messages.front() << '\n';
}
