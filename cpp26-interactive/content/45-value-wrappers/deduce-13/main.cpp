#include <iostream>
#include <array>
#include <tuple>
#include <string>
#include <map>
#include <type_traits>

int main() {
    std::array<int, 2> values{1, 2};
    auto [copy_first, copy_second] = values;
    auto &[first, second] = values;
    first = 9;
    std::cout << copy_first << " " << copy_second << " " << values[0] << " " << second
              << "\n";
    const auto &[read_first, read_second] = values;
    static_assert(std::is_const_v<std::remove_reference_t<decltype(read_first)>>);
    std::cout << read_first << " " << read_second << "\n";
    std::tuple<int, std::string> record{3, "cpp"};
    auto &[count, label] = record;
    count = 4;
    std::cout << std::get<0>(record) << " " << label << "\n";
    int target{6};
    auto references = std::tie(target);
    // 复制 tuple<int&> 仍保留对 target 的引用，不会复制 target 本身。
    auto [referenced] = references;
    referenced = 7;
    std::cout << target << "\n";
    std::map<std::string, int> scores{{"cpp", 1}};
    auto [copied_key, copied_score] = *scores.begin();
    copied_score += 2;
    std::cout << copied_key << " " << copied_score << " " << scores.at("cpp") << "\n";
    // 引用分解 map 的 pair<const Key, Value>，可改值而不可改键。
    for (auto &[key, score] : scores) {
        static_assert(std::is_const_v<std::remove_reference_t<decltype(key)>>);
        score += 2;
        std::cout << key << " " << score << "\n";
    }
}
