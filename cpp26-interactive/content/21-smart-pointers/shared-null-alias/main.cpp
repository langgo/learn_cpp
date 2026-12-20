#include <iostream>
#include <memory>

struct Record {
    int value{42};

    ~Record() {
        std::cout << "destroy record\n";
    }
};

int main() {
    auto owner = std::make_shared<Record>();
    int *address = &owner->value;
    std::shared_ptr<int> member{owner, address};
    std::weak_ptr<int> observer = member;

    // 这个别名只维持 Record 的寿命，自己的访问地址为空。
    std::shared_ptr<int> keep_alive{owner, nullptr};
    owner.reset();
    member.reset();
    std::cout << std::boolalpha << static_cast<bool>(keep_alive) << ' '
              << keep_alive.use_count() << ' ' << observer.expired() << '\n';

    // lock 恢复 observer 建立时观察的成员地址。
    auto locked = observer.lock();
    if (locked)
        std::cout << (locked.get() == address) << ' ' << *locked << ' '
                  << locked.use_count() << '\n';

    keep_alive.reset();
    locked.reset();
    std::cout << observer.expired() << '\n';
}
