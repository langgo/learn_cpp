// 对应《A Tour of C++》第 3 版 §18.6（Coroutines）；原书第 250 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

template<class T>
class Generator {
public:
    struct Promise;
    using promise_type = Promise; // 编译器规定的接口名称。
    using Handle = std::coroutine_handle<Promise>;
    struct Promise {
        T value{};
        std::exception_ptr error;
        Generator get_return_object() { return Generator{Handle::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(T next) noexcept { value = next; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { error = std::current_exception(); }
    };
    explicit Generator(Handle handle) : handle_{handle} {}
    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;
    Generator(Generator&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Generator& operator=(Generator&&) = delete;
    ~Generator() { if (handle_) handle_.destroy(); } // 唯一所有者释放协程帧。
    bool next()
    {
        if (!handle_ || handle_.done()) return false;
        handle_.resume();
        if (handle_.promise().error) std::rethrow_exception(handle_.promise().error);
        return !handle_.done();
    }
    T value() const { return handle_.promise().value; } // 前提：刚调用的 next 返回成功。
private:
    Handle handle_;
};
Generator<long long> fibonacci()
{
    long long first = 0;
    long long second = 1;
    for (;;) {
        // 在相加前检查边界，不能先溢出再用比较判断结束。
        if (first > std::numeric_limits<long long>::max() - second) co_return;
        const auto next = first + second;
        co_yield next;
        first = second;
        second = next;
    }
}
int main()
{
    auto sequence = fibonacci(); // 保留同一个返回对象，下次恢复时继续使用已有状态。
    const std::vector<long long> expected{1, 2, 3, 5, 8, 13};
    for (auto value : expected) {
        const bool available = sequence.next();
        assert(available && sequence.value() == value);
        std::cout << sequence.value() << ' ';
    }
    std::cout << '\n';
    // 把剩余序列读完，验证协程可以在整数边界前正常结束。
    while (sequence.next()) {}
    const bool after_end = sequence.next();
    assert(!after_end);
}
