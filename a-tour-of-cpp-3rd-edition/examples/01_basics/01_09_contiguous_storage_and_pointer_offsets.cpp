/*
文件：examples/01_basics/01_09_contiguous_storage_and_pointer_offsets.cpp
示例：连续数组与指针的元素偏移
作用：取得六元素数组中第四个元素的地址，算出它与开头相隔 3 个元素，再访问下一个元素。
知识点：
  - 数组元素连续存放，可用下标或同一数组内的指针运算访问。
  - 指针差计算相隔几个元素，不是相隔多少字节。
  - 尾后指针指向最后一个元素之后，可用于范围计算，不能解引用。
背景与标准：
对应《A Tour of C++》第 3 版 §1.9，原书第 16–17 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

int main()
{
    const int values[]{10, 20, 30, 40, 50, 60};
    const int* pointer{&values[3]};

    // 这里的 values 转换成首元素指针；两个指针相减，结果类型是 ptrdiff_t。
    // 两个指针必须指向同一数组的元素或尾后位置，差值还须在 ptrdiff_t 范围内；这里都满足。
    const std::ptrdiff_t offset{pointer - values};

    assert(offset == 3 && *pointer == 40);
    assert(pointer + 1 == &values[4]);

    const int result{values[1] + values[2]};

    std::cout << "element offset = " << offset << ", value = " << *pointer << '\n';
    std::cout << "next value = " << *(pointer + 1) << ", integer sum = " << result << '\n';

    // sizeof 作用于数组时不会转换成指针，因此计算的是整个数组占多少字节。
    std::cout << "array bytes = " << sizeof(values) << '\n';
    std::cout << "pointer bytes = " << sizeof(pointer) << '\n';
}
