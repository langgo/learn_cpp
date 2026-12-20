#include <iostream>
#include <memory>

struct Task : std::enable_shared_from_this<Task> {
    std::weak_ptr<Task> from_constructor;
    std::weak_ptr<Task> self;

    Task() : from_constructor{weak_from_this()} {
        // 此时 shared_ptr 尚未把控制块关联到 enable_shared_from_this。
    }
    static std::shared_ptr<Task> create() {
        auto owner = std::make_shared<Task>();
        owner->self = owner->weak_from_this();
        return owner;
    }
    ~Task() {
        std::cout << "destroyed\n";
    }
};

int main() {
    auto owner = Task::create();
    // 旧弱副本保持为空；工厂在共享关联建立后重新取得弱指针。
    std::cout << std::boolalpha << "constructor empty "
              << owner->from_constructor.expired() << " self empty "
              << owner->self.expired() << " fresh empty "
              << owner->weak_from_this().expired() << "\n";
    auto observer = owner->self;
    owner.reset();
    // 弱自引用不保活对象，所以最后一个强所有者释放就会析构。
    std::cout << "expired " << observer.expired() << "\n";
}
