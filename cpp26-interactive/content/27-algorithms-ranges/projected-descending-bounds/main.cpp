#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

struct Record {
    int priority;
    char name;
};

int main() {
    const std::vector<Record> records{{90, 'A'}, {70, 'B'}, {70, 'C'}, {40, 'D'}};
    const int target = 70;
    // 两次查找都使用与源数据一致的降序关系及字段投影。
    const auto lower = std::ranges::lower_bound(records, target, std::ranges::greater{},
                                                &Record::priority);
    const auto upper = std::ranges::upper_bound(records, target, std::ranges::greater{},
                                                &Record::priority);
    std::cout << "lower " << std::distance(records.begin(), lower) << ' ';
    if (lower != records.end())
        std::cout << lower->name << '\n';
    else
        std::cout << "end\n";
    std::cout << "upper " << std::distance(records.begin(), upper) << ' ';
    if (upper != records.end())
        std::cout << upper->name << '\n';
    else
        std::cout << "end\n";
}
