/*
文件：examples/09_standard_library/09_03_02_iterator_and_range_sort_names.cpp
示例：用两种 sort 接口排序同一组数据
作用：分别传入首尾迭代器和整个 vector 进行排序，再检查两个容器的结果相同。
知识点：
  - std::sort 读取首尾迭代器，处理从首位置到末位置之前的元素。
  - std::ranges::sort 也能直接接收整个 vector。
  - using 声明只让指定名字在当前作用域里可直接使用。
背景与标准：
  对应《A Tour of C++》第三版 §9.3.2；原书第 122—123 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::vector<int> traditional{3, 1, 2};
    std::vector<int> ranged = traditional;

    // std::sort 需要首尾位置；std::ranges::sort 可以直接接收整个 vector。
    std::sort(traditional.begin(), traditional.end());
    std::ranges::sort(ranged);
    {
        // 这个块里可以直接写 sort；离开块后，要再次写出 std::ranges::sort。
        using std::ranges::sort;
        sort(ranged);
    }

    assert(traditional == ranged);

    std::cout << "traditional == ranges: " << std::boolalpha << (traditional == ranged) << '\n';
}
