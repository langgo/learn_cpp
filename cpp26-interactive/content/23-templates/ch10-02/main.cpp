#include <iostream>
#include <string>

template <class T> struct Box {
    // 成员类型由本次模板实参决定，资源管理沿用该成员类型的规则。
    T value;
};

int main() {
    Box<int> integer{7};
    // 与整数版本属于不同类型；字符串成员拥有自己的字符存储。
    Box<std::string> text{"hello"};
    std::cout << integer.value << " " << text.value << "\n";
}
