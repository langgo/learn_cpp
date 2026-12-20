#include <iostream>
#include <map>

int main() {
    std::map<int, int> saved{{1, 10}};
    std::map<int, int> incoming{{1, 11}, {2, 20}};
    saved.merge(incoming);
    saved.at(2) = 22;
    std::cout << saved.at(1) << ' ' << saved.at(2) << ' ' << incoming.size();
    // 来源可能变空，只读取确实保留的记录。
    if (!incoming.empty()) {
        std::cout << ' ' << incoming.at(1);
    }
    std::cout << '\n';
}
