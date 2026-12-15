#include <iostream>

class ScopedUse {
    bool &in_use_;
    bool previous_;

  public:
    explicit ScopedUse(bool &in_use) : in_use_(in_use), previous_(in_use) {
        in_use_ = true;
    }
    ScopedUse(const ScopedUse &) = delete;
    ScopedUse &operator=(const ScopedUse &) = delete;

    ~ScopedUse() {
        // 恢复进入作用域前的标记，也适用于提前返回。
        in_use_ = previous_;
    }
};

void use_slot(bool &in_use, bool stop_early) {
    ScopedUse guard{in_use};
    std::cout << "inside: " << in_use << "\n";
    if (stop_early) {
        return;
    }
    std::cout << "finished\n";
}

int main() {
    bool in_use{false};
    std::cout << std::boolalpha << "before: " << in_use << "\n";
    use_slot(in_use, true);
    std::cout << "after: " << in_use << "\n";
}
