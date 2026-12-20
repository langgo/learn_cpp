#include <iostream>

struct Base {
    Base() {
        std::cout << "base+\n";
    }
    ~Base() {
        std::cout << "base-\n";
    }
};
struct Part {
    const char *name;
    explicit Part(const char *text) : name(text) {
        std::cout << name << "+\n";
    }
    ~Part() {
        std::cout << name << "-\n";
    }
};
struct Whole : Base {
    Part first;
    Part second;
    // 按成员声明顺序书写，避免初值依赖尚未构造的成员。
    Whole() : Base(), first("first"), second("second") {
        std::cout << "body\n";
    }
};

int main() {
    Whole value{};
    static_cast<void>(value);
}
