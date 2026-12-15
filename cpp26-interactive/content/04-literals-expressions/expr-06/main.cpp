#include <iostream>
#include <type_traits>

int main() {
    short left{200};
    short right{100};
    // 内建加法先把 short 提升为 int，再计算结果。
    auto total = left + right;
    std::cout << total << "\n";
    // decltype 是语言查询；is_same_v 是标准库的类型比较。
    std::cout << std::boolalpha << std::is_same_v<decltype(total), int> << "\n";
}
