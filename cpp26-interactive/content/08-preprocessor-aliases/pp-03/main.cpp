#include <iostream>

// 括号保护表达式分组，不改变宏的求值机制。
#define TIMES_TWO(x) ((x) * 2)

int main() {
    std::cout << TIMES_TWO(2 + 3) << "\n";
}
