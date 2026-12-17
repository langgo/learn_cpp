/*
文件：examples/01_basics/01_01_procedural_array_sum.cpp
示例：数组引用与范围 for 求和
作用：将数组 {1, 2, 3} 交给独立求和函数，输出并检查结果 6。
知识点：
  - 本例 sum 读取 {1, 2, 3} 后返回 6；参数是整个数组的引用，编译器仍能检查长度，不会把它改成首元素指针。
  - const 使函数不能通过参数修改元素，范围 for 逐个读取元素。
  - assert 检查结果是否为 6，cout 输出结果。
背景与标准：
对应《A Tour of C++》第 3 版 §1.1，原书第 1–2 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

// 评注：<cassert> 提供 assert 宏；预处理器会按配置的目录查找这个头文件。
// 对 Clang，<...> 搜索 -I、-isystem 和工具链默认目录；"..." 会先搜索包含它的文件所在目录。
// 具体怎样搜索由实现决定；Clang 根据工具链、SDK 和编译选项确定目录列表。
// 查询默认头文件搜索路径：clang++ -E -x c++ -v /dev/null
// -E 只预处理，-x c++ 指定语言，-v 显示详细配置；/dev/null 提供空输入。
// 查看 "#include <...> search starts here:" 与 "End of search list." 之间的目录。
// libc++ 的标准库头文件通常位于 include/c++/v1。
// 本项目第 3 版使用 LLVM 20：/opt/homebrew/opt/llvm@20/bin/clang++ -E -x c++ -v /dev/null
// 检查某次构建时，要使用同一个编译器，保留它的 -I、-isystem、SDK 等选项。
// 这条命令只查询头文件目录；链接标准库文件时使用的路径要另外配置。
#include <cassert>

import std;

// 返回三个整数的总和，不修改数组；参数是整个数组的引用，长度必须为 3。
int sum(const int (&values)[3])
{
    int result{0};

    // 每轮把一个元素复制到 value；这里只读取元素，不需要引用。
    for (int value : values) {
        result += value;
    }

    return result;
}

int main()
{
    // 数组长度省略后，编译器按三个初值确定长度；它能匹配上面长度为 3 的引用参数。
    const int values[]{1, 2, 3};
    const int result{sum(values)};

    // assert 是头文件提供的宏；本构建启用断言，结果不等于 6 时停止程序。
    assert(result == 6);

    std::cout << "sum = " << result << '\n';
}
