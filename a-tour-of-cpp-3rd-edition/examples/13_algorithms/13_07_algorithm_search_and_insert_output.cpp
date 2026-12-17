/*
文件：examples/13_algorithms/13_07_algorithm_search_and_insert_output.cpp
示例：筛选结果写入新容器并检查查找失败
作用：从 1、2、3、4 中把偶数复制进空 vector，得到 2、4；再查找 9，检查返回的是末尾位置。
知识点：
  - copy_if 只复制条件返回 true 的元素。
  - back_inserter 通过 push_back 追加元素，所以空容器也能接收结果。
  - find 返回 end 表示没找到；这个位置没有元素可以读取。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.7，原书第 183—184 页。
*/

#include <cassert>

import std;

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    std::vector<int> selected;

    // lambda 只检查是否为偶数；back_inserter 负责向 selected 追加新元素。
    std::ranges::copy_if(values, std::back_inserter(selected), [](int value) {
        return value % 2 == 0;
    });

    // 找不到 9 时返回 end；后面只比较返回值和 end，不能用 *missing 读取元素。
    const auto missing = std::ranges::find(values, 9);

    assert(missing == values.end() && selected == std::vector<int>({2, 4}));

    std::cout << selected[0] << ' ' << selected[1] << '\n';
    std::cout << "not found=" << std::boolalpha << (missing == values.end()) << '\n';
}
