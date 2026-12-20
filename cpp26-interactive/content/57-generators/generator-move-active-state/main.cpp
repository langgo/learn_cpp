#include <iostream>
#include <utility>
#include <version>

#if __has_include(<generator>)
#include <generator>
#endif

#if defined(__cpp_lib_generator)
std::generator<int> batch() {
    co_yield 7;
    co_yield 9;
}
#endif

int main() {
#if defined(__cpp_lib_generator)
    auto source = batch();
    const bool start_early = true;
    if (start_early) {
        auto cursor = source.begin();
        const int first = *cursor;
        // 新对象保活同一帧，旧游标继续推进。
        auto destination = std::move(source);
        ++cursor;
        if (cursor != destination.end()) {
            std::cout << first << ' ' << *cursor << '\n';
        }
    } else {
        auto destination = std::move(source);
        auto cursor = destination.begin();
        std::cout << *cursor << '\n';
    }
#else
    // 缺少生成器接口时只显示检测提示。
    std::cout << "generator unavailable: standard branch not executed\n";
#endif
}
