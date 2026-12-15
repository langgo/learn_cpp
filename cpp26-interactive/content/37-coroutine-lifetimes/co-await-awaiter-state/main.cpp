#include <coroutine>
#include <exception>
#include <iostream>

struct Immediate {
    struct promise_type {
        Immediate get_return_object() {
            return {};
        }
        std::suspend_never initial_suspend() noexcept {
            return {};
        }
        std::suspend_never final_suspend() noexcept {
            return {};
        }
        void return_void() {
        }
        void unhandled_exception() {
            std::terminate();
        }
    };
};

struct Poll {
    int count = 0;
    bool await_ready() const noexcept {
        return true;
    }
    void await_suspend(std::coroutine_handle<>) const noexcept {
    }
    int await_resume() noexcept {
        return ++count;
    }
};

struct Ticket {
    Poll poll;
    // 按值返回使每次等待使用一份独立的计数对象。
    Poll operator co_await() & noexcept {
        return poll;
    }
};

Immediate read_twice(Ticket &ticket, int &first, int &second) {
    first = co_await ticket;
    second = co_await ticket;
}

int main() {
    Ticket ticket;
    int first = 0;
    int second = 0;
    read_twice(ticket, first, second);
    std::cout << first << ' ' << second << ' ' << ticket.poll.count << '\n';
}
