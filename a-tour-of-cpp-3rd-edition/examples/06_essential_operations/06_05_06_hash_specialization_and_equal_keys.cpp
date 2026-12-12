// 对应《A Tour of C++》第三版 §6.5.6；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;

struct Key {
    int group;
    int item;
    bool operator==(const Key&) const = default;
};

namespace std {
template<> struct hash<Key> {
    std::size_t operator()(const Key& key) const noexcept {
        // 哈希与相等比较使用相同字段；不同键可以产生相同的哈希值。
        return std::hash<int>{}(key.group) ^ (std::hash<int>{}(key.item) << 1);
    }
};
}

int main() {
    const Key key{1, 2};
    const Key copy = key;
    assert(key == copy && std::hash<Key>{}(key) == std::hash<Key>{}(copy));
    std::unordered_map<Key, std::string> names;
    names.emplace(key, "entry");
    assert(names.at(copy) == "entry");
    std::cout << "lookup=" << names.at(copy) << ", size=" << names.size() << '\n';
}
