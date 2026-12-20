#include <iostream>
#include <algorithm>
#include <vector>

int main() {
    std::vector<int> values{6, 2, 4};
    const int targets[]{4, 5};
    for (int target : targets) {
        auto found = std::ranges::find(values, target);
        // 先排除终点再解引用。
        if (found != values.end()) {
            std::cout << *found << "\n";
        } else {
            std::cout << target << " not found\n";
        }
    }
}
