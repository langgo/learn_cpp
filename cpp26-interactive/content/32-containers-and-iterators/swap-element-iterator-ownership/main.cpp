#include <array>
#include <iostream>
#include <vector>

int main() {
    std::array<int, 2> fixed{1, 2}, fixed_saved{8, 9};
    std::vector<int> active{1, 2}, saved{8, 9};
    auto fixed_first = fixed.begin();
    auto first = active.begin();
    fixed.swap(fixed_saved);
    active.swap(saved);
    // 数组的迭代器留在原位置，向量的迭代器跟着元素移动到另一容器。
    *fixed_first += 10;
    *first += 10;
    std::cout << fixed[0] << ' ' << fixed_saved[0] << '\n';
    std::cout << active[0] << ' ' << saved[0] << '\n';
}
