#include <algorithm>
#include <iostream>
#include <vector>

struct Hint {
    int id;
    int priority;
};

void show_next(const std::vector<Hint> &hints) {
    // 只比较优先级，保留可用来定位记录的迭代器。
    auto next = std::ranges::max_element(hints, {}, &Hint::priority);
    if (next == hints.end()) {
        std::cout << "empty\n";
        return;
    }
    std::cout << next->id << '\n';
}

int main() {
    const std::vector<Hint> hints{{10, 2}, {11, 5}, {12, 5}};
    show_next(hints);
    show_next({});
}
