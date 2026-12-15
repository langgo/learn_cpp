#include <iostream>

struct Probe {
    const char *label;

    ~Probe() {
        std::cout << "destroy: " << label << '\n';
    }
};

struct Holder {
    const Probe &value;
};

int main() {
    {
        Holder braces{Probe{"braces"}};
        std::cout << "after braces\n";
        static_cast<void>(braces.value);
    }
    std::cout << "between\n";
    {
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdangling"
#endif
        Holder parens(Probe{"parens"});
#if defined(__clang__)
#pragma clang diagnostic pop
#endif
        // parens.value 已经悬垂；这里只观察销毁顺序，不读取它。
        std::cout << "after parens\n";
        static_cast<void>(&parens);
    }
    std::cout << "done\n";
}
