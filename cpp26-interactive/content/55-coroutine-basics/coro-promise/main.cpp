#include <iostream>
#include <coroutine>
#include <exception>

struct ImmediateTask {
    // 本次调用的协程协议。返回给 main 的对象没有成员。
    struct promise_type {
        ImmediateTask get_return_object() noexcept {
            std::cout << "get_return_object\n";
            return {};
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
    run();
    std::cout << "after\n";
}
