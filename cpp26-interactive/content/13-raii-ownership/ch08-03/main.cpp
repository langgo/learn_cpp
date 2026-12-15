#include <iostream>
#include <memory>
#include <utility>

int main() {
    auto first = std::make_unique<int>(7);
    // 转换仅允许移动；构造新所有者时才实际接管原对象。
    auto second = std::move(first);
    // 原独占指针已变空，只检查其状态；通过新所有者读取整数。
    std::cout << std::boolalpha << (!first) << " " << *second << "\n";
}
