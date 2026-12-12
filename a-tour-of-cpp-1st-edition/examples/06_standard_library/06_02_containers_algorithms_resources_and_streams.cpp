// 对应《A Tour of C++》§6.2，原书第 72 页。
// 来源说明：补充示例：原书本节只有分类与选择标准，本代码组合其中的设施。
// 学习重点：容器、算法、数值、资源管理和 I/O 的分工。
// 最低标准：C++11。容器、算法、字符串与数值功能可以组合。
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <memory>
#include <numeric>
#include <sstream>
#include <string>

int main()
{
    // array 属于专门用途的容器，大小是类型的一部分，四个整数直接包含在对象中。
    std::array<int, 4> values{{4, 1, 3, 2}};
    // 算法通过迭代器操作已有存储，不依赖它来自 vector 还是 array；这里原地重排元素。
    std::sort(values.begin(), values.end());
    // accumulate 来自 numeric，负责数值归约；初值 0 选择 int 累加，排序不改变本例整数和。
    const int total = std::accumulate(values.begin(), values.end(), 0);
    // map 按字符串键组织报告数据；数组大小固定为 4，因此这里转为 int 可表示。
    std::map<std::string, int> report{{"count", static_cast<int>(values.size())}, {"sum", total}};
    // unique_ptr 是资源管理工具，拥有该字符串并在离开作用域时释放；它不是容器算法框架本身。
    std::unique_ptr<std::string> label{new std::string{"summary"}};
    // 字符串流属于 I/O 框架，可先在内存中组合类型安全的文本，再交给标准输出。
    std::ostringstream output;
    output << *label << ": count=" << report.at("count") << ", sum=" << report.at("sum");
    // 这条断言只核对总和与最小项；是否完整有序，由后面的 is_sorted 另行检查。
    assert(total == 10 && values.front() == 1);
    std::cout << output.str() << '\n';
    // boolalpha 改变流的布尔值表示方式，不改变 is_sorted 的真假结果。
    std::cout << "sorted=" << std::boolalpha
              << std::is_sorted(values.begin(), values.end()) << '\n';
}
