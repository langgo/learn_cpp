#include <iostream>
#include <future>
#include <memory>

struct Worker {
    int value;
};

int main() {
    auto owner = std::make_shared<Worker>(Worker{7});
    int snapshot = 5;
    auto task = std::async(std::launch::async, [owner, snapshot] {
        return owner->value + snapshot; // 拥有者与独立值随任务保存，数据只读。
    });
    owner.reset(); // 主线程释放一份所有权，任务捕获仍保有对象。
    std::cout << task.get() << "\n";
    int borrowed = 3;
    auto bounded = std::async(std::launch::async, [&borrowed] {
        return borrowed * 2;
    });
    std::cout << bounded.get() << "\n"; // 在 borrowed 寿命内显式等待，不并发写入。
}
