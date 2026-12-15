#include <iostream>

int main() {
    int values[3]{1, 2, 3};
    auto first = values;
    // 末尾之后的位置只表示边界，不能解引用。
    auto end = values + 3;
    std::cout << end - first << " " << *(end - 1) << "\n";
}
