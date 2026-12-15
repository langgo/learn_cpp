#include <iostream>
#include <future>
#include <thread>

int main() {
    int payload = 0;
    std::promise<void> produced;
    auto ready = produced.get_future();
    std::thread producer([&] {
        payload = 7;
        produced.set_value();
        // 此后不再修改 payload；就绪不等于线程已经结束。
    });

    ready.wait();
    std::cout << "published " << payload << "\n";
    ready.get();
    std::cout << "future valid " << std::boolalpha << ready.valid() << "\n";
    producer.join();
    std::cout << "joinable " << producer.joinable() << "\n";
}
