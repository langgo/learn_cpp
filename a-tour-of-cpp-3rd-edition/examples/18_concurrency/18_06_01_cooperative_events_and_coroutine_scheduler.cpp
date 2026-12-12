// 对应《A Tour of C++》第 3 版 §18.6.1（Cooperative Multitasking）；原书第 251 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

class Task {
public:
    struct Promise;
    using promise_type = Promise;
    using Handle = std::coroutine_handle<Promise>;
    struct Promise {
        std::exception_ptr error;
        Task get_return_object() { return Task{Handle::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int) noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { error = std::current_exception(); }
    };
    explicit Task(Handle handle) : handle_{handle} {}
    Task(const Task&) = delete;
    Task& operator=(const Task&) = delete;
    Task(Task&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Task& operator=(Task&&) = delete;
    ~Task() { if (handle_) handle_.destroy(); }
    void operator()()
    {
        if (!handle_ || handle_.done()) return;
        handle_.resume();
        if (handle_.promise().error) std::rethrow_exception(handle_.promise().error);
    }
private:
    Handle handle_;
};
struct EventBase {
    virtual void operator()() = 0;
    virtual ~EventBase() = default;
};
template<class Act>
class Event : public EventBase {
public:
    Event(std::string name, Act action) : name_{std::move(name)}, action_{std::move(action)} {}
    void operator()() override { action_(); } // 原书事件保存名称，但输出由动作负责。
private:
    std::string name_;
    Act action_;
};
Task sequencer(int start, int step = 1)
{
    for (int value = start; value < start + step * 5; value += step) {
        std::cout << "value: " << value << '\n';
        co_yield 0; // 交还控制权；下一次恢复时继续此处之后的操作。
    }
}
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
    // 原书两个动作都返回 Task；分别拥有各自保存的协程状态。
    events.push_back(std::make_unique<Event<Task>>("chars   ", char_seq('a')));
    const std::vector<int> order{0, 1, 1, 0, 1, 0, 1, 0, 0};
    int calls = 0;
    for (int index : order) {
        (*events[static_cast<std::size_t>(index)])();
        ++calls;
    }
    assert(calls == 9);
    events.clear(); // 销毁两个事件，也释放它们各自拥有的协程帧。
    // Event 和 Task 的所有者在退出时销毁对象和协程帧，释放 new 分配的资源。
}
