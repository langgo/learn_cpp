#include <iostream>
#include <version>
#include <vector>

#if __has_include(<generator>)
#include <generator>
#endif
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
std::generator<int> numbers(std::vector<int> values) {
    // 按值参数保存在帧里，后续恢复时继续读同一份数据。
    for (int value : values)
        co_yield value;
}
#endif

int main() {
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    std::vector<int> source{1, 2, 3};
    auto sequence = numbers(source);
    source.front() = 9;
    for (int value : sequence)
        std::cout << value << ' ';
    std::cout << '\n';
#else
    std::cout << "generator unavailable: standard branch not executed\n";
#endif
}
