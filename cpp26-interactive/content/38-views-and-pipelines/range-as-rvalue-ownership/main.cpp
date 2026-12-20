#include <iostream>
#include <memory>
#include <ranges>
#include <utility>
#include <vector>

int main() {
    std::vector<std::unique_ptr<int>> queue;
    queue.push_back(std::make_unique<int>(7));
    queue.push_back(std::make_unique<int>(9));

    // 每次从当前槽位移动一份资源。
    for (auto item : queue | std::views::as_rvalue) {
        std::cout << *item << '\n';
    }
    std::cout << queue.size() << ' ' << static_cast<bool>(queue[0]) << ' '
              << static_cast<bool>(queue[1]) << '\n';
}
