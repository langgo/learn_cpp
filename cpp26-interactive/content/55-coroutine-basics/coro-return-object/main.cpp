#include <iostream>
#include <coroutine>
#include <exception>

struct ImmediateTask {
    // 调用者用这个字段观察 get_return_object() 交出的值。
    int number;

    struct promise_type {
        ImmediateTask get_return_object() noexcept {
            std::cout << "get_return_object\n";
            return {7};
        }
        std::suspend_never initial_suspend() noexcept {
            std::cout << "initial_suspend\n";
            return {};
        }
        std::suspend_never final_suspend() noexcept {
            std::cout << "final_suspend\n";
            return {};
        }
        void return_void() noexcept {
            std::cout << "return_void\n";
        }
        void unhandled_exception() {
            std::terminate();
        }
    };
};

ImmediateTask run() {
    std::cout << "body\n";
    co_return;
}

int main() {
    std::cout << "before\n";
    ImmediateTask task = run();
    std::cout << "task.number: " << task.number << '\n';
}
