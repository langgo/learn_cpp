/*
文件：examples/14_ranges/14_05_02_bounded_sentinel_and_iterator_requirements.cpp
示例：同时检查分隔符与物理边界的哨兵
作用：从问候文本复制换行前的字符，再复制没有换行的 bounded；两次都检查字符指针在有效边界内停止。
知识点：
  - 末尾对象（哨兵）可以和用于前进的迭代器是不同类型。
  - 先检查是否到达物理末尾，再读字符，避免读到有效范围外。
  - sentinel_for 检查结束比较；sized_sentinel_for 还要求能直接算出正确距离。
  - back_inserter 把读到的字符逐个追加进目标 string。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.5.2，原书第 192—193 页。
*/

#include <cassert>

import std;

// 到指定字符或选定的范围末尾就结束；哨兵使用原字符数组，不负责释放，使用期间数组必须还在。
struct Sentinel {
    const char* physical_end{};
    char stop{};

    // position 必须在有效字符范围内，或刚好等于 physical_end；这个函数不能检查任意指针是否合法。
    friend bool operator==(const char* position, Sentinel sentinel)
    {
        // 先比较边界；已到边界时 || 右边不再执行，不会读取 *position。
        return position == sentinel.physical_end || *position == sentinel.stop;
    }
};

static_assert(std::sentinel_for<Sentinel, const char*>);
static_assert(!std::sized_sentinel_for<Sentinel, const char*>);
static_assert(std::contiguous_iterator<const char*>);
static_assert(std::output_iterator<int*, int>);

int main()
{
    const char message[]{"Hello, World!\nBye for now\n"};
    const char* first = message;
    const char* last = message + sizeof(message) - 1;
    std::string output;

    std::ranges::copy(first, Sentinel{last, '\n'}, std::back_inserter(output));

    assert(output == "Hello, World!");

    std::cout << output << '\n';

    const char no_delimiter[]{"bounded"};
    const char* start = no_delimiter;

    // finish 指向字符串末尾的空字符；复制到这里就结束，不复制空字符，也不要求输入一定有换行。
    const char* finish = no_delimiter + sizeof(no_delimiter) - 1;
    std::string bounded;
    std::ranges::copy(start, Sentinel{finish, '\n'}, std::back_inserter(bounded));

    assert(bounded == "bounded");

    std::cout << bounded << '\n';
}
