#include <iostream>

struct Count {
    int value;
    // 构造仍可直接请求，但不会自动把普通整数包装成此类型。
    explicit Count(int initial) : value(initial) {
    }
};
void show(Count count) {
    std::cout << count.value << "\n";
}

int main() {
    Count count{3};
    show(count);
    // 实参先显式构造所需对象，再按值传给函数。
    show(Count{5});
}
