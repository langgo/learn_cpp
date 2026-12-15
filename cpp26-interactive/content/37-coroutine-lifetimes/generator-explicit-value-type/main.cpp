#include <cstdio>
#include <utility>
#include <version>

#if __has_include(<generator>)
#include <generator>
#endif

#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
std::generator<int> amount_rows(int &amount) {
    // 产出引用，源对象在消费期间一直存活。
    co_yield std::move(amount);
}
#endif

int main() {
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    int amount = 7;
    auto rows = amount_rows(amount);
    auto it = rows.begin();
    auto &&row = *it;
    row += 2;
    std::printf("%d %d\n", amount, row);
#else
    std::puts("generator unavailable: standard branch not executed");
#endif
}
