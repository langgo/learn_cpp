// 对应《A Tour of C++》第 3 版 §18.5.4（Stopping a thread）；原书第 248 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int find_any(const std::vector<std::string>& values, const std::string& target)
{
    std::atomic<int> result{-1};
    std::stop_source stop;
    auto search = [&](std::stop_token token, std::size_t first, std::size_t last) {
        for (auto index = first; index != last && !token.stop_requested(); ++index) {
            if (values[index] == target) {
                int expected = -1;
                // 只发布第一个结果；多个匹配时结果下标不保证最小。
                result.compare_exchange_strong(expected, static_cast<int>(index));
                stop.request_stop(); // 所有工作线程共享同一个停止状态。
                return;
            }
        }
    };
    const auto middle = values.size() / 2;
    std::jthread worker1{search, stop.get_token(), std::size_t{0}, middle};
    std::jthread worker2{search, stop.get_token(), middle, values.size()};
    worker1.join();
    worker2.join(); // 未命中也会走完范围，正常结束，无需无限轮询。
    return result.load();
}
int main()
{
    const std::vector<std::string> values{"red", "green", "blue", "white"};
    const int found = find_any(values, "blue");
    const int missing = find_any(values, "black");
    const int empty = find_any({}, "blue");
    assert(found == 2 && missing == -1 && empty == -1);
    std::stop_source source;
    int callbacks = 0;
    std::stop_callback callback{source.get_token(), [&] { ++callbacks; }};
    const bool first_request = source.request_stop();
    const bool second_request = source.request_stop();
    assert(first_request && !second_request && callbacks == 1);
    std::cout << "found=" << found << " missing=" << missing << " empty=" << empty
              << " callbacks=" << callbacks << '\n';
}
