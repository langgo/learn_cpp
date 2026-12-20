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

// 本例定义的等待器。由调用者负责再次恢复。
struct Step {
    bool await_ready() const noexcept {
        return false;
    }
    void await_suspend(std::coroutine_handle<>) const noexcept {
    }
    int await_resume() const noexcept {
        return 42;
    }
};

Task run() {
    std::cout << "start\n";
    // 第一次恢复在此停下。第二次恢复才执行下一行。
    int value = co_await Step{};
    std::cout << value << '\n';
    co_return;
}

int main() {
    Task task = run();
    task.resume();
    std::cout << "paused\n";
    task.resume();
}
