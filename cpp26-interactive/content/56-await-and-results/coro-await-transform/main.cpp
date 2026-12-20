#include <iostream>
#include <coroutine>
#include <exception>
#include <type_traits>

struct Token {
    int number;
};

struct Adapter {
    int number;
    bool await_ready() const noexcept {
        std::cout << "ready\n";
        return true;
    }
    void await_suspend(std::coroutine_handle<>) const noexcept {
        std::cout << "suspend\n";
    }
    int await_resume() const noexcept {
        std::cout << "resume\n";
        return number;
    }
};

struct ImmediateTask {
    struct promise_type {
        ImmediateTask get_return_object() noexcept {
            std::cout << "get_return_object\n";
            return {};
        }
        std::suspend_never initial_suspend() noexcept {
            std::cout << "initial_suspend\n";
            return {};
        }
        std::suspend_never final_suspend() noexcept {
            std::cout << "final_suspend\n";
            return {};
        }
        Adapter await_transform(Token token) noexcept {
            std::cout << "transform " << token.number << '\n';
            return Adapter{token.number + 1};
        }
        void return_void() noexcept {
            std::cout << "return_void\n";
        }
        void unhandled_exception() {
            std::terminate();
        }
    };
};

ImmediateTask run() {
    auto value = co_await Token{6};
    static_assert(std::is_same_v<decltype(value), int>);
    std::cout << "value " << value << '\n';
    co_return;
}

int main() {
    // promise 先适配等待对象，实际 await_resume 提供表达式结果。
    std::cout << "before\n";
    run();
    std::cout << "after\n";
}
