#include <iostream>

struct Probe {
    const char *label;

    ~Probe() {
        std::cout << "destroy: " << label << '\n';
    }
};

const Probe &borrow(const Probe &value) {
    return value;
}

int main() {
    {
        [[maybe_unused]] const Probe &direct = Probe{"direct"};
        std::cout << "after direct declaration\n";
    }
    {
        // 调用结束后只观察日志，不保存这个临时对象的引用。
        borrow(Probe{"through"});
        std::cout << "after function call\n";
    }
}
