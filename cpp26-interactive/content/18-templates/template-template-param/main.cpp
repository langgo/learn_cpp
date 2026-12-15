#include <iostream>

template <class T> struct Square {
    void print(T value) const {
        std::cout << '[' << value << ']' << '\n';
    }
};

template <class T> struct Round {
    void print(T value) const {
        std::cout << '(' << value << ')' << '\n';
    }
};

template <template <class> class Style> void print_number(int value) {
    // 接收的是类模板，在这里才用 int 得到具体类型。
    Style<int> style;
    style.print(value);
}

int main() {
    print_number<Square>(7);
    print_number<Round>(7);
}
