#include <iostream>
#include <optional>

int main() {
    std::optional<int> value;
    // 备用值只用于本次读取，不会改变无值状态。
    std::cout << value.value_or(7) << " " << std::boolalpha << value.has_value()
              << "\n";
    value = 0;
    // 这里检查是否含值；整数为零也可以安全解引用。
    if (value)
        std::cout << *value << "\n";

    int calls{};
    auto fallback = [&calls] {
        ++calls;
        return 7;
    };
    const int eager = value.value_or(fallback());
    const int conditional = value ? *value : fallback();
    std::cout << eager << ' ' << conditional << ' ' << calls << '\n';
}
