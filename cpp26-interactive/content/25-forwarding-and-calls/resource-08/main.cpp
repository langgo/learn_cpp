#include <iostream>
#include <array>
#include <utility>

int main() {
    std::array<int, 2> source{1, 2};
    // 这里只绑定引用，两个名字仍访问同一个数组。
    auto &&reference = std::move(source);
    std::cout << std::boolalpha << (&source == &reference) << " " << source.size()
              << " " << reference.size() << "\n";
}
