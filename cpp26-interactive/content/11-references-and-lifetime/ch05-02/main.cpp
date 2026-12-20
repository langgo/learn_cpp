#include <iostream>

int main() {
    int first{3};
    int second{7};
    int *pointer = &first;
    // 解引用写入第一个整数，指针保存的地址保持不变。
    *pointer = 5;
    // 这里只改写指针地址；两个被指对象都仍在作用域中存活。
    pointer = &second;
    std::cout << first << " " << *pointer << "\n";
}
