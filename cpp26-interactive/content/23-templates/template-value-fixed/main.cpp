#include <iostream>

template <int Offset, bool Add> int adjust(int value) {
    // 偏移量与方向随模板实参确定，value 是普通函数参数。
    return Add ? value + Offset : value - Offset;
}

int main() {
    std::cout << adjust<3, true>(10) << '\n';
    std::cout << adjust<3, false>(10) << '\n';
}
