#include <iostream>

int main() {
    int calls{0};
    bool cached{true};
    // 左侧为真时，计数不会增加。
    bool first = cached || (++calls > 0);
    std::cout << std::boolalpha << first << " " << calls << "\n";
    cached = false;
    // 左侧为假时，用新计数决定整个表达式的结果。
    bool second = cached || (++calls > 0);
    std::cout << second << " " << calls << "\n";
}
