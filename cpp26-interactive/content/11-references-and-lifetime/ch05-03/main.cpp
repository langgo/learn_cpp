#include <iostream>

void print_value(int *pointer) {
    if (pointer == nullptr) {
        std::cout << "no object\n";
        return;
    }
    std::cout << *pointer << "\n";
}

int main() {
    int *pointer = nullptr;
    print_value(pointer);
    {
        int number{42};
        pointer = &number;
        print_value(pointer);
        // 离开块会销毁 number，先结束对它的借用。
        pointer = nullptr;
    }
    print_value(pointer);
}
