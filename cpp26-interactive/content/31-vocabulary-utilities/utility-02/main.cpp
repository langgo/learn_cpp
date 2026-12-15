#include <iostream>
#include <functional>

int main() {
    // 复制 reference_wrapper 仍引用原对象，不会延长被引用整数的寿命。
    int value{7};
    auto wrapped = std::ref(value);
    auto copy = wrapped;
    copy.get() = 9;
    std::cout << value << " " << wrapped.get() << "\n";

    int other{4};
    // 给包装对象重新赋值，会改变它引用的对象。
    copy = std::ref(other);
    copy.get() = 12;
    std::cout << wrapped.get() << " " << other << "\n";
}
