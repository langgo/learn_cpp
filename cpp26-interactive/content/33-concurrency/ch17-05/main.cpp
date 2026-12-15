#include <iostream>
#include <future>

int main() {
    // 显式异步策略避免默认策略可能选择延迟执行。
    auto result = std::async(std::launch::async, [] {
        return 6 * 7;
    });
    // 取得结果会等待，也会重新抛出任务保存的异常；此后不能重复取值。
    const int value = result.get();
    std::cout << value << " " << std::boolalpha << result.valid() << "\n";
}
