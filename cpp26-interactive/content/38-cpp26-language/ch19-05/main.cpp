#include <iostream>

void show(int value) {
    std::cout << value << "\n";
}
// 被删除的重载仍参与选择，精确匹配后会拒绝该调用。
void show(double) = delete ("use an integer value");

int main() {
    show(3);
}
