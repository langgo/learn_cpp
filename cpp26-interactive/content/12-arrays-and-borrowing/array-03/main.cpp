#include <iostream>
#include <type_traits>

void show(int values[]) {
    // 这里观察的是已经调整为指针的形参类型，不是原数组长度。
    std::cout << std::boolalpha << std::is_same_v<decltype(values), int *> << " "
              << values[0] << "\n";
}

int main() {
    int values[3]{1, 2, 3};
    show(values);
}
