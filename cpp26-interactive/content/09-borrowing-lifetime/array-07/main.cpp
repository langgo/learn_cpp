#include <iostream>

int main() {
    int first{1}, second{2};
    int *const fixed = &first;
    // 指针本身可改，但不能通过这条访问路径写所指值。
    const int *readonly = &first;
    *fixed = 7;
    readonly = &second;
    std::cout << first << " " << *readonly << "\n";
}
