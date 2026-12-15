#include <iostream>
#include <functional>
#include <type_traits>
#include <version>

int main() {
#if defined(__cpp_lib_copyable_function) && __cpp_lib_copyable_function >= 202306L
    int external = 1;
    std::copyable_function<int() const> borrowed = [&external] {
        return ++external;
    };
    auto copied = borrowed;
    const auto &first = borrowed;
    const auto &second = copied;
    // 包装器拥有闭包副本；引用捕获仍访问同一个存活的外部整数。
    std::cout << first() << " " << second() << " " << external << "\n";

    std::copyable_function<int()> owned = [count = 4]() mutable {
        return ++count;
    };
    auto independent = owned;
    static_assert(!std::is_invocable_v<const decltype(owned) &>);
    // mutable 值捕获改变闭包自身；非 const 签名从非 const 包装器调用。
    std::cout << owned() << " " << independent() << " " << owned() << "\n";
#else
    std::cout << "copyable_function unavailable: standard branch not executed\n";
#endif
}
