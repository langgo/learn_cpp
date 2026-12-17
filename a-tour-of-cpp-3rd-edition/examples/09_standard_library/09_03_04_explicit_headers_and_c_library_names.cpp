/*
文件：examples/09_standard_library/09_03_04_explicit_headers_and_c_library_names.cpp
示例：查找元素并调用标准数学函数
作用：在 1、2、3 中找到 2，再输出找到的值、-4 的绝对值和 9 的平方根。
知识点：
  - find 找不到时返回 end()；确认找到元素后才能读取迭代器指向的值。
  - std::abs 和 std::sqrt 分别计算绝对值和平方根。
  - 本例导入标准库模块；改用头文件构建时，要包含这些名字对应的头文件。
背景与标准：
  对应《A Tour of C++》第三版 §9.3.4；原书第 123—124 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    const std::vector<int> values{1, 2, 3};

    // 改用头文件时，要直接包含 find、abs、sqrt 各自对应的头文件，不靠其他头文件顺便引入。
    const auto position = std::find(values.begin(), values.end(), 2);

    // end() 没有可读取的元素；这里先确认找到 2，再读取 position 指向的值。
    assert(position != values.end());

    std::cout << "found: " << *position << "; abs: " << std::abs(-4)
              << "; sqrt: " << std::sqrt(9.0) << '\n';
}
