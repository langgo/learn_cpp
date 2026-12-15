#include <iostream>

int main() {
    int copy = 3;
    int direct(3);
    int direct_list{3};
    int copy_list = {3};

    // 四条声明都完成了初始化，从这里开始是赋值。
    std::cout << copy << ' ' << direct << ' ' << direct_list << ' ' << copy_list
              << '\n';
    copy_list = 4;
    std::cout << copy_list << '\n';
}
