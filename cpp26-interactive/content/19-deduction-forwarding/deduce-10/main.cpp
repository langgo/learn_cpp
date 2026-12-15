#include <iostream>
#include <memory>

int main() {
    int external{2};
    auto next = [count = external]() mutable {
        return ++count;
    };
    // 初始化捕获把独占资源移入闭包，闭包拥有它的寿命。
    auto owner = [data = std::make_unique<int>(7)] {
        return *data;
    };
    auto borrowed = [&external] {
        return external;
    };
    int first = next();
    int second = next();
    external = 9;
    std::cout << first << " " << second << " " << owner() << " " << borrowed() << "\n";
}
