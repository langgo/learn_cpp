#include <iostream>
#include <memory>

struct Record {
    int value;
    explicit Record(int initial) : value(initial) {
    }
    ~Record() {
        std::cout << "record destroyed\n";
    }
};

int main() {
    auto owner = std::make_shared<Record>(7);
    // 访问的是子成员，但控制块维持整个Record的生命。
    std::shared_ptr<int> member{owner, &owner->value};
    owner.reset();
    std::cout << *member << " " << member.use_count() << "\n";
}
