#include <iostream>

struct Record {
    virtual ~Record() = default;
};

struct Detail : Record {
    int value = 7;
};

int main() {
    Detail detail;
    Record other;
    Record *known = &detail;
    Record *unknown = &other;

    // known 指向 detail 的 Record 基类子对象，可以静态转回 Detail*。
    auto *assumed = static_cast<Detail *>(known);
    auto *checked = dynamic_cast<Detail *>(unknown);
    std::cout << "derived " << assumed->value << '\n';
    std::cout << "found " << (checked != nullptr) << '\n';

    int quota = 3;
    const int &view = quota;
    const_cast<int &>(view) = 9;
    std::cout << "quota " << quota << '\n';

    const auto *bytes = reinterpret_cast<const unsigned char *>(&quota);
    const auto *restored = reinterpret_cast<const int *>(bytes);
    std::cout << "same address " << (restored == &quota) << '\n';
}
