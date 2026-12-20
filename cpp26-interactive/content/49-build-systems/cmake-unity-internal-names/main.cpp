#include <iostream>

// 网页放在一个翻译单元，使用两个不同的函数名。
int reset_count() {
    return 7;
}

int read_cache() {
    return 9;
}

int main() {
    std::cout << reset_count() << ' ' << read_cache() << '\n';
}
