// 对应《A Tour of C++》第 3 版 §18.5（Communicating Tasks）；原书第 245 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    std::promise<int> promise;
    auto promised = promise.get_future();
    promise.set_value(10); // promise 写入共享状态，future 读取它。
    std::packaged_task<int()> packaged{[] { return 20; }};
    auto wrapped = packaged.get_future();
    packaged(); // 包装器也可以在当前线程执行，并不自行创建线程。
    auto launched = std::async(std::launch::async, [] { return 30; });
    const int first = promised.get();
    const int second = wrapped.get();
    const int third = launched.get();
    assert(first == 10 && second == 20 && third == 30);
    std::cout << "promise=" << first << " packaged=" << second << " async=" << third << '\n';
}
