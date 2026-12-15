/*
文件：examples/18_concurrency/18_05_04_cooperative_search_stop_and_no_match.cpp
示例：找到一个匹配项后，请其他搜索线程停止
作用：两个线程各搜半个容器；找到匹配后写入原子下标并请求停止；检查命中、未命中、空输入和停止回调。
知识点：
  - compare_exchange 只让一个线程把 -1 改成匹配下标，后来的结果不覆盖它。
  - 停止令牌只记录请求；线程检查到请求后才主动退出。
  - 先 join，再读结果；有多个匹配项时，返回的下标不一定最小。
  - 第一次请求停止会调用回调；再次请求不会重复调用这个回调。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.5.4（Stopping a thread）；原书第 248 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 读取原来的 values 和 target 查找任意匹配；调用结束前输入不能销毁或被其他线程修改，下标不能超出 int 范围。
// 返回前等待两个线程结束；没找到或输入为空时返回 -1，有多个匹配时不一定返回最小下标。
int find_any(const std::vector<std::string>& values, const std::string& target)
{
    // 用原子变量保存匹配下标；没有指定内存序的操作使用默认 seq_cst，即顺序一致。
    std::atomic<int> result{-1};
    std::stop_source stop;
    // 每次搜索的边界必须满足 first <= last <= values.size()；只读输入，用 result 保存下标，用 stop 请求停止。
    auto search = [&](std::stop_token token, std::size_t first, std::size_t last) {
        for (auto index = first; index != last && !token.stop_requested(); ++index) {
            if (values[index] == target) {
                int expected = -1;

                // 比较 result 仍为 -1 才写入下标；其他线程发现已有结果就不覆盖它。
                result.compare_exchange_strong(expected, static_cast<int>(index));

                // 请求不会强行中断线程；另一个搜索任务检查到停止状态后才退出。
                stop.request_stop(); // 两个工作线程的令牌都观察同一个 stop_source。
                return;
            }
        }
    };
    const auto middle = values.size() / 2;
    std::jthread worker1{search, stop.get_token(), std::size_t{0}, middle};
    std::jthread worker2{search, stop.get_token(), middle, values.size()};
    worker1.join();
    worker2.join(); // 没找到时也会搜完自己的区间并结束，不会让调用者一直轮询等待。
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

    // 本例只有当前线程请求停止；第一次 request_stop 返回前回调已经执行完。
    const bool first_request = source.request_stop();
    const bool second_request = source.request_stop();

    assert(first_request && !second_request && callbacks == 1);

    std::cout << "found=" << found << " missing=" << missing << " empty=" << empty
              << " callbacks=" << callbacks << '\n';
}
