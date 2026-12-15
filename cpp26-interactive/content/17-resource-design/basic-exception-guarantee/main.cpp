#include <iostream>
#include <stdexcept>
#include <vector>

void append_two(std::vector<int> &values, bool fail) {
    values.push_back(2);
    if (fail) {
        throw std::runtime_error("before second append");
    }
    values.push_back(3);
}

int main() {
    std::vector<int> values{1};
    try {
        append_two(values, true);
    } catch (const std::runtime_error &) {
        std::cout << "failed\n";
    }
    // 第一次追加已完成，异常不会自动回滚这次外部写入。
    std::cout << "size " << values.size() << '\n';
    std::cout << "last " << values.back() << '\n';
}
