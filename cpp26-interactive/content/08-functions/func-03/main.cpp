#include <iostream>

const char *exact(int) {
    return "exact int";
}
const char *exact(double) {
    return "exact double";
}
const char *promoted(int) {
    return "promotion int";
}
const char *promoted(double) {
    return "conversion double";
}
const char *converted(double) {
    return "conversion double";
}
const char *pick(long) {
    return "long";
}
const char *pick(long long) {
    return "long long";
}

int main() {
    std::cout << exact(2) << "\n";
    signed char small{2};
    std::cout << promoted(small) << "\n";
    std::cout << converted(2) << "\n";
    // 编译错误：pick(2) 到 long 与 long long 都是转换，没有唯一最佳候选。
    std::cout << pick(2L) << "\n";
}
