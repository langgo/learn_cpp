#include <iostream>

void choose(long) {
    std::cout << "early long\n";
}
template <class T> void relay(T value) {
    choose(value);
}
void choose(int) {
    std::cout << "late int\n";
}
namespace domain {
struct Item {};
void show(Item) {
    std::cout << "ADL item\n";
}
}
template <class T> void display(T value) {
    // 无限定依赖调用通过实参关联到 domain::show。
    show(value);
}

int main() {
    relay(1);
    display(domain::Item{});
}
