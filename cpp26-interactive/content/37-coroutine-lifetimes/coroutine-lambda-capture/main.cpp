#include <iostream>
#include <version>
#include <vector>

#if __has_include(<generator>)
#include <generator>
#endif
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
std::generator<int> numbers(std::vector<int> values) {
    // 按值参数属于协程帧，调用语句的临时容器销毁后仍可读取。
    for (int value : values) {
        co_yield value;
    }
}
#endif

int main() {
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    // 捕获容器属于这个具名闭包；producer 活过下面的整个遍历。
    auto producer = [values = std::vector<int>{1, 2}]() -> std::generator<int> {
        for (int value : values) {
            co_yield value;
        }
    };
    const bool use_closure{false};
    auto sequence = use_closure ? producer() : numbers(std::vector<int>{1, 2});
    bool first{true};
    for (int value : sequence) {
        std::cout << (first ? "" : " ") << value;
        first = false;
    }
    std::cout << '\n';
#else
    // 缺少标准生成器时只提示，两个协程路径都没有执行。
    std::cout << "generator unavailable: standard branch not executed\n";
#endif
}
