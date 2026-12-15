#include <algorithm>
#include <iostream>
#include <ranges>
#include <vector>

void print(std::ranges::input_range auto &&range) {
    for (int value : range) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main() {
    std::vector<int> modified{1, 2, 2, 3};
    // remove 只整理逻辑前缀；随后由容器 erase 真正缩小 size。
    auto tail = std::ranges::remove(modified, 2);
    std::cout << "sizes " << modified.size() << ' '
              << std::distance(modified.begin(), tail.begin()) << '\n';
    modified.erase(tail.begin(), tail.end());
    print(modified);

    std::vector<int> source{1, 2, 2, 3};
    auto visible = source | std::views::filter([](int value) {
                       return value != 2;
                   });
    print(visible);
    std::cout << "source size " << source.size() << '\n';
}
