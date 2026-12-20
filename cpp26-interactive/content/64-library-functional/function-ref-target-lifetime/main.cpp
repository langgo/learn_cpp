#include <iostream>
#include <functional>
#include <type_traits>
#include <version>

struct Counter {
    int value{};
    int operator()() {
        return ++value;
    }
};

int main() {
#if defined(__cpp_lib_function_ref)
    using Ref = std::function_ref<int()>;
    static_assert(std::is_constructible_v<Ref, Counter &>);
    static_assert(std::is_constructible_v<Ref, Counter>);
    // 类型检查不构造临时对象，也不延长任何目标的寿命。

    Counter counter;
    Ref borrowed{counter};
    std::function<int()> owned{counter};
    std::cout << borrowed() << " " << owned() << " " << borrowed() << " " << owned()
              << "\n";
#else
    std::cout << "function_ref unavailable: standard branch not executed\n";
#endif
}
