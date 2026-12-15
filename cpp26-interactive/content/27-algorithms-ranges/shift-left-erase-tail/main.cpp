#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> jobs{10, 20, 30, 40};
    const int count = 2;
    // 记录移动后的有效末尾，再删除后面的元素。
    const auto valid_end = std::shift_left(jobs.begin(), jobs.end(), count);
    const auto before_erase = jobs.size();
    jobs.erase(valid_end, jobs.end());
    std::cout << before_erase << ' ' << jobs.size() << '\n';
    for (int job : jobs) {
        std::cout << job << '\n';
    }
}
