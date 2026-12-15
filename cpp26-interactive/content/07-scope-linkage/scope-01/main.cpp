#include <iostream>

int main() {
    int count{7};
    std::cout << "outer: " << count << "\n";
    {
        // 内层名字遮蔽外层名字，两个对象同时存在。
        int count{3};
        std::cout << "inner: " << count << "\n";
    }
    // 离开块后，外层名字重新可见。
    std::cout << "outer again: " << count << "\n";
}
