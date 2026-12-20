#include <iostream>
#include <version>
#include <utility>

#if __has_include(<generator>)
#include <generator>
#endif
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
#include <ranges>
#include <stdexcept>

std::generator<int> child() {
    co_yield 1;
    // 子生成器在下一次恢复时失败，已产出的 1 不会撤回。
    throw std::runtime_error{"child failed"};
}

std::generator<int> outer() {
    bool failed{false};
    try {
        auto nested = child();
        // 移入子生成器并委托产出，不能把 generator 当成一个 int 产出。
        co_yield std::ranges::elements_of{std::move(nested)};
    } catch (const std::runtime_error &) {
        // handler 内不能 co_yield 或 co_await，只记录恢复委托时收到的异常。
        failed = true;
    }
    if (failed) {
        co_yield 9;
    }
}
#endif

int main() {
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    bool first{true};
    for (int value : outer()) {
        std::cout << (first ? "" : " ") << value;
        first = false;
    }
    std::cout << '\n';
#else
    // 缺少标准生成器时仅提示，不用自制接口模拟委托或异常传播。
    std::cout << "generator unavailable: standard branch not executed\n";
#endif
}
