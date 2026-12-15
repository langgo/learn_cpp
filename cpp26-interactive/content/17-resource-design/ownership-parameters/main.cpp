#include <iostream>
#include <memory>
#include <utility>

struct Resource {
    int value{7};
    ~Resource() {
        std::cout << "released\n";
    }
};

void borrow(Resource &resource) {
    ++resource.value;
}

void consume(std::unique_ptr<Resource> resource) {
    std::cout << "consume " << resource->value << '\n';
}

int main() {
    auto owner = std::make_unique<Resource>();
    borrow(*owner);
    std::cout << "borrow " << owner->value << '\n';
    // 按值形参由移动构造取得所有权，在 consume 返回时释放资源。
    consume(std::move(owner));
    std::cout << "owner alive " << std::boolalpha << static_cast<bool>(owner) << '\n';
}
