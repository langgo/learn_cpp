#include <iostream>
#include <span>
#include <stdexcept>
#include <version>

int main() {
#if defined(__cpp_lib_span) && __cpp_lib_span >= 202311L
    const int data[]{7, 9};
    std::span values{data};
    std::cout << values.at(0) << '\n';
    try {
        // size() 对应末尾，at 会在访问元素前拒绝这个下标。
        std::cout << values.at(values.size()) << '\n';
    } catch (const std::out_of_range &) {
        std::cout << "bounds\n";
    }
#else
    // 只报告当前库的接口状态。
    std::cout << "span::at unavailable: standard branch not executed\n";
#endif
}
