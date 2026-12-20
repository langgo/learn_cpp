#include <iostream>
#include <utility>

// 把编译期尺寸解开，供静态断言使用。
constexpr auto [rows, columns] = std::pair{2, 3};
static_assert(rows * columns % 2 == 0);

int main() {
    std::cout << rows * columns << '\n';
}
