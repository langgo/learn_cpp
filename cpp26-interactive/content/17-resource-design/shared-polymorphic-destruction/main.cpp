#include <iostream>
#include <memory>

struct Base {
    ~Base() {
        std::cout << "Base\n";
    }
};

struct Derived : Base {
    ~Derived() {
        std::cout << "Derived\n";
    }
};

int main() {
    // 转换只改变访问接口，保留原来管理 Derived 的控制块与销毁策略。
    std::shared_ptr<Base> owner = std::make_shared<Derived>();
    std::cout << owner.use_count() << '\n';
    // 最后一份共享所有权结束时，完整 Derived 先析构，再析构 Base。
}
