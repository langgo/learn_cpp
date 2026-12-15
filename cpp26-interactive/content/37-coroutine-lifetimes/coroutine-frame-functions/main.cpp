#include <coroutine>
#include <cstddef>
#include <exception>
#include <iostream>
#include <new>

struct Ticket {
    int number;
};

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
        static void *operator new(std::size_t size, Ticket &ticket) {
            std::cout << "ticket " << ticket.number << '\n';
            return ::operator new(size);
        }
        static void *operator new(std::size_t size) {
            std::cout << "default\n";
            return ::operator new(size);
        }
        // 帧销毁时不需要原来的请求参数。
        static void operator delete(void *frame) noexcept {
            std::cout << "release\n";
            ::operator delete(frame);
        }
        Task get_return_object() {
            return Task(Handle::from_promise(*this));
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

Task collect([[maybe_unused]] Ticket ticket) {
    co_return;
}
Task idle() {
    co_return;
}

int main() {
    auto a = collect(Ticket{7});
    auto b = idle();
}
