// 最低标准：C++11
// 对应《A Tour of C++》§10.2，原书第 108—111 页。
// 泛型查找返回借用的元素位置，算法通过迭代器与容器分离。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <list>
#include <string>
#include <vector>

// typename 指明依赖名字 iterator 是类型；别名模板避免反复书写这项限定。
template<typename Container>
using Iterator = typename Container::iterator;

// 本版本接收可写容器，返回其可写迭代器；只读版本需采用 const_iterator。
// 算法只要求相应迭代、相等操作，不必了解容器内部布局。
template<typename Container, typename Value>
std::vector<Iterator<Container>> find_all(Container& container, const Value& value)
{
    // result 保存借用的位置，不复制或拥有被查找元素；源容器必须活得更久。
    std::vector<Iterator<Container>> result;
    // != end 保证不解引用尾后位置；++ 只从有效元素推进，未找到时结果为空。
    for (auto position = container.begin(); position != container.end(); ++position)
        if (*position == value)
            result.push_back(position);
    return result;
}

bool has_c(const std::string& text, char character)
{
    // find 返回首个匹配位置；未找到用传入范围的末尾表示，不返回空指针。
    return std::find(text.begin(), text.end(), character) != text.end();
}

int main()
{
    std::string text{"Mary had a little lamb"};
    // 返回结果容器时，移动或拷贝消除不会延长 text 的生命周期，也不能防止其迭代器失效。
    const auto matches = find_all(text, 'a');
    assert(matches.size() == 4 && !has_c(text, 'z'));
    // 只修改字符值，不插入、删除或扩容，因此这些字符串迭代器仍可继续使用。
    for (auto position : matches) {
        assert(*position == 'a');
        *position = 'A'; // 只改字符值，不改变字符串大小。
    }
    std::cout << text << '\n';
    std::cout << "matches: " << matches.size() << '\n';

    // 原书浮点链表保留原值；find_all 的相等比较是搜索条件，不是浮点计算误差断言。
    std::list<double> numbers{1.1, 2.2, 3.3, 1.1};
    const auto number_matches = find_all(numbers, 1.1);
    // 验证匹配的是首尾两个节点，不对浮点运算结果做精确相等断言。
    assert(number_matches.size() == 2);
    assert(number_matches.front() == numbers.begin());
    auto last = numbers.end();
    --last;
    assert(number_matches.back() == last);
    for (double value : numbers)
        std::cout << value << ' ';
    std::cout << '\n';

    std::vector<std::string> colors{"red", "blue", "green", "green", "orange", "green"};
    // 修改 vector 的 string 元素值，不修改外层 vector 的大小或容量。
    // 若改为向 vector 追加并重新分配，已返回的位置便不能继续解引用。
    for (auto position : find_all(colors, "green"))
        *position = "vert";
    assert(find_all(colors, "green").empty());
    for (const auto& color : colors)
        std::cout << color << ' ';
    std::cout << '\n';
}
