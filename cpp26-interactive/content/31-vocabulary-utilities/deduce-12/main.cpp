#include <iostream>
#include <functional>
#include <memory>
#include <utility>
#include <version>

struct Counter {
    int value;
    int add(int amount) {
        value += amount;
        return value;
    }
};

int main() {
    Counter counter{2};
    int changed = std::invoke(&Counter::add, counter, 3);
    int &member = std::invoke(&Counter::value, counter);
    member += 1;
    int external{4};
    // 包装器拥有闭包，闭包中的 external 引用仍只是借用。
    std::function<int()> borrowed = [&external] {
        return external;
    };
    std::function<int()> owned = [value = external] {
        return value;
    };
    external = 9;
    std::cout << changed << " " << counter.value << " " << borrowed() << " " << owned()
              << "\n";
#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L
    std::move_only_function<int()> exclusive = [data = std::make_unique<int>(7)] {
        return *data;
    };
    auto task = std::move(exclusive);
    if (!task) {
        return 1;
    }
    std::cout << task() << "\n";
#else
    std::cout << "move_only_function unavailable\n";
#endif
}
