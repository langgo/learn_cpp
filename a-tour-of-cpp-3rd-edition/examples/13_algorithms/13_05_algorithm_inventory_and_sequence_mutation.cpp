/*
文件：examples/13_algorithms/13_05_algorithm_inventory_and_sequence_mutation.cpp
示例：组合计数、筛选、合并和移动算法
作用：先把 0 到 5 平方，再还原前三项；接着统计 2 的个数、筛出偶数、合并升序序列、移动字符串并检查降序排序。
知识点：
  - [begin, begin+3) 只处理前三项，不包含第四项。
  - merge 的两个输入要按同一规则排好；equal_range 也依赖对应的排列条件。
  - back_inserter 追加新元素；move 转移元素内容，不删除源容器的元素。
  - 用 greater 排出的降序结果，也要用 greater 检查是否有序。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.5，原书第 181—183 页。
*/

#include <cassert>

import std;

int main()
{
    std::vector<int> values{0, 1, 2, 3, 4, 5};
    std::ranges::for_each(values, [](int& value) { value *= value; });

    // 这里只处理下标 0、1、2，不包含下标 3；后三项仍保留平方值。
    std::for_each(values.begin(), values.begin() + 3, [](int& value) {
        value = static_cast<int>(std::sqrt(static_cast<double>(value)));
    });

    assert(values.size() == 6);

    for (std::size_t index = 0; index < values.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << values[index];
    std::cout << '\n';

    const std::vector<int> input{1, 2, 2, 3, 4};

    assert(std::ranges::count(input, 2) == 2);
    assert(std::ranges::count_if(input, [](int value) { return value % 2 == 0; }) == 3);

    auto replaced = input;
    std::ranges::replace(replaced, 2, 20);
    std::ranges::replace_if(replaced, [](int value) { return value > 10; }, 2);

    assert(replaced == input);

    std::vector<int> even;
    std::ranges::copy_if(input, std::back_inserter(even), [](int value) { return value % 2 == 0; });
    std::vector<int> merged;
    const std::vector<int> more{0, 2, 5};

    // 两份输入都已升序排列；merge 合并后仍是升序，重复的 2 也保留下来，后面的 equal_range 才能找到它们。
    std::ranges::merge(input, more, std::back_inserter(merged));
    const auto equal = std::ranges::equal_range(merged, 2);

    assert(std::ranges::distance(equal) == 3 && even.size() == 3);

    // 先给 target 创建两个字符串供赋值；move 不会把 source 的两个元素删掉。
    std::vector<std::string> source{"red", "blue"}, target(source.size());
    std::ranges::move(source, target.begin());

    // 源字符串移动后还能正常销毁或重新赋值，但内容未指定；不假定它们一定变空。
    assert(source.size() == 2 && target[0] == "red" && target[1] == "blue");

    auto descending = merged;
    std::ranges::sort(descending, std::greater<>{});

    // 前面按 greater 排成降序，这里也用 greater 检查，不能按默认升序检查。
    assert(std::ranges::is_sorted(descending, std::greater<>{}));

    std::cout << "even count=" << even.size() << " equal twos=" << std::ranges::distance(equal) << '\n';
    std::cout << "sum=" << std::accumulate(input.begin(), input.end(), 0) << '\n';
}
