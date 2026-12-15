#include <cstddef>
#include <iostream>
#include <memory>
#include <new>

constexpr int replace_value() {
    int value = 3;
    auto *address = &value;
    // 结束旧对象，再在本次求值拥有的同一存储中构造新对象。
    std::destroy_at(address);
    return *::new (address) int(7);
}

int main() {
    constexpr int result = replace_value();
    static_assert(result == 7);
    std::cout << result << '\n';
#ifdef COURSE_TRACE_REUSE
    struct Quota {
        int amount;
    };
    alignas(Quota) std::byte slot[sizeof(Quota)];
    auto *quota = ::new (slot) Quota{5};
    auto *earlier = &quota->amount;
    std::destroy_at(quota);
    auto *replacement = ::new (slot) int(9);
    // 先使用构造返回值。只有必须从旧地址恢复指针时才调用 launder。
    std::cout << "reuse: " << *replacement << ' ' << *std::launder(earlier) << '\n';
#endif
}
