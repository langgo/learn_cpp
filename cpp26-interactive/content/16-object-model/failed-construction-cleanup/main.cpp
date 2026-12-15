#include <iostream>
#include <stdexcept>

struct Part {
    int id;
    explicit Part(int number) : id(number) {
        std::cout << "part " << id << "+\n";
    }
    ~Part() {
        std::cout << "part " << id << "-\n";
    }
};

struct Whole {
    Part first{1};
    Part second{2};
    explicit Whole(bool fail) {
        std::cout << "whole body\n";
        if (fail) {
            // 完整对象构造失败，已完成构造的成员仍按逆序清理。
            throw std::runtime_error("failed");
        }
    }
    ~Whole() {
        std::cout << "whole-\n";
    }
};

int main() {
    try {
        Whole value{true};
        std::cout << "ready\n";
    } catch (const std::runtime_error &) {
        std::cout << "caught\n";
    }
}
