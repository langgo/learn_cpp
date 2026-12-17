/*
文件：examples/18_concurrency/18_06_coroutine_generator_state_and_frame_ownership.cpp
示例：继续同一个生成器，保存局部变量并释放协程帧
作用：重复调用 next 生成斐波那契数，检查前六项 1、2、3、5、8、13；然后继续读取，直到下一次加法将要溢出时结束。
知识点：
  - 协程暂停后，局部变量仍保存在协程帧里，下次继续使用原来的值。
  - yield_value 保存当前值并暂停；next 返回 true 后才能读取 value。
  - Generator 只能移动；最终持有帧的对象在析构时用 destroy 释放它。
  - 先检查整数范围，再相加；有符号整数已经溢出后再检查来不及。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.6（Coroutines）；原书第 250 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// Generator 负责释放一个协程帧，移动后由新对象负责；next、value、移动和销毁不能同时操作同一对象。
// 本例的 T 是整数；yield_value 声明了 noexcept，给 T 赋值时不能抛异常。
template<class T>
class Generator {
public:
    struct Promise;
    using promise_type = Promise; // 编译器按 promise_type 这个名字查找协程的 promise 类型，不能任意改名。
    using Handle = std::coroutine_handle<Promise>;
    struct Promise {
        T value{};
        std::exception_ptr error;

        Generator get_return_object() { return Generator{Handle::from_promise(*this)}; }

        // 协程返回给调用者前先暂停；第一次调用 next 才开始执行函数体。
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(T next) noexcept { value = next; return {}; }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { error = std::current_exception(); }
    };

    explicit Generator(Handle handle) : handle_{handle} {}

    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;

    // exchange 取走旧句柄并把它设为空；移动后旧对象不再释放这个帧。
    Generator(Generator&& other) noexcept : handle_{std::exchange(other.handle_, {})} {}
    Generator& operator=(Generator&&) = delete;

    ~Generator() { if (handle_) handle_.destroy(); }

    // 在当前线程继续执行一次；得到新值返回 true，没有句柄或已结束返回 false，协程异常交给调用者。
    bool next()
    {
        if (!handle_ || handle_.done()) return false;

        handle_.resume();
        if (handle_.promise().error) std::rethrow_exception(handle_.promise().error);
        return !handle_.done();
    }

    // 先确认最近一次 next 返回 true；读取前不能再次调用 next，也不能把帧移给其他对象。
    T value() const { return handle_.promise().value; }

private:
    Handle handle_;
};

// 返回管理斐波那契协程的 Generator；下一次求和将超出 long long 范围时结束，不执行溢出加法。
Generator<long long> fibonacci()
{
    long long first = 0;
    long long second = 1;
    for (;;) {
        // 先确认和不会超出 long long 范围，再相加；已经溢出后再检查来不及。
        if (first > std::numeric_limits<long long>::max() - second) co_return;
        const auto next = first + second;
        co_yield next;

        // co_yield 先暂停；下一次 next 才执行这些赋值，两次调用之间局部变量仍保留原值。
        first = second;
        second = next;
    }
}

int main()
{
    auto sequence = fibonacci(); // 只创建一个 sequence，每次 next 都继续同一个协程，沿用上次的局部变量。
    const std::vector<long long> expected{1, 2, 3, 5, 8, 13};
    for (auto value : expected) {
        const bool available = sequence.next();
        assert(available && sequence.value() == value);
        std::cout << sequence.value() << ' ';
    }

    std::cout << '\n';

    // 继续读取剩余项，检查协程能否在下一次加法将要溢出前正常结束。
    while (sequence.next()) {}
    const bool after_end = sequence.next();

    assert(!after_end);
}
