#include <iostream>
#include <coroutine>
#include <exception>
#include <optional>
#include <stdexcept>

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
        std::exception_ptr error;

        void return_value(int value) noexcept {
            result = value;
        }
        void unhandled_exception() noexcept {
            // 先把异常保存在帧里，调用方读取结果时再处理。
            error = std::current_exception();
            std::cout << "stored exception\n";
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
        const auto &promise = handle_.promise();
        if (promise.error)
            std::rethrow_exception(promise.error);
        return promise.result;
    }

  private:
    explicit Task(std::coroutine_handle<promise_type> handle) noexcept
        : handle_(handle) {
    }
    std::coroutine_handle<promise_type> handle_;
};

Task compute(bool fail) {
    if (fail)
        throw std::runtime_error{"no result"};
    co_return 6 * 7;
}

int main() {
    Task good = compute(false);
    good.resume();
    std::cout << "value " << *good.result() << '\n';

    Task bad = compute(true);
    bad.resume();
    std::cout << "back in main\n";
    try {
        static_cast<void>(bad.result());
    } catch (const std::runtime_error &error) {
        std::cout << "caught " << error.what() << '\n';
    }
}
