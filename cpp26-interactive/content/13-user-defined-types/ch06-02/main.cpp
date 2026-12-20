#include <iostream>

// 具名值保留枚举类型，不会隐式转换成普通整数。
enum class State {
    stopped,
    running
};

int main() {
    // 这里明确选用具名状态；枚举类型本身仍可表示未命名的底层值。
    State state{State::running};
    std::cout << std::boolalpha << (state == State::running) << "\n";
}
