#include <coroutine>
#include <exception>
#include <iostream>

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

    // 自定义所有者只持有一个帧，禁止复制，避免重复销毁。
    Task(const Task &) = delete;
    Task &operator=(const Task &) = delete;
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

struct Step {
    bool await_ready() const noexcept {
        return false;
    }
    std::coroutine_handle<> await_suspend(std::coroutine_handle<>) const noexcept {
        std::cout << 'S';
        // 恢复返回的 noop 协程，不会让当前协程继续。
        return std::noop_coroutine();
    }
    void await_resume() const noexcept {
        std::cout << 'R';
    }
};

Task run() {
    std::cout << 'A';
    co_await Step{};
    std::cout << 'B';
    co_return;
}

int main() {
    Task task = run();
    std::cout << '0';
    task.resume();
    std::cout << '1';
    task.resume();
    std::cout << "2\n";
}
