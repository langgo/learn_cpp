#include <iostream>

struct Record {
    int value;
    // 只借用外部整数；Record 不负责释放它。
    int *observed;
};

int main() {
    int shared{7};
    Record first{1, &shared};
    Record second = first;

    // 值成员各有存储，复制后的指针仍指向同一个整数。
    second.value = 9;
    *second.observed = 8;
    std::cout << first.value << ' ' << second.value << '\n';
    std::cout << *first.observed << ' ' << *second.observed << '\n';
    std::cout << std::boolalpha << (first.observed == second.observed) << '\n';
}
