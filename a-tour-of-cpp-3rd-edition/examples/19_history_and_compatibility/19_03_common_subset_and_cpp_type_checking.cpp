/*
文件：examples/19_history_and_compatibility/19_03_common_subset_and_cpp_type_checking.cpp
示例：使用 C 与 C++ 都支持的参数形式
作用：用指针和数量传入 1、2、3，求和得到 6，再通过 std::printf 输出。
知识点：
  - 这个函数的写法两种语言都支持；包含模块导入的整个程序仍是 C++。
  - 原始指针不检查长度，调用者要保证数组有足够元素，调用结束前不能销毁。
  - C++ 中使用标准 C 库名称时，要遵守对应头文件的命名空间规则。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.3（C/C++ Compatibility）；原书第 268 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 指针、元素数量和 int 返回值这套参数写法，C 与 C++ 都支持。
// 读取前 count 个元素，不负责释放；count 不能为负，数组必须有这些元素且调用结束前还在，累加过程中的中间和不能超出 int 范围。
int sum_values(const int* values, int count)
{
    int total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    return total;
}

int main()
{
    const int values[]{1, 2, 3};

    // values 有三个元素，调用时一直存在；求和函数只读取它们，不释放数组。
    const int total = sum_values(values, 3);

    assert(total == 6);

    // 按 <cstdio> 的规则使用 std::printf，不假定同时还有全局 ::printf。
    std::printf("common_sum=%d\n", total);
}
