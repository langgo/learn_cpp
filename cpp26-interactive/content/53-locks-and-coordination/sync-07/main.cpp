#include <iostream>
#include <thread>
#include <semaphore>

int main() {
    std::counting_semaphore<1> ready{0};
    int payload{};
    std::jthread producer([&] {
        payload = 42;
        ready.release(); // 数据写入在许可发布之前。
    });
    ready.acquire(); // 消费发布许可后，读取 payload 已有同步。
    std::cout << payload << "\n";
    producer.join();
    std::counting_semaphore<2> slots{2};
    slots.acquire();
    slots.acquire();
    slots.release(2); // 返还准确数量，不能超过 max()。
    std::cout << "two permits restored\n";
}
