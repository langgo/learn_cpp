#include <iostream>

int main() {
    for (int row{0}; row < 2; ++row) {
        for (int column{0}; column < 3; ++column) {
            if (column == 1) {
                // 只退出内层循环，外层仍会推进到下一行。
                break;
            }
            std::cout << row << ":" << column << "\n";
        }
    }
    std::cout << "done\n";
}
