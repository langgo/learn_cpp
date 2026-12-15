#include <functional>
#include <iostream>

int main() {
    // 空 function 没有可调用目标，先检查状态再决定是否调用。
    std::function<int()> task;
    std::cout << std::boolalpha << static_cast<bool>(task) << '\n';
    try {
        std::cout << task() << '\n';
    } catch (const std::bad_function_call &) {
        std::cout << "bad_function_call\n";
    }
    task = [value = 7] {
        return value;
    };
    std::cout << static_cast<bool>(task) << ' ' << task() << '\n';
}
