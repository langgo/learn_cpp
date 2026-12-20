#include <iostream>
#include <contracts>

// 处理器只报告违反；报告后继续是观察语义的行为。
void handle_contract_violation(const std::contracts::contract_violation &) {
    // 刷新报告，便于在比较终止语义时观察处理器是否被调用。
    std::cout << "violation" << std::endl;
}
int identity(int value) pre(value >= 0) {
    return value;
}

int main() {
    std::cout << identity(-1) << "\n";
}
