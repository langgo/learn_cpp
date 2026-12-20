#include <iostream>

inline int inline_identity(int value) {
    return value;
}
int ordinary_identity(int value) {
    return value;
}
struct Scale {
    static int identity(int value) {
        return value;
    }
};

int main() {
    int (*inline_pointer)(int) = inline_identity;
    int (*ordinary_pointer)(int) = ordinary_identity;
    // 两种函数都能取地址并通过函数指针调用。
    std::cout << inline_pointer(7) << " " << ordinary_pointer(7) << "\n";
    std::cout << "member: " << Scale::identity(9) << "\n";
}
