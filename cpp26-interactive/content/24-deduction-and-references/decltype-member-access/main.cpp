#include <iostream>
#include <type_traits>

struct Box {
    int value{7};
};

int main() {
    const Box box;
    // 未加括号的成员访问采用成员的声明类型 int。
    decltype(box.value) copy = box.value;
    // 加括号后采用表达式规则：这里是 const int 左值。
    decltype((box.value)) view = box.value;
    copy = 9;
    std::cout << copy << ' ' << view << '\n';
    std::cout << std::boolalpha << std::is_same<decltype(view), const int &>::value
              << '\n';
}
