/*
文件：examples/12_containers/12_02_vector_initialization_capacity_and_copy.cpp
示例：vector 的初始化、预留容量与独立副本
作用：比较 (4, 2) 和 {4, 2} 的元素数。再预留空间、追加和扩展元素，修改副本，并读取流里的 8 和 9。
知识点：
  - (4, 2) 是四个值为 2 的整数；{4, 2} 是两个整数 4 和 2。
  - reserve 只准备空间；resize 改变元素数，新增的 int 初始化为零。
  - 在容量足够时尾部追加，旧元素地址还能用，但之前取得的 end() 迭代器不能再用。
  - 复制容器后两份元素各自独立；读整数遇到 stop 就结束。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.2，原书第 158—160 页。
*/

#include <cassert>

import std;

int main()
{
    std::vector<int> values{1, 2, 3, 4};
    const std::vector<std::string> empty;
    const std::vector<const int*> pointers(23);
    const std::vector<double> filled(32, 9.9);

    // (4, 2) 构造四个值为 2 的元素，{4, 2} 则构造两个元素，值分别是 4 和 2。
    const std::vector<int> sizes(4, 2);
    const std::vector<int> elements{4, 2};

    assert(empty.empty() && pointers[0] == nullptr && filled.size() == 32);

    std::cout << "parentheses=" << sizes.size() << " braces=" << elements.size() << '\n';

    // 先 reserve，再保存元素地址；这样本次追加不需要换一块存储空间。
    values.reserve(16);
    int* first = &values.front();
    const auto old_size = values.size();

    // 空间还够，原元素不会搬走，所以 first 还能用；之前取得的 end() 迭代器已不再指向末尾。
    values.push_back(5);

    assert(values.size() == old_size + 1 && first == &values.front());

    std::cout << "address retained=" << std::boolalpha << (first == &values.front()) << '\n';

    values.resize(7);

    assert(values[5] == 0 && values[6] == 0);

    // copy 保存另一份元素；改 copy[0] 不会改 values[0]。
    auto copy = values;
    copy[0] = 99;

    assert(values[0] == 1);

    std::istringstream input{"8 9 stop 10"};
    for (int value; input >> value;)
        values.push_back(value);
    for (std::size_t index = 0; index < values.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << values[index];
    std::cout << '\n';
}
