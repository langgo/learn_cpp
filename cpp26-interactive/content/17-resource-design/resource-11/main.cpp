#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>

struct Item {
    int value;
    explicit Item(int initial) : value(initial) {
        if (initial < 0)
            throw std::invalid_argument("negative");
        std::cout << "construct\n";
    }
    ~Item() {
        std::cout << "destroy\n";
    }
};

void compare_new_and_malloc() {
    std::cout << "new\n";
    Item *created = new Item{9};
    delete created;

    // 先托管存储。若构造抛出，所有者仍会调用 free。
    std::unique_ptr<void, decltype(&std::free)> bytes{std::malloc(sizeof(Item)),
                                                      &std::free};
    if (!bytes) {
        std::cout << "malloc failed\n";
        return;
    }
    std::cout << "malloc allocated\n";
    Item *item = std::construct_at(static_cast<Item *>(bytes.get()), 9);
    std::destroy_at(item);
    bytes.reset();
    std::cout << "free\n";
}

int main() {
    try {
        std::allocator<Item> allocator;
        Item *storage = allocator.allocate(1);
        std::cout << "allocated\n";
        try {
            // 构造失败没有完整 Item 可析构，但已分配的存储仍须归还。
            std::construct_at(storage, 7);
        } catch (...) {
            allocator.deallocate(storage, 1);
            std::cout << "deallocated after failure\n";
            throw;
        }
        std::cout << storage->value << "\n";
        std::destroy_at(storage);
        allocator.deallocate(storage, 1);
        std::cout << "deallocated\n";
        compare_new_and_malloc();
    } catch (const std::invalid_argument &error) {
        std::cout << error.what() << "\n";
    }
}
