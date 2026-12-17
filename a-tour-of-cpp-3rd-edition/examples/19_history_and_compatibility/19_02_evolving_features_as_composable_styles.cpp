/*
文件：examples/19_history_and_compatibility/19_02_evolving_features_as_composable_styles.cpp
示例：把不同版本加入的功能用在同一次计算中
作用：用 C++11 花括号初始化和范围 for，配合 C++20 filter 视图，把 1、2、3、4 中的偶数加起来得到 6。
知识点：
  - 新标准的功能可以和原有容器、循环一起使用，不必全部重写。
  - filter 直接读取原数据，遍历时才筛选，不会先复制结果。
  - 遍历视图时原容器必须还在，过滤条件此时才会执行。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2（C++ Feature Evolution）；原书第 263 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    // 用 C++11 的初始化和范围 for，配合 C++20 filter，只把偶数加起来。
    const std::vector<int> values{1, 2, 3, 4};
    auto even = values | std::views::filter([](int value) { return value % 2 == 0; });
    int total = 0;

    // 循环时才筛选元素；values 一直存在，期间没有修改或扩容，所以视图持有的迭代器仍然有效。
    for (int value : even) total += value;

    assert(total == 6);

    std::cout << "even_sum=" << total << '\n';
}
