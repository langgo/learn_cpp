#include <coroutine>
#include <exception>
#include <iostream>

class Task {
  public:
    struct promise_type {
        int received;
        int result = 0;

        explicit promise_type(int &parameter) noexcept : received(parameter) {
            // 值形参时，修改的是帧内副本。
            parameter += 2;
        }

        Task get_return_object() noexcept {
            return Task{Handle::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept {
            return {};
        }
        std::suspend_always final_suspend() noexcept {
            return {};
        }
        void return_value(int value) noexcept {
            result = value;
        }
        void unhandled_exception() noexcept {
            std::terminate();
        }
    };

    using Handle = std::coroutine_handle<promise_type>;

    Task(const Task &) = delete;
    ~Task() {
        handle_.destroy();
    }

    const promise_type &state() const {
        return handle_.promise();
    }
    void run_once() {
        handle_.resume();
    }

  private:
    explicit Task(Handle handle) noexcept : handle_(handle) {
    }
    Handle handle_;
};

Task score(int count) {
    co_return count * 3;
}

int main() {
    int quota = 4;
    auto task = score(quota);
    const auto &state = task.state();
    std::cout << quota << ' ' << state.received << ' ' << state.result << '\n';
    task.run_once();
    std::cout << quota << ' ' << state.received << ' ' << state.result << '\n';
}
