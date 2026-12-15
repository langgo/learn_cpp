/*
文件：examples/06_essential_operations/06_05_06_hash_specialization_and_equal_keys.cpp
示例：自定义键的哈希特化与相等规则
作用：为 Key 提供哈希函数，用相等的副本查询 unordered_map 中同一个条目。
知识点：
  - 为自己的 Key 类型提供 std::hash<Key>，unordered_map 才能按这组成员计算哈希。
  - 相等键必须产生相同哈希值，不相等键允许碰撞。
  - unordered_map 先用哈希寻找位置，再比较键是否相等。
背景与标准：
  对应《A Tour of C++》第三版 §6.5.6；书内第 84 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

struct Key {
    int group;
    int item;

    bool operator==(const Key&) const = default;
};

namespace std {
// 这里只为自己的 Key 提供 std::hash<Key> 的完整特化，不能借此随意向 std 添加其他函数。
template<> struct hash<Key> {
    // 哈希与相等比较使用相同字段；相等键哈希相同，不同键允许碰撞。
    std::size_t operator()(const Key& key) const noexcept {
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

    // copy 和 key 的成员值相同，所以能查到同一个条目；查询不要求它们是同一个对象。
    assert(names.at(copy) == "entry");

    std::cout << "lookup=" << names.at(copy) << ", size=" << names.size() << '\n';
}
