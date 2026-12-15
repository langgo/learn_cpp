/*
文件：examples/01_basics/01_07_01_nullptr_and_zero_terminated_strings.cpp
示例：空指针与零终止字符遍历
作用：用 for 和 while 分别统计 Hello! 中 l 的个数，再检查空字符串和 nullptr 都返回 0。
知识点：
  - nullptr 用来给指针赋空值，空指针不能解引用。
  - 本函数接收的非空字符数组必须以零字符结尾；零字符和空指针要分别判断。
  - 逐个移动指针时，在有效数组中的结尾零字符处停止。
背景与标准：
对应《A Tour of C++》第 3 版 §1.7.1，原书第 13–14 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

// 统计结尾零字符之前 target 出现了几次，空指针返回 0。
// 非空时，text 必须指向可访问且以零字符结尾的数组，读取期间数组必须一直有效。
int count_for(const char* text, char target)
{
    if (text == nullptr) { return 0; }
    int count{0};

    // 读到零字符就停止，所以结尾的零字符不计数。
    for (; *text != '\0'; ++text) {
        if (*text == target) { ++count; }
    }

    return count;
}

// 统计结尾零字符之前 target 出现了几次，空指针返回 0。
// 非空时，text 必须指向可访问且以零字符结尾的数组，读取期间数组必须一直有效。
int count_while(const char* text, char target)
{
    if (text == nullptr) { return 0; }
    int count{0};

    // 这里把当前字符转成 bool；字符为零时停止，不是在检查指针是否为空。
    while (*text) {
        if (*text == target) { ++count; }
        ++text;
    }

    return count;
}

int main()
{
    double* missing{nullptr};

    assert(missing == nullptr);

    const int first{count_for("Hello!", 'l')};
    const int second{count_while("Hello!", 'l')};

    assert(first == 2 && second == 2);

    // 空字符串包含一个结尾零字符，nullptr 则不指向字符；本函数对两者都返回 0。
    const int empty{count_for("", 'l')};
    const int absent{count_while(nullptr, 'l')};

    assert(empty == 0 && absent == 0);

    std::cout << "for = " << first << ", while = " << second << '\n';
    std::cout << "empty = " << empty << ", null = " << absent << '\n';
}
