#include <iostream>
#include <type_traits>

struct Config {
    int quota;
};
using Value = std::common_type_t<Config &, const Config &>;
static_assert(std::is_same_v<Value, Config>);

template <class L, class R>
    requires(std::is_lvalue_reference_v<L> && std::is_lvalue_reference_v<R>)
auto choose(bool use_live, L &&live, R &&backup) -> std::common_reference_t<L, R> {
    return use_live ? live : backup;
}

int main() {
    Config live{7};
    const Config backup{4};
    // 选择后更新活动配置，观察保存的引用指向谁。
    const auto &selected = choose(true, live, backup);
    live.quota = 9;
    std::cout << selected.quota << '\n';
}
