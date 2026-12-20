#include <iostream>
#include <stdexcept>
#include <version>

#if __has_include(<generator>)
#include <generator>
#endif

#ifdef __cpp_lib_generator
std::generator<int> readings(bool fail) {
    co_yield 4;
    if (fail) {
        throw std::runtime_error("read error");
    }
    co_yield 6;
}
#endif

int main() {
#ifdef __cpp_lib_generator
    auto stream = readings(true);
    auto item = stream.begin();
    std::cout << *item << '\n';
    try {
        ++item;
        // 只有当前迭代器尚未结束时才读取这一项。
        if (item != stream.end()) {
            std::cout << *item << '\n';
        }
    } catch (const std::runtime_error &) {
        std::cout << "failed " << std::boolalpha << (item == stream.end()) << '\n';
    }
#else
    // 本机库没有 C++23 生成器时，标准实验分支不执行。
    std::cout << "generator unavailable: standard branch not executed\n";
#endif
}
