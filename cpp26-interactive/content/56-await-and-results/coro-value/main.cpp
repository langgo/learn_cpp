#include <iostream>
#include <coroutine>
#include <exception>
#include <optional>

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
        int result = 0;

        void return_value(int value) noexcept {
            result = value;
        }
        void unhandled_exception() {
            std::terminate();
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

    std::optional<int> result() const {
        // 只有到达最终暂停点后，结果才可以读取。
        if (!handle_.done())
            return std::nullopt;
        return handle_.promise().result;
    }

  private:
    explicit Task(std::coroutine_handle<promise_type> handle) noexcept
        : handle_(handle) {
    }
    std::coroutine_handle<promise_type> handle_;
};

Task compute() {
    co_await std::suspend_always{};
    co_return 6 * 7;
}

int main() {
    Task task = compute();
    if (!task.result())
        std::cout << "pending\n";
    task.resume();
    if (!task.result())
        std::cout << "still pending\n";
    task.resume();
    if (auto value = task.result())
        std::cout << *value << '\n';
}
