#include <iostream>
#include <span>

int main() {
    int data[3]{1, 2, 3};
    // 两个视图借用同一数组，长度形参的表达方式不同。
    std::span<int, 3> fixed{data};
    std::span<int> dynamic{data};

    std::cout << "lengths: " << fixed.size() << ' ' << dynamic.size() << '\n';
    std::cout << "extents: " << std::span<int, 3>::extent << ' ' << std::boolalpha
              << (std::span<int>::extent == std::dynamic_extent) << '\n';
}
