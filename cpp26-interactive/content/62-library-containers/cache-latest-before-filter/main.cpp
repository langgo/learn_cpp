#include <iostream>
#include <ranges>
#include <string>

int main() {
#if defined(__cpp_lib_ranges_cache_latest) && __cpp_lib_ranges_cache_latest >= 202411L
    const int ids[] = {-1, 5, 7};
    auto render = [](int id) {
        return id < 0 ? std::string{} : std::to_string(id);
    };
    auto usable = [](const std::string &text) {
        return !text.empty();
    };
    auto rows = ids | std::views::transform(render) | std::views::cache_latest |
                std::views::filter(usable);

    auto it = rows.begin();
    const std::string &current = *it;
    const bool same = &current == &*it;
    // 递增会清掉缓存。先复制成自有字符串。
    const std::string saved = current;
    ++it;
    std::cout << same << ' ' << saved << ' ' << *it << '\n';
#else
    // 检测分支只报告接口缺失。
    std::cout << "cache_latest unavailable: standard branch not executed\n";
#endif
}
