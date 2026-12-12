// 对应《A Tour of C++》第 3 版 §1.9，原书第 16–17 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    const int values[]{10, 20, 30, 40, 50, 60};
    const int* pointer{&values[3]};
    const std::ptrdiff_t offset{pointer - values};
    // 指针减法只在同一数组及其尾后位置内有定义。
    assert(offset == 3 && *pointer == 40);
    assert(pointer + 1 == &values[4]);
    const int result{values[1] + values[2]};
    std::cout << "element offset = " << offset << ", value = " << *pointer << '\n';
    std::cout << "next value = " << *(pointer + 1) << ", integer sum = " << result << '\n';
    std::cout << "array bytes = " << sizeof(values) << '\n';
}
