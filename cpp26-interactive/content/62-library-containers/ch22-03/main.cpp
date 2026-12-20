#include <iostream>
#include <optional>
#include <version>

int main() {
#if defined(__cpp_lib_optional_range_support)
    std::optional<int> value{0};
    for (int item : value)
        std::cout << "value: " << item << "\n";
    // 清除所含值后范围为空，先前借出的引用不能继续使用。
    value.reset();
    int count{};
    for ([[maybe_unused]] int item : value)
        ++count;
    std::cout << "empty count: " << count << "\n";
// 缺少范围支持时只运行提示，不执行上面的范围循环。
#else
    std::cout << "optional range unavailable: standard branch not executed\n";
#endif
}
