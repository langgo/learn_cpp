#include <iostream>

int main() {
    bool use_first{true};
    int first{4};
    int second{9};
    // 两个分支都是 int 左值，条件表达式也保留左值。
    int &chosen = use_first ? first : second;
    chosen = 7;
    std::cout << first << " " << second << "\n";
    int calls{0};
    int value = use_first ? 11 : ++calls;
    std::cout << "value: " << value << " calls: " << calls << "\n";
}
