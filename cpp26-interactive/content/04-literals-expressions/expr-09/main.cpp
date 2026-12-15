#include <iostream>

int main() {
    int multiplied_first = 2 + 3 * 4;
    int added_first = (2 + 3) * 4;
    // 括号改变语法分组，两个表达式使用相同的操作数。
    std::cout << multiplied_first << " " << added_first << "\n";
}
