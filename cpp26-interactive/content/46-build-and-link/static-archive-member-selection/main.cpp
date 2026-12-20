#include <iostream>

void restore(int &status) {
    status = 7;
}

int main() {
    int status = 0;
    // 把恢复步骤写成显式调用，随后才读取状态。
    restore(status);
    std::cout << status << '\n';
}
