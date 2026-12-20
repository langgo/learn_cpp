#include <iostream>
#include <sstream>

int main() {
    std::istringstream input{"4 7 9"};
    int value{0};
    // 一次提取成功才进入本轮循环。
    while (input >> value) {
        std::cout << "value: " << value << "\n";
    }
    std::cout << "done\n";
}
