#include <iostream>
#include <memory>
#include <vector>

struct Item {
    int id;
    explicit Item(int value) : id(value) {
    }
    ~Item() {
        std::cout << "release " << id << '\n';
    }
};

int main() {
    std::vector<std::unique_ptr<Item>> owners;
    owners.push_back(std::make_unique<Item>(1));
    owners.push_back(std::make_unique<Item>(2));
    // 擦除第一个独占所有者，资源 1 的清理由元素的所有权语义完成。
    owners.erase(owners.begin());
    std::cout << "remaining " << owners.front()->id << '\n';
    owners.clear();
    std::cout << "empty " << std::boolalpha << owners.empty() << '\n';
}
