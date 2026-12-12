// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.2，原书第 175—178 页。
#include <cassert>
import std;

template<class C, class V>
std::vector<typename C::iterator> find_all(C& container, const V& value)
{
    std::vector<typename C::iterator> positions;
    for (auto position = container.begin(); position != container.end(); ++position)
        if (*position == value) positions.push_back(position);
    return positions;
}

int main()
{
    std::string text{"Mary had a little lamb"};
    const auto positions = find_all(text, 'a');
    assert(positions.size() == 4);
    std::cout << "a positions:";
    for (auto position : positions) {
        assert(*position == 'a');
        std::cout << ' ' << std::distance(text.begin(), position);
    }
    std::cout << '\n';
    assert(std::ranges::find(text, 'z') == text.end());
    std::list<int> numbers{1, 2, 3, 1, -11, 2};
    const auto ones = find_all(numbers, 1);
    assert(ones.size() == 2);
    std::vector<std::string> colors{"red", "blue", "green", "green", "orange", "green"};
    // 原容器未扩容或删除元素，保存的迭代器仍可访问对应字符串对象。
    for (auto position : find_all(colors, std::string{"green"})) *position = "vert";
    for (const auto& color : colors) std::cout << color << '\n';
    std::vector<std::ranges::range_value_t<std::string>*> pointers;
    for (char& character : text)
        if (character == 'a') pointers.push_back(std::addressof(character));
    assert(pointers.size() == positions.size());
    std::cout << "list matches=" << ones.size() << " pointer matches=" << pointers.size() << '\n';
}
