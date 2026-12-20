#include <algorithm>
#include <iostream>

int main() {
    const int saved[]{4, 7};
    const int incoming[]{4, 7};

    // 显式取得两个起始地址，再比较两段内容。
    const bool same_address = &saved[0] == &incoming[0];
    const bool same_values = std::ranges::equal(saved, incoming);
    std::cout << std::boolalpha << same_address << ' ' << same_values << '\n';
}
