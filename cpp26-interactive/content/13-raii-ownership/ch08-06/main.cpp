#include <iostream>
#include <memory>
#include <stdexcept>

struct Resource {
    int id;

    explicit Resource(int number) : id(number) {
        std::cout << "acquire " << id << "\n";
    }
    ~Resource() {
        std::cout << "release " << id << "\n";
    }
};

void do_work() {
    auto first = std::make_unique<Resource>(1);
    auto second = std::make_unique<Resource>(2);
    // 异常离开函数时，先销毁 second，再销毁 first，最后进入 catch。
    throw std::runtime_error("failed");
}

int main() {
    try {
        do_work();
    } catch (const std::runtime_error &error) {
        std::cout << error.what() << "\n";
    }
}
