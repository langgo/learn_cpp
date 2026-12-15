/*
文件：examples/18_concurrency/18_06_cpp23_standard_generator.cpp
示例：用 C++23 generator 逐项读取斐波那契数
作用：标准库提供 generator 时读取并检查前六项；不提供时只输出标准分支未执行的提示。
知识点：
  - std::generator 从 C++23 加入；选择 C++23 模式还不够，标准库也要实现它。
  - 范围 for 每次继续执行同一协程，从 co_yield 取出当前元素。
  - break 提前停止读取后，sequence 析构时释放仍暂停的协程帧。
  - 加法前检查范围，避免 long long 溢出。
背景与标准：
  最低标准：C++23（标准库模块）。
  对应《A Tour of C++》第 3 版 §18.6（Coroutines）；原书第 250 页。
  C++23 对照：使用真实 std::generator；还需要标准库提供该组件。
*/

#include <cassert>
#include <version>

import std;
// 检查标准库的 generator 功能宏；库不提供它时只执行提示分支，不用自制类型替代。
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L

// 标准 generator 负责保存和释放协程帧；迭代时才生成下一项，并在加法将超出 long long 范围前结束。
std::generator<long long> fib()
{
    long long a = 0;
    long long b = 1;
    for (;;) {
        if (a > std::numeric_limits<long long>::max() - b) co_return;
        const auto next = a + b;
        co_yield next;
        a = b;
        b = next;
    }
}
#endif

int main()
{
#if defined(__cpp_lib_generator) && __cpp_lib_generator >= 202207L
    auto sequence = fib(); // 只创建一次 sequence，循环每次都继续同一个协程。
    const long long expected[]{1, 2, 3, 5, 8, 13};
    int index = 0;
    for (long long value : sequence) {
        assert(value == expected[index]);
        std::cout << value << ' ';

        // break 只停止读取；sequence 析构时再释放仍暂停的协程帧。
        if (++index == 6) break;
    }

    assert(index == 6);

    std::cout << '\n';
#else
    std::cout << "std::generator unavailable; standard branch not executed\n";
#endif
}
