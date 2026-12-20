#include <iostream>
#include <future>
#include <thread>
#include <exception>
#include <stdexcept>
#include <utility>

int main() {
    std::promise<int> promised;
    auto result = promised.get_future();
    std::jthread producer([p = std::move(promised)]() mutable {
        p.set_value(7);
    });
    const int value = result.get();
    std::cout << value << " " << std::boolalpha << result.valid() << "\n";
    producer.join();
    std::promise<int> common;
    auto shared = common.get_future().share();
    auto observer = shared;
    common.set_value(9);
    std::cout << shared.get() << " " << observer.get() << "\n";
    std::promise<int> failed;
    auto error = failed.get_future();
    failed.set_exception(std::make_exception_ptr(std::runtime_error("task failed")));
    try {
        static_cast<void>(error.get());
    } catch (const std::exception &failure) {
        std::cout << failure.what() << "\n";
    }
    std::future<int> abandoned;
    {
        std::promise<int> unfinished;
        abandoned = unfinished.get_future(); // promise 未设置结果便销毁。
    }
    try {
        static_cast<void>(abandoned.get());
    } catch (const std::future_error &failure) {
        std::cout << (failure.code() ==
                      std::make_error_code(std::future_errc::broken_promise))
                  << "\n";
    }
}
