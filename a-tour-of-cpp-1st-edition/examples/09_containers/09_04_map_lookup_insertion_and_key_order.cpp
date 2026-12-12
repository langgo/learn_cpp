// 最低标准：C++11
// 对应《A Tour of C++》§9.4，原书第 101—102 页。
// 有序键查询与会插入缺失键的下标操作。
#include <cassert>
#include <iostream>
#include <map>
#include <string>

int main()
{
    // map 按键比较关系组织唯一键，查询为 O(log n)；红黑树是常见实现而非标准布局。
    // 元素类型为 pair<const string, int>，键不可直接修改，映射值可以修改。
    std::map<std::string, int> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    const auto before = phone_book.size();
    // find 不插入；未找到返回 end，不能解引用这个返回位置。
    const auto missing = phone_book.find("Unknown");
    // 同时验证未找到和容器大小不变，区别于下面具有插入副作用的下标查询。
    assert(missing == phone_book.end() && phone_book.size() == before);
    if (missing != phone_book.end() || phone_book.size() != before) return 1;
    std::cout << "find size: " << phone_book.size() << '\n';
    // 下标访问缺失键时，会插入值初始化的 int，即 0。
    std::cout << "subscript missing: " << phone_book["Unknown"] << '\n';
    // insert 明确请求添加；已有等价键时保留原映射值，插入不使已有元素位置失效。
    phone_book.insert({"Linus", 789});
    assert(phone_book.size() == 5);
    // 遍历服从键的比较顺序，因此 Bertrand Arthur William Russell 排在 David Hume 之前，与初始化时的插入顺序无关。
    for (const auto& entry : phone_book)
        std::cout << entry.first << ": " << entry.second << '\n';
}
