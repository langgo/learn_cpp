/*
文件：examples/12_containers/12_09_container_choice_and_stability_checks.cpp
示例：按修改方式判断元素地址是否稳定
作用：给 vector 预留空间后追加 3，再向 map 加入第二个键；检查先前保存的两个元素地址都还能用。
知识点：
  - vector 尾部追加不超过容量时，原元素不会搬走。
  - map 插入其他键不会使原元素的指针、引用和迭代器失效。
  - 地址是否还能用，要看做了什么修改；不能把这两次操作的结论推广到所有插删。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.9，原书第 170—172 页。
*/

#include <cassert>

import std;

int main()
{
    std::vector<int> sequence{1, 2};
    sequence.reserve(8);
    const int* first = &sequence.front();

    // 本次尾部追加还有空位，所以 first 还能用；一旦追加超过容量，旧元素地址就不能再用。
    sequence.push_back(3);

    assert(first == &sequence.front());

    std::map<int, int> indexed{{1, 10}};
    const int* mapped = &indexed.at(1);

    // 插入键 2 不会搬走键 1 的值；删除键 1 后，mapped 就不能再用。
    indexed.emplace(2, 20);

    assert(mapped == &indexed.at(1));

    // 这里只读取仍有效的地址；vector 即使预留了空间，中间插删仍会影响其后的位置。
    std::cout << "reserved first=" << *first << '\n';
    std::cout << "stable mapped=" << *mapped << '\n';
}
