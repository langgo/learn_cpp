// 对应《A Tour of C++》§6.1，原书第 71—72 页。
// 来源说明：补充示例：原书引言没有排序程序，本代码组合标准库功能。
// 学习重点：以标准库组合存储、排序和输出。
// 最低标准：C++11。标准库提供存储、排序与输出。
// 直接包含各设施所属头文件；容器与算法是 STL 框架的一部分，I/O 则是标准库的另一部分。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    // vector 拥有字符串元素并管理其生命周期，程序只需表达要保存哪些值。
    std::vector<std::string> words{"vector", "string", "map"};
    // sort 操作半开迭代器范围，要求随机访问迭代器；vector 满足该要求，排序不增加容器元素数量。
    std::sort(words.begin(), words.end());
    // string 默认按字典序比较，不等同于自然语言区域化排序；用同一比较规则检查排序结果。
    assert(std::is_sorted(words.begin(), words.end()));
    // 通过 const 引用输出排序后的原元素，避免每次遍历都复制字符串。
    for (const auto& word : words) std::cout << word << '\n';
}
