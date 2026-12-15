#include <iostream>
#include <memory>
#include <utility>

struct Deleter {
    char tag;

    void operator()(int *value) const noexcept {
        std::cout << tag << *value << '\n';
        delete value;
    }
};

int main() {
    std::unique_ptr<int, Deleter> a{new int(1), Deleter{'A'}};
    std::unique_ptr<int, Deleter> b{new int(2), Deleter{'B'}};

    // 先清理 b 的旧资源，再更换 b 的删除器状态。
    b = std::move(a);
    std::cout << "assigned\n";
    a.reset(new int(3));
}
