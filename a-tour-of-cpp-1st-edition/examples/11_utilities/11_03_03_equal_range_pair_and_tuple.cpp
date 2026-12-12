// 对应《A Tour of C++》§11.3.3（pair and tuple）；原书第 124 页。
// 重点：用 pair 表示查询区间，用 tuple 组合异构数据，并区分比较等价与对象相等。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

// 需要领域名称时定义 struct；通用组合可用 pair 或 tuple。
struct Record {
    std::string name;
    int value;
};

int main()
{
    // 输入已按比较器排序，名称顺序为 Ada、Reg、Reg。
    const std::vector<Record> records{{"Ada", 1}, {"Reg", 2}, {"Reg", 3}};
    // 仅比较 name；名称相同而 value 不同的记录仍等价。
    auto compare = [](const Record& left, const Record& right) {
        return left.name < right.name;
    };
    // first、second 界定半开匹配区间，second 不属于结果。
    auto range = std::equal_range(records.begin(), records.end(), Record{"Reg", 0}, compare);
    // 按比较等价查出两项，不是按 Record 的相等运算搜索。
    assert(std::distance(range.first, range.second) == 2);
    for (auto current = range.first; current != range.second; ++current) {
        std::cout << current->name << '=' << current->value << '\n';
    }
    // make_pair 推导 pair<int,bool>，表示结果及有效性。
    auto result = std::make_pair(7, true);
    // make_tuple 推导成员类型；其标准声明在 <tuple>。
    auto row = std::make_tuple(std::string{"Herring"}, 10, 1.23);
    assert(result.first == 7 && result.second);
    std::cout << "result=" << result.first << " valid=" << std::boolalpha << result.second << '\n';
    // get 的下标在编译期确定；tuple 不保证连续存储。
    std::cout << std::get<0>(row) << ' ' << std::get<1>(row) << ' ' << std::get<2>(row) << '\n';
}
