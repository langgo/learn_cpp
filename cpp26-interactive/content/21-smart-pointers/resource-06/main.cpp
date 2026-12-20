#include <iostream>
#include <memory>
#include <utility>

struct Resource {
    int id;
    explicit Resource(int number) : id(number) {
    }
    ~Resource() {
        std::cout << "release " << id << '\n';
    }
};

int main() {
    auto owner = std::make_unique<Resource>(7);
    Resource *borrowed = owner.get();
    std::cout << borrowed->id << '\n';
    // release 不销毁对象，返回的地址立即交给新的所有者。
    std::unique_ptr<Resource> next{owner.release()};
    std::cout << std::boolalpha << !owner << ' ' << next->id << '\n';
    // 新对象构造成功后，reset 释放原来的编号 7，并接管编号 9。
    next.reset(new Resource{9});
    std::cout << next->id << '\n';
}
