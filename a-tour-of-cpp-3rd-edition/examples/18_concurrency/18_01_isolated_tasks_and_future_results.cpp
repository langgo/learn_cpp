// 对应《A Tour of C++》第 3 版 §18.1（Introduction）；原书第 237 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    // 值捕获隔离任务输入；显式 async 要求另一个线程执行。
    auto squares = std::async(std::launch::async, [values] {
        int total = 0;
        for (int value : values) total += value * value;
        return total;
    });
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    const int square_sum = squares.get(); // get 等待并读取结果，也会传播任务异常。
    assert(sum == 10 && square_sum == 30);
    std::cout << "sum=" << sum << " squares=" << square_sum << '\n';
}
