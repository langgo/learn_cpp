// 对应《A Tour of C++》第 3 版 §18.5.1（future and promise）；原书第 245 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

void compute(std::promise<int>& result, bool fail)
{
    try {
        if (fail) throw std::runtime_error{"calculation failed"};
        result.set_value(42);
    } catch (...) {
        // current_exception 保留被捕获的异常，get 在接收线程重抛。
        result.set_exception(std::current_exception());
    }
}
int main()
{
    std::promise<int> good_promise;
    std::promise<int> bad_promise;
    auto good = good_promise.get_future();
    auto bad = bad_promise.get_future();
    std::jthread worker1{compute, std::ref(good_promise), false};
    std::jthread worker2{compute, std::ref(bad_promise), true};
    const int value = good.get();
    std::string error;
    try { static_cast<void>(bad.get()); }
    catch (const std::runtime_error& exception) { error = exception.what(); }
    assert(value == 42 && error == "calculation failed");
    assert(!good.valid() && !bad.valid()); // 普通 future 的 get 消费其共享状态。
    std::cout << "value=" << value << " error=" << error << '\n';
}
