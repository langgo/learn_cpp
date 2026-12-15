#include <iostream>
#include <type_traits>

int main() {
    int grid[2][3]{};
    // 所指类型是一整行，列数参与指针步长。
    int (*row)[3] = grid;
    row[1][2] = 7;
    std::cout << grid[1][2] << " " << std::boolalpha
              << std::is_same_v<decltype(grid + 0), int (*)[3]> << "\n";
}
