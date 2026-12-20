#include <iostream>
#include <cstddef>

std::size_t count_of(const int (&values)[3]) {
    // 引用保留整个数组的类型，sizeof 仍能取得整个数组的大小。
    return sizeof(values) / sizeof(values[0]);
}

int main() {
    int values[3]{1, 2, 3};
    std::cout << count_of(values) << "\n";
}
