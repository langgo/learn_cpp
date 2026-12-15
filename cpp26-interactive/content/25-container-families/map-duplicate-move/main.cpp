#include <iostream>
#include <map>
#include <memory>
#include <utility>

int main() {
    std::map<int, std::unique_ptr<int>> values;
    values.try_emplace(1, std::make_unique<int>(10));

    auto duplicate = std::make_unique<int>(20);
    auto fresh = std::make_unique<int>(30);
    // 同键时 try_emplace 保证不从用于构造映射值的参数移动。
    const bool inserted_duplicate = values.try_emplace(1, std::move(duplicate)).second;
    const bool inserted_fresh = values.try_emplace(2, std::move(fresh)).second;
    std::cout << inserted_duplicate << ' ' << static_cast<bool>(duplicate) << ' '
              << *values.at(1) << '\n';
    std::cout << inserted_fresh << ' ' << static_cast<bool>(fresh) << ' '
              << *values.at(2) << '\n';
}
