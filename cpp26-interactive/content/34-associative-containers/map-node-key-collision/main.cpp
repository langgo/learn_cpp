#include <iostream>
#include <map>
#include <string>
#include <utility>

int main() {
    std::map<int, std::string> values{{1, "one"}, {2, "two"}};
    auto node = values.extract(1);
    node.key() = 2;
    auto result = values.insert(std::move(node));
    std::cout << "inserted " << std::boolalpha << result.inserted << '\n';
    if (!result.inserted) {
        // 插入冲突时，未插入节点由返回结果的 node 持有。
        std::cout << "retained " << result.node.mapped() << '\n';
        result.node.key() = 3;
        auto retry = values.insert(std::move(result.node));
        std::cout << "retry " << retry.inserted << '\n';
    }
    std::cout << "keys:";
    for (const auto &entry : values) {
        std::cout << ' ' << entry.first << ':' << entry.second;
    }
    std::cout << '\n';
}
