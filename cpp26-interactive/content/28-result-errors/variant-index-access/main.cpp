#include <iostream>
#include <string>
#include <variant>

int main() {
    // 类型重复时用索引选择备选，运行时的活动状态另行检查。
    std::variant<int, int, std::string> entry{std::in_place_index<1>, 11};
    std::cout << entry.index() << ' ' << std::get<1>(entry) << '\n';
    std::cout << std::boolalpha << "text "
              << (std::get_if<std::string>(&entry) != nullptr) << " second "
              << (std::get_if<1>(&entry) != nullptr) << '\n';

    entry.emplace<0>(3);
    std::cout << entry.index() << ' ' << std::get<0>(entry) << ' '
              << (std::get_if<1>(&entry) != nullptr) << '\n';
    entry = std::string{"ok"};
    std::cout << entry.index() << ' ' << std::get<std::string>(entry) << '\n';
}
