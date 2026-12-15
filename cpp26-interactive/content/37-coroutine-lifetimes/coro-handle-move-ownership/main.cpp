#include <iostream>
#include <coroutine>
#include <utility>
#include <exception>
#include <cassert>
#include <type_traits>

int destroyed_count = 0;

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
        void unhandled_exception() noexcept {
            std::terminate();
        }
        ~promise_type() {
            ++destroyed_count;
        }
    };
    using Handle = std::coroutine_handle<promise_type>;

    Task(const Task &) = delete;
    Task &operator=(const Task &) = delete;
    Task &operator=(Task &&) = delete;
    // 标准句柄是地址视图；独占所有权的转交和源清空由 Task 自己规定。
    Task(Task &&other) noexcept : handle_{std::exchange(other.handle_, {})} {
    }
    ~Task() {
        if (handle_) {
            handle_.destroy();
        }
    }
    explicit operator bool() const noexcept {
        return static_cast<bool>(handle_);
    }

  private:
    explicit Task(Handle handle) noexcept : handle_{handle} {
    }
    Handle handle_{};
};

Task prepare() {
    co_return;
}

int main() {
    Task::Handle empty;
    Task::Handle null_handle{nullptr};
    assert(!empty && !null_handle);
    static_assert(std::is_copy_constructible_v<Task::Handle>);
    static_assert(!std::is_copy_constructible_v<Task>);
    {
        // prepare 返回初始暂停帧；本例不恢复它，移动后源成为空所有者。
        Task first = prepare();
        Task second = std::move(first);
        std::cout << std::boolalpha << static_cast<bool>(first) << " "
                  << static_cast<bool>(second) << "\n";
    }
    // 只有仍拥有存活暂停帧的 Task 才调用 destroy。
    std::cout << "destroyed " << destroyed_count << "\n";
}
