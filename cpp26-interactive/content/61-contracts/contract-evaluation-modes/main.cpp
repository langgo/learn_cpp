#include <contracts>
#include <iostream>

void handle_contract_violation(const std::contracts::contract_violation &violation) {
    const bool local = violation.kind() == std::contracts::assertion_kind::assert;
    const auto location = violation.location();
    // 刷新标记，便于比较契约终止前是否调用了处理器。
    std::cout << (local ? "local assertion" : "another assertion");
    if (location.line() != 0)
        std::cout << " with location";
    std::cout << std::endl;
}

void check(bool valid) {
    std::cout << "before" << std::endl;
    contract_assert(valid);
    std::cout << "after" << std::endl;
}

int main() {
    check(true);
    check(false);
}
