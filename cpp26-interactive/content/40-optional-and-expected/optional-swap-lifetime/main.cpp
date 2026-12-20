#include <iostream>
#include <optional>
#include <string>

int main() {
    std::optional<std::string> active{"east"};
    std::optional<std::string> backup;
    active.swap(backup);
    std::cout << std::boolalpha << active.has_value() << ' ' << *backup << '\n';

    // 重新构造后再取得引用，然后让两边的现有对象交换值。
    active.emplace("west");
    const std::string &watch = *active;
    active.swap(backup);
    std::cout << watch << ' ' << *backup << '\n';
}
