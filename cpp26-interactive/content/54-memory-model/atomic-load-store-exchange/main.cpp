#include <atomic>
#include <iostream>

int main() {
    std::atomic<int> state{0};
    const int before = state.load();
    state.store(7);
    const int stored = state.load();
    std::cout << before << ' ' << stored << '\n';

    // 一次读改写同时记录被替换的状态。
    const int old = state.exchange(9);
    std::cout << old << ' ' << state.load() << '\n';

    const bool always = std::atomic<int>::is_always_lock_free;
    const bool here = state.is_lock_free();
    std::cout << std::boolalpha << (!always || here) << '\n';
}
