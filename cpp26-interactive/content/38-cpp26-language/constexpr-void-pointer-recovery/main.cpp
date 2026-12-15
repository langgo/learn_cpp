#include <iostream>

constexpr void add_three(void *display) {
    // 指针本来指向 int，可以恢复相似的所指类型。
    auto *units = static_cast<int *>(display);
    *units += 3;
}

constexpr int patch(int initial) {
    int retries = initial;
    add_three(&retries);
    return retries;
}

static_assert(patch(0) == 3);

int main() {
    constexpr int result = patch(2);
    std::cout << result << '\n';
}
