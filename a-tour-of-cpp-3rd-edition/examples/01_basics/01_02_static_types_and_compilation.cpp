// 对应《A Tour of C++》第 3 版 §1.2，原书第 2–2 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    // int 和 for 属于语言；vector 和 cout 属于标准库。
    const std::vector<int> values{2, 3, 4};
    int total{0};
    for (int value : values) {
        total += value;
    }
    // 表达式类型在编译期确定，不依赖本次运行的数据。
    static_assert(std::is_same<decltype(total), int>::value, "static type");
    assert(total == 9);
    std::cout << "statically typed total = " << total << '\n';
}
