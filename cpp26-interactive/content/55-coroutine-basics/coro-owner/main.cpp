#include <iostream>
#include <coroutine>
#include <exception>

class Task {
  public:
    struct promise_type {
        Task get_return_object() noexcept {
            return Task{std::coroutine_handle<promise_type>::from_promise(*this)};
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

    // 禁止复制 Task，避免两个对象销毁同一个帧。
    Task(const Task &) = delete;
    Task &operator=(const Task &) = delete;

    // Task 析构时销毁它拥有的帧。
    ~Task() {
        handle_.destroy();
    }

    void resume() {
        if (!handle_.done())
            handle_.resume();
    }

  private:
    explicit Task(std::coroutine_handle<promise_type> handle) noexcept
        : handle_(handle) {
    }
    std::coroutine_handle<promise_type> handle_;
};

Task run() {
    std::cout << "body\n";
    co_return;
}

int main() {
    {
        Task task = run();
        std::cout << "created\n";
        task.resume();
        std::cout << "back in main\n";
    }
    std::cout << "after scope\n";
}
