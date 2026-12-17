/*
文件：examples/18_concurrency/18_05_01_promise_value_and_exception_transfer.cpp
示例：通过 promise 传回计算结果或异常
作用：启动一次成功和一次失败的计算，两个 future 分别得到 42 和异常文本；检查 get 后 future 已无效。
知识点：
  - promise 把值或异常写入共享状态，future 等待并读取它。
  - 工作线程要先捕获异常，再用 set_exception 保存；不能让异常跑出线程入口。
  - get 取结果，不是 join；jthread 仍负责等待线程结束。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.5.1（future and promise）；原书第 245 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 把 42 或计算异常写入 promise；promise 必须有效且尚未存入结果，调用结束前不能销毁，也不能有其他线程同时写入结果。
// 计算失败时保存异常；接收方调用 future::get 时会重新收到这个异常。
void compute(std::promise<int>& result, bool fail)
{
    try {
        if (fail) throw std::runtime_error{"calculation failed"};
        result.set_value(42);
    } catch (...) {
        // current_exception 取出 catch 中的异常，set_exception 保存它，接收线程在 get 时重新抛出它。
        result.set_exception(std::current_exception());
    }
}

int main()
{
    std::promise<int> good_promise;
    std::promise<int> bad_promise;

    // 每个 promise 只能调用一次 get_future；先拿到 future，再启动计算线程。
    auto good = good_promise.get_future();
    auto bad = bad_promise.get_future();
    std::jthread worker1{compute, std::ref(good_promise), false};
    std::jthread worker2{compute, std::ref(bad_promise), true};

    // get 只等结果写好；它不是 join，worker 析构时还要等线程结束。
    const int value = good.get();
    std::string error;
    try { static_cast<void>(bad.get()); }
    catch (const std::runtime_error& exception) { error = exception.what(); }

    assert(value == 42 && error == "calculation failed");
    assert(!good.valid() && !bad.valid()); // get 后普通 future 不再有效，不能再取一次结果。

    std::cout << "value=" << value << " error=" << error << '\n';
}
