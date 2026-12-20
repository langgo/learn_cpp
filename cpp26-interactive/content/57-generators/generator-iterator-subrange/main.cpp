#include <iostream>
#include <ranges>
#include <utility>
#include <version>

#if __has_include(<generator>)
#include <generator>
#endif

#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
std::generator<int> batches() {
    co_yield 4;
    co_yield 7;
}
#endif

int main() {
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    auto stream = batches();
    auto cursor = stream.begin();
    const bool skip_first = false;
    if (skip_first)
        ++cursor;
    // 子范围使用现有游标，生成器仍拥有帧。
    auto rest = std::ranges::subrange(std::move(cursor), stream.end());
    for (int number : rest)
        std::cout << number << '\n';
#else
    std::cout << "generator unavailable: standard branch not executed\n";
#endif
}
