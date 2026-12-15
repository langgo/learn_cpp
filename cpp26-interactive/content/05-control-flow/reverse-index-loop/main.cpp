#include <iostream>
#include <vector>

void print_reverse(const std::vector<int> &values) {
    std::cout << "reverse:";
    // 从元素个数出发，先判断非零，再访问前一项。
    for (auto i = values.size(); i > 0; --i)
        std::cout << ' ' << values[i - 1];
    std::cout << '\n';
}

int main() {
    print_reverse({10, 20, 30});
    print_reverse({});
}
