#include <algorithm>
#include <iostream>
#include <vector>

struct Employee {
    int id;
};

int main() {
    const std::vector<Employee> employees{{10}, {30}, {50}};
    const int target = 20;
    // 只比较编号，返回所在位置的完整记录。
    const auto it = std::ranges::lower_bound(employees, target, {}, &Employee::id);
    if (it == employees.end())
        std::cout << "end\n";
    else
        std::cout << it->id << ' ' << std::boolalpha << (it->id == target) << '\n';
}
