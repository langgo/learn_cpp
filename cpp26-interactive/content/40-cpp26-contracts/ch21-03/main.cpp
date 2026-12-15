#include <iostream>

int main() {
    int count{2};
    ++count;
    // 谓词只读取已有状态，必要修改不能依赖检查是否执行。
    contract_assert(count > 0);
    std::cout << count << "\n";
}
