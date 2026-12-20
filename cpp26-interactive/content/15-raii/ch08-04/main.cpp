#include <iostream>
#include <memory>

struct Item {
    ~Item() {
        std::cout << "destroyed\n";
    }
};

int main() {
    auto first = std::make_shared<Item>();
    {
        // 复制的是共享所有权，不是被管理对象；此时强引用数增加。
        auto second = first;
        std::cout << first.use_count() << "\n";
    }
    std::cout << first.use_count() << "\n";
    // 内层副本已销毁，这次放弃最后一个强引用会立即销毁对象。
    first.reset();
}
