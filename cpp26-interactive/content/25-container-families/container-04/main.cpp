#include <iostream>
#include <list>
#include <iterator>

int main() {
    std::list<int> values{1, 3};
    auto saved = std::next(values.begin());
    // 在原节点之前插入，不会使指向节点 3 的 saved 失效。
    values.insert(saved, 2);
    std::cout << *saved << " " << values.size() << "\n";
    std::cout << "values:";
    for (int value : values) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';

    values.push_back(1);
    values.push_back(1);
    const auto next = values.erase(values.begin());
    std::cout << "erase next and size: " << *next << ' ' << values.size() << '\n';
    values.remove(1);
    std::cout << "remove kept and size: " << *saved << ' ' << values.size() << '\n';

    int &kept = *saved;
    values.push_front(0);
    std::cout << "front and kept: " << values.front() << ' ' << *saved << ' ' << kept
              << '\n';
}
