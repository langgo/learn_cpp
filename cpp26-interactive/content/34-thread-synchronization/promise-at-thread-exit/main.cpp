#include <chrono>
#include <future>
#include <iostream>
#include <latch>
#include <thread>

int main() {
    bool at_exit = true;
    std::promise<int> producer;
    auto result = producer.get_future();
    std::latch registered{1}, allow_exit{1};
    std::jthread worker([&] {
        if (at_exit) {
            producer.set_value_at_thread_exit(7);
        } else {
            producer.set_value(7);
        }
        registered.count_down();
        allow_exit.wait();
    });

    registered.wait();
    // 工作线程仍等放行，因此此处观察受控的未退出状态。
    const auto state = result.wait_for(std::chrono::seconds{0});
    std::cout << (state == std::future_status::ready ? "ready" : "timeout") << '\n';
    allow_exit.count_down();
    std::cout << result.get() << '\n';
}
