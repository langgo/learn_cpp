#include <iostream>

int main() {
    const char text[]{"C++"
                      " "
                      "course"};
    // 分行书写不插入换行，每个片段也不保留各自的终止零。
    std::cout << text << "\n";
    std::cout << sizeof(text) - 1 << " " << sizeof(text) << "\n";
    const char separate[]{"first\n"
                          "second"};
    std::cout << separate << "\n";
}
