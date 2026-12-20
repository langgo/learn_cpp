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
        std::suspend_always initial_suspend() noexcept {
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
    std::cout << "created\n";
    // 同一个 main 可以观察两种起点策略。
    if (!task.handle.done())
        task.handle.resume();
    std::cout << "back in main\n";
    task.handle.destroy();
}
