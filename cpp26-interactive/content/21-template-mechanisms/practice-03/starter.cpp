#include <iostream>

int main() {
    long long count{};
    if (!(std::cin >> count)) {
        std::cout << "invalid input\n";
        return 0;
    }
    // TODO：校验数量，再读取和校验元素；未完成时不冒充验收成功。
    std::cout << "TODO: validate and compute\n";
}
