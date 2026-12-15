#include <iostream>
#include <coroutine>
#include <exception>
#include <stdexcept>

struct Registration {
    bool fail;
    bool await_ready() const noexcept {
        return false;
    }
    bool await_suspend(std::coroutine_handle<>) const {
        std::cout << "hook\n";
        // 演示登记步骤失败；没有向外发布或保存协程句柄。
        if (fail) {
            throw std::runtime_error{"registration failed"};
        }
        // 正常路径也不保持挂起，立即继续到 await_resume。
        return false;
    }
    void await_resume() const noexcept {
        std::cout << "resume\n";
    }
};

struct ImmediateTask {
    struct promise_type {
        ImmediateTask get_return_object() noexcept {
            return {};
        }
        std::suspend_never initial_suspend() noexcept {
            return {};
        }
        std::suspend_never final_suspend() noexcept {
            return {};
        }
        void return_void() noexcept {
        }
        void unhandled_exception() {
            std::terminate();
        }
    };
};

ImmediateTask run() {
    try {
        co_await Registration{true};
        std::cout << "after\n";
    } catch (const std::runtime_error &) {
        // 编译器恢复当前协程并在 co_await 处重抛，跳过 await_resume。
        std::cout << "caught\n";
    }
    std::cout << "end\n";
    co_return;
}

int main() {
    run();
}
