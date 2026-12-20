#include <iostream>
#include <ranges>
#include <string_view>

void show_sizes(std::string_view text) {
    bool first = true;
    for (auto field : text | std::views::split(',')) {
        if (!first) {
            std::cout << ' ';
        }
        first = false;
        // 空字段也会作为一个范围进入循环。
        std::cout << field.size();
    }
    if (first) {
        std::cout << "none";
    }
    std::cout << '\n';
}

int main() {
    show_sizes("ok,,hold,");
    show_sizes(",");
    show_sizes("");
}
