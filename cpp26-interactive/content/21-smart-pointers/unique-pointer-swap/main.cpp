#include <iostream>
#include <memory>

struct Resource {
    int id;
    explicit Resource(int number) : id(number) {
    }
    ~Resource() {
        std::cout << "destroy " << id << '\n';
    }
};

int main() {
    auto first = std::make_unique<Resource>(1);
    auto second = std::make_unique<Resource>(2);
    // 交换所有权，不搬动被管理的 Resource 对象。
    first.swap(second);
    second.reset();
    std::cout << first->id << ' ' << std::boolalpha << static_cast<bool>(second)
              << '\n';
}
