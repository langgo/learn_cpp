#include <iostream>

struct [[nodiscard]] Report {
    int value;
};

int calls = 0;

Report produce() {
    ++calls;
    return {calls};
}

Report &inspect() {
    static Report report{9};
    ++calls;
    return report;
}

[[nodiscard]] Report &required_reference() {
    return inspect();
}

int main() {
    // 显式丢弃按值结果，调用及其副作用仍执行。
    (void)produce();
    // 类型上的 nodiscard 不把 Report& 返回值变为按值返回。
    inspect();
    // 函数自身标注 nodiscard，即使返回引用也应显式处理。
    (void)required_reference();
    std::cout << "calls " << calls << "\n";
}
