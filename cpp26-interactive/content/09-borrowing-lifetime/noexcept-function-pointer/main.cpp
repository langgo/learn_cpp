#include <iostream>

using Pointer = void (*)();
using SafePointer = void (*)() noexcept;

int runs = 0;

void safe() noexcept {
    ++runs;
}

int main() {
    Pointer p = safe;
    SafePointer q = safe;
    // 查询基于各自指针的类型，两个调用表达式都不执行。
    std::cout << std::boolalpha << noexcept(p()) << ' ' << noexcept(q()) << '\n';
    std::cout << "runs " << runs << '\n';
}
