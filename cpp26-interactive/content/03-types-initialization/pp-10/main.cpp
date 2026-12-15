#include <iostream>
#include <type_traits>

// 两种别名写法都表示 int。
using Count = int;
typedef int OldCount;

int main() {
    Count first{7};
    OldCount second{9};
    std::cout << first << " " << second << " " << std::boolalpha
              << std::is_same_v<OldCount, Count> << "\n";
}
