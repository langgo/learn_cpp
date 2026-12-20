#include <iostream>
#include <memory>

struct Node {
    int id;
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> previous;
    explicit Node(int number) : id(number) {
    }
    ~Node() {
        std::cout << "destroyed " << id << "\n";
    }
};

int main() {
    std::weak_ptr<Node> watch;
    {
        auto first = std::make_shared<Node>(1);
        auto second = std::make_shared<Node>(2);
        first->next = second;
        second->previous = first;
        watch = first;
    }
    std::cout << "expired " << std::boolalpha << watch.expired() << "\n";
    // 供实验改成强反向边时使用：先观察环，再断开它，保证实验也释放资源。
    if (auto remaining = watch.lock()) {
        remaining->next->previous.reset();
    }
    std::cout << "done\n";
}
