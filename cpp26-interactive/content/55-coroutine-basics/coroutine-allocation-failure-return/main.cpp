#include <coroutine>
#include <exception>
#include <iostream>
#include <new>

bool fail_alloc = true;
int alloc_calls = 0;
int scan_calls = 0;

class Task {
  public:
    struct promise_type;
    using Handle = std::coroutine_handle<promise_type>;

    explicit Task(Handle handle) noexcept : handle_(handle) {
    }
    Task(const Task &) = delete;
    ~Task() {
        if (handle_) {
            handle_.destroy();
        }
    }

    bool available() const noexcept {
        return static_cast<bool>(handle_);
    }
    void run_once() {
        if (handle_ && !handle_.done()) {
            handle_.resume();
        }
    }

    struct promise_type {
        static void *operator new(std::size_t size) noexcept {
            ++alloc_calls;
            return fail_alloc ? nullptr : ::operator new(size, std::nothrow);
        }
        static void operator delete(void *address, std::size_t) noexcept {
            ::operator delete(address);
        }
        static Task get_return_object_on_allocation_failure() noexcept {
            // 没有帧，返回持空句柄的对象。
            return Task{Handle{}};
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
        void return_void() noexcept {
        }
        void unhandled_exception() {
            std::terminate();
        }
    };

  private:
    Handle handle_;
};

Task scan() {
    ++scan_calls;
    co_return;
}

int main() {
    auto task = scan();
    task.run_once();
    std::cout << alloc_calls << ' ' << std::boolalpha << task.available() << ' '
              << scan_calls << '\n';
}
