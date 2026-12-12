// 对应《A Tour of C++》第 3 版 §1.1，原书第 1–2 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

// 函数只负责求和；数组引用保留元素个数，避免使用指针时丢失边界。
int sum(const int (&values)[3])
{
    int result{0};
    for (int value : values) {
        result += value;
    }
    return result;
}

int main()
{
    const int values[]{1, 2, 3};
    const int result{sum(values)};
    assert(result == 6);
    std::cout << "sum = " << result << '\n';
}
