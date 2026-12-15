#include <iostream>

int main() {
    int dividend = -7;
    int divisor = 3;
    int quotient = dividend / divisor;
    int remainder = dividend % divisor;
    // 用商和余数重建被除数，检验两种运算给出的结果。
    std::cout << quotient << ' ' << remainder << '\n';
    std::cout << divisor * quotient + remainder << '\n';
}
