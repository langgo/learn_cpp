#include <iostream>

void show(int number, char ending = '!') {
    std::cout << number << ending << "\n";
}

int main() {
    // 只在省略第二个实参时使用默认字符。
    show(7);
    show(7, '?');
}
