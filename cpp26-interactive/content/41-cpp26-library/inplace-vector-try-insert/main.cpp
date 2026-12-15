#include <iostream>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <version>
#if __has_include(<inplace_vector>)
#include <inplace_vector>
#endif

int main() {
    // 满容量的 try 插入不移动实参，返回无值的 optional 引用。
#if defined(__cpp_lib_inplace_vector) && __cpp_lib_inplace_vector >= 202603L
    std::inplace_vector<std::unique_ptr<int>, 1> basket;
    auto first = std::make_unique<int>(7);
    auto second = std::make_unique<int>(9);
    auto inserted = basket.try_push_back(std::move(first));
    auto rejected = basket.try_push_back(std::move(second));
    static_assert(
        std::is_same_v<decltype(inserted), std::optional<std::unique_ptr<int> &>>);

    std::cout << std::boolalpha;
    std::cout << "inserted " << inserted.has_value() << " source empty " << !first
              << "\n";
    std::cout << "second inserted " << rejected.has_value() << " source kept "
              << static_cast<bool>(second) << "\n";
    if (second) {
        std::cout << "source value " << *second << "\n";
    }
    if (inserted) {
        std::cout << "element " << **inserted << " size " << basket.size() << "\n";
    }
#else
    std::cout
        << "current inplace_vector try interface unavailable: standard branch not executed\n";
#endif
}
