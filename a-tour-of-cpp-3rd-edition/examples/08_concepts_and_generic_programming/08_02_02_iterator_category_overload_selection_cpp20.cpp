// 对应《A Tour of C++》第三版 §8.2.2，书第 106 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：基于概念的重载。
#include <cassert>
import std;

template<std::forward_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    if (distance < 0) throw std::invalid_argument{"negative forward distance"};
    while (distance > 0) { ++position; --distance; }
    std::cout << "forward\n";
}

template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    // 该标准概念包含 forward_iterator 的要求，重载更受约束。
    position += distance;
    std::cout << "random access\n";
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{4, 5, 6};
    auto vector_position = vector.begin();
    auto list_position = list.begin();
    advance_position(vector_position, 2);
    advance_position(list_position, 1);
    assert(*vector_position == 3 && *list_position == 5);
    std::cout << *vector_position << ' ' << *list_position << '\n';
}
