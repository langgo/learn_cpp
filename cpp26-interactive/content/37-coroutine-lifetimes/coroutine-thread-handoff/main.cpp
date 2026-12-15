#include <coroutine>
#include <exception>
#include <iostream>
#include <thread>

thread_local int worker_tag = 0;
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

Task update(int &before, int &after) {
    before = worker_tag;
    co_await std::suspend_always{};
    after = worker_tag;
}

int main() {
    worker_tag = 7;
    int before = 0;
    int after = 0;
    auto task = update(before, after);
    task.handle.resume();
    const bool hand_off = true;
    // 本例只让一个线程在任一时刻恢复该帧。
    if (hand_off) {
        std::jthread worker([&] {
            worker_tag = 9;
            task.handle.resume();
        });
    } else {
        task.handle.resume();
    }
    std::cout << before << ' ' << after << ' ' << task.handle.done() << '\n';
}
