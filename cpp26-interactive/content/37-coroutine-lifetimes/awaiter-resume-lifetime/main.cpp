#include <coroutine>
#include <cstdio>
#include <exception>

struct Task {
    struct promise_type;
    using Handle = std::coroutine_handle<promise_type>;
    Handle handle;

    explicit Task(Handle h) : handle(h) {
    }
    Task(const Task &) = delete;
    ~Task() {
        handle.destroy();
    }

    struct promise_type {
        Task get_return_object() {
            return Task{Handle::from_promise(*this)};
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
};

struct Ticket {
    int id;
    bool immediate;
    bool await_ready() const noexcept {
        return false;
    }
    void await_suspend(std::coroutine_handle<> handle) const {
        // 恢复可能销毁当前等待器，之后只读取普通调用栈中的副本。
        int number = id;
        if (immediate) {
            handle.resume();
        }
        std::printf("record %d\n", number);
    }
    void await_resume() const noexcept {
    }
    ~Ticket() {
        std::puts("destroy ticket");
    }
};

Task read() {
    co_await Ticket{7, true};
    std::puts("continue");
}

int main() {
    auto task = read();
    task.handle.resume();
}
