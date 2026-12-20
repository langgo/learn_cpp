#include <iostream>
#include <coroutine>
#include <exception>

struct Task {
    struct promise_type;
    // 句柄是个成员，帧由 main 在最后显式销毁。
    std::coroutine_handle<promise_type> handle;

    struct promise_type {
        Task get_return_object() noexcept {
            return {std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_never initial_suspend() noexcept {
            return {};
        }
        std::suspend_always final_suspend() noexcept {
            return {};
        }
        void return_void() noexcept {
        }
        void unhandled_exception() {
            std::terminate();
        }
        ~promise_type() {
            std::cout << "destroy frame\n";
        }
    };
};

Task run() {
    std::cout << "body\n";
    co_return;
}

int main() {
    Task task = run();
    std::cout << std::boolalpha << "done: " << task.handle.done() << '\n';
    task.handle.destroy();
}
