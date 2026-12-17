/*
文件：examples/18_concurrency/18_06_01_cooperative_events_and_coroutine_scheduler.cpp
示例：按给定顺序继续执行两个协程
作用：两个事件分别保存整数和字符协程；按照 order 中的下标继续执行共 9 次，最后销毁事件并释放协程帧。
知识点：
  - initial_suspend 让协程先暂停；每次输出后 co_yield 再暂停，等下一次调用。
  - order 决定在当前线程中先继续哪个协程；不会自动启动其他线程。
  - Task 只能移动，不能复制；负责在析构时用 destroy 释放协程帧。
  - 协程把异常存入 promise；继续执行它的调用者会收到重新抛出的异常。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.6.1（Cooperative Multitasking）；原书第 251 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// Task 负责释放所持有的协程帧，只能移动，不能复制；继续执行、移动和销毁不能在多个线程同时进行。
class Task {
public:
    struct Promise;
    using promise_type = Promise;
    using Handle = std::coroutine_handle<Promise>;
    struct Promise {
        std::exception_ptr error;

        Task get_return_object() { return Task{Handle::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }

        // 协程结束后保留帧，由 Task 析构时释放；这里不提前释放，避免之后再次 destroy。
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int) noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { error = std::current_exception(); }
    };

    explicit Task(Handle handle) : handle_{handle} {}

    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;

    // 把句柄交给新 Task，并清空旧 Task；最后只由新对象释放帧。
    Task(Task&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Task& operator=(Task&&) = delete;

    ~Task() { if (handle_) handle_.destroy(); }

    // 在当前线程继续执行到下一次暂停或结束；没有句柄或已经结束就不执行，协程中的异常会重新抛给调用者。
    void operator()()
    {
        if (!handle_ || handle_.done()) return;

        handle_.resume();
        if (handle_.promise().error) std::rethrow_exception(handle_.promise().error);
    }

private:
    Handle handle_;
};

// 析构函数是 virtual，所以通过 EventBase 的指针销毁时也会调用具体事件的析构。
struct EventBase {
    virtual void operator()() = 0;

    virtual ~EventBase() = default;
};

// Event 保存名称和动作，调用它就执行动作；名称按原书保留，输出只由动作完成。
template<class Act>
class Event : public EventBase {
public:
    Event(std::string name, Act action) : name_{std::move(name)}, action_{std::move(action)} {}

    void operator()() override { action_(); }

private:
    std::string name_;
    Act action_;
};

// 返回每次继续执行才输出一项的五项序列；step 必须为正，step*5 和 start+step*5 都不能超出 int 范围。
Task sequencer(int start, int step = 1)
{
    for (int value = start; value < start + step * 5; value += step) {
        std::cout << "value: " << value << '\n';
        co_yield 0; // 暂停并返回调用者；下次继续执行时从这里之后开始。
    }
}

// 返回每次继续执行才输出一项的四项字符序列；递增过程和最后的终止值都不能超出 char 范围。
Task char_seq(char start)
{
    for (char value = start; value < start + 4; ++value) {
        std::cout << "value: " << value << '\n';
        co_yield 0;
    }
}

int main()
{
    std::vector<std::unique_ptr<EventBase>> events;
    events.push_back(std::make_unique<Event<Task>>("integers ", sequencer(10)));

    // 原书的两个动作都返回 Task；整数和字符序列各保存自己的局部状态。
    events.push_back(std::make_unique<Event<Task>>("chars   ", char_seq('a')));

    // 按这些下标轮流继续两个协程；所有动作都在当前线程执行，不受线程调度先后影响。
    const std::vector<int> order{0, 1, 1, 0, 1, 0, 1, 0, 0};
    int calls = 0;
    for (int index : order) {
        (*events[static_cast<std::size_t>(index)])();
        ++calls;
    }

    assert(calls == 9);

    events.clear(); // 销毁两个事件；其中的 Task 也随之析构并释放各自的协程帧。

    // unique_ptr 负责销毁 Event，Event 中的 Task 负责释放协程帧，避免泄漏动态分配的资源。
}
