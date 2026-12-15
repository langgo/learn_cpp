/*
文件：examples/12_containers/12_04_forward_list_insert_after_and_count.cpp
示例：单链表的前驱操作与遍历计数
作用：在 2、3 前面插入 1，数出共有三个元素；再删掉首个元素，输出剩下的 2、3。
知识点：
  - forward_list 插入或删除时，要提供目标前一个位置。
  - before_begin 是首元素前的位置，那里没有元素可读。
  - 没有 size 接口；distance 必须走过所有元素才能数出长度。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.4，原书第 164—164 页。
*/

#include <cassert>

import std;

int main()
{
    std::forward_list<int> values{2, 3};

    // insert_after 要给出前一个位置；在 before_begin 后插入，就成了新的首元素。
    values.insert_after(values.before_begin(), 1);

    // 这里不能用两个迭代器相减来算长度；distance 要走完链表，元素越多花的时间越多。
    const auto count = std::distance(values.begin(), values.end());

    assert(count == 3);

    std::cout << "count=" << count << '\n';

    values.erase_after(values.before_begin());

    for (int value : values)
        std::cout << value << '\n';
}
