#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> scores;
    auto [first, fresh] = scores.try_emplace("Ada", 8);
    auto [same, again] = scores.try_emplace("Ada", 99); // 已有键，不覆盖值。
    std::cout << std::boolalpha << fresh << " " << again << " " << same->second << "\n";
    scores.insert_or_assign("Ada", 10);
    std::cout << first->second << " " << scores.size() << "\n";
    std::multimap<std::string, int> history{{"Ada", 8}, {"Ada", 10}};
    auto [begin, end] = history.equal_range("Ada");
    for (auto it = begin; it != end; ++it)
        std::cout << it->second << " ";
    std::cout << "\n";

    scores.emplace("Aaron", 7);
    for (auto position = scores.begin(); position != scores.end();) {
        if (position->second < 8) {
            position = scores.erase(position);
        } else {
            ++position;
        }
    }
    std::cout << "kept: " << first->first << ' ' << first->second << '\n';
}
