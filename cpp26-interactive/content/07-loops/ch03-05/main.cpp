#include <iostream>

int main() {
    int values[]{2, 4, 6};
    for (int value : values) {
        // 修改当前副本，再观察本轮输出。
        value *= 2;
        std::cout << value << " ";
    }
    std::cout << "\n";
    // 第二次遍历观察原数组，确认是否发生写回。
    for (int original : values) {
        std::cout << original << " ";
    }
    std::cout << "\n";
}
