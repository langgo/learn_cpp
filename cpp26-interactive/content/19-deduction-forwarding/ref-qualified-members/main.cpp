#include <iostream>
#include <utility>

struct Probe {
    void inspect() & {
        std::cout << "lvalue object\n";
    }
    void inspect() && {
        std::cout << "rvalue object\n";
    }
};

int main() {
    Probe object;
    object.inspect();
    Probe{}.inspect();
    // 这里只改变调用表达式的类别，inspect 本身没有移动任何资源。
    std::move(object).inspect();
}
