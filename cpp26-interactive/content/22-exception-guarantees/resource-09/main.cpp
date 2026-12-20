#include <iostream>
#include <array>
#include <stdexcept>

void update_transaction(std::array<int, 2> &target, bool fail) {
    // 准备阶段不修改目标，成功后才提交。
    auto candidate = target;
    candidate[1] = 3;
    if (fail) {
        throw std::runtime_error("before commit");
    }
    target.swap(candidate);
}

int main() {
    std::array<int, 2> values{1, 2};
    try {
        update_transaction(values, true);
    } catch (const std::runtime_error &) {
        std::cout << values[0] << " " << values[1] << "\n";
    }
    update_transaction(values, false);
    std::cout << values[0] << " " << values[1] << "\n";
}
