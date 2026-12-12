// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.3，原书第 178—179 页。
#include <cassert>
import std;

int main()
{
    std::vector<char> contiguous{'P', 'i', 'e', 't'};
    std::list<char> linked{'P', 'i', 'e', 't'};
    static_assert(std::contiguous_iterator<decltype(contiguous.begin())>);
    static_assert(std::bidirectional_iterator<decltype(linked.begin())>);
    static_assert(!std::random_access_iterator<decltype(linked.begin())>);
    // 数组没有 iterator 成员类型，但 iterator_t 仍可取得指针类型。
    using ArrayIterator = std::ranges::iterator_t<int[3]>;
    static_assert(std::same_as<ArrayIterator, int*>);
    auto vector_position = contiguous.begin() + 2;
    auto list_position = linked.begin();
    std::advance(list_position, 2);
    assert(*vector_position == 'e' && *list_position == 'e');
    std::cout << "vector=" << *vector_position << " list=" << *list_position << '\n';
    const auto& read_only = contiguous;
    static_assert(std::same_as<decltype(*read_only.begin()), const char&>);
    std::cout << "array iterator is pointer=" << std::boolalpha
              << std::is_pointer_v<ArrayIterator> << '\n';
}
