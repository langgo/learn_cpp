#include <iostream>

void print(int value) {
    std::cout << "int " << value << '\n';
}

void print(unsigned value) {
    std::cout << "unsigned " << value << '\n';
}

void print(bool value) {
    std::cout << "bool " << std::boolalpha << value << '\n';
}

template <auto Value> void inspect() {
    // 用重载把 Value 推导出的类型显示出来。
    print(Value);
}

int main() {
    inspect<3>();
    inspect<3u>();
    inspect<true>();
}
