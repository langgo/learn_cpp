#include <chrono>
#include <future>
#include <iostream>

int main() {
    using namespace std::chrono_literals;
    // deferred 任务等到 get 或 wait 才在调用线程开始执行。
    auto result = std::async(std::launch::deferred, [] {
        return 42;
    });
    const auto status = result.wait_for(0s);
    std::cout << std::boolalpha << (status == std::future_status::deferred) << '\n';
    std::cout << result.get() << '\n';
}
