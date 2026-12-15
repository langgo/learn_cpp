#include <iostream>

enum LegacyState {
    legacy_ready = 1
};

enum class State {
    ready = 1
};

int main() {
    // 无作用域枚举可以隐式转成整数。
    int legacy_value = legacy_ready;
    int scoped_value = static_cast<int>(State::ready);
    std::cout << "legacy: " << legacy_value << '\n';
    std::cout << "scoped: " << scoped_value << '\n';
}
