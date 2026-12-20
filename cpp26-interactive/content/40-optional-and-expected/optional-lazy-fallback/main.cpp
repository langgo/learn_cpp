#include <iostream>
#include <optional>

int main() {
    std::optional<int> cached{0};
    int calls{};
    auto fallback = [&calls]() -> std::optional<int> {
        ++calls;
        return 42;
    };

    // fallback 总返回有值的 optional，因此这里解引用合法。
    const int eager = cached.value_or(*fallback());
    auto present = cached.or_else(fallback);
    std::cout << std::boolalpha << eager << ' ' << *present << ' ' << calls << ' '
              << cached.has_value() << '\n';

    cached.reset();
    auto recovered = cached.or_else(fallback);
    std::cout << *recovered << ' ' << calls << ' ' << cached.has_value() << '\n';
}
