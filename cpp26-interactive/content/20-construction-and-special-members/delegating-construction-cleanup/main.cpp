#include <iostream>

struct Part {
    Part() {
        std::cout << "Part()\n";
    }
    ~Part() {
        std::cout << "~Part()\n";
    }
};

struct Item {
    Part part;

    explicit Item(int mode) {
        std::cout << "Item(int)\n";
        if (mode == 0)
            throw 0;
    }

    explicit Item(bool flag) : Item(flag ? 0 : 1) {
        // 只有目标构造正常返回，才会进入委托构造函数体。
        std::cout << "Item(bool)\n";
        throw 1;
    }

    ~Item() {
        std::cout << "~Item()\n";
    }
};

int main() {
    const bool flags[]{true, false};
    for (bool flag : flags) {
        try {
            Item item(flag);
        } catch (int error) {
            std::cout << "caught " << error << '\n';
        }
    }
}
