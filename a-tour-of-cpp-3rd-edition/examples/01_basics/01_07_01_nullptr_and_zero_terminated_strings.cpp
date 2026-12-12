// 对应《A Tour of C++》第 3 版 §1.7.1，原书第 13–14 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int count_for(const char* text, char target)
{
    if (text == nullptr) { return 0; }
    int count{0};
    // 前提是有效零终止数组；终止条件检查字符，不是指针值。
    for (; *text != '\0'; ++text) {
        if (*text == target) { ++count; }
    }
    return count;
}

int count_while(const char* text, char target)
{
    if (text == nullptr) { return 0; }
    int count{0};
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
    const int empty{count_for("", 'l')};
    const int absent{count_while(nullptr, 'l')};
    assert(empty == 0 && absent == 0);
    std::cout << "for = " << first << ", while = " << second << '\n';
    std::cout << "empty = " << empty << ", null = " << absent << '\n';
}
