#include <iostream>

int main(int argc, char *argv[]) {
    std::cout << "argc: " << argc << '\n';
    // 索引 1 对应第一个传给程序的额外实参。
    if (argc > 1)
        std::cout << "first: " << argv[1] << '\n';
}
