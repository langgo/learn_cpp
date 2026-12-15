#include <iostream>
#include <memory>

struct Resource {
    int value;
    explicit Resource(int initial) : value(initial) {
    }
    ~Resource() {
        std::cout << "released\n";
    }
};

int main() {
    {
        // 独占所有者在离开块时自动释放 Resource。
        auto owner = std::make_unique<Resource>(7);
        std::cout << "owned " << owner->value << "\n";
    }
    // 旧写法：裸指针不承担自动释放，正常路径在此手动配对。
    Resource *legacy = new Resource{7};
    std::cout << "raw " << legacy->value << "\n";
    delete legacy;
    legacy = nullptr;
}
