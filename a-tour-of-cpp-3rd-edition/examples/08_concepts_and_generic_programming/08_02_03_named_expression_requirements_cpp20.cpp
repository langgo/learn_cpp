// 对应《A Tour of C++》第三版 §8.2.3，书第 106 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：有效代码。
#include <cassert>
import std;

template<typename Iter>
concept IndexAndAdd = requires(Iter position, int distance) {
    position[distance];
    position + distance;
};

template<typename Iter>
concept Offsettable = IndexAndAdd<Iter> && requires(Iter& position, int distance) {
    { position += distance } -> std::same_as<Iter&>;
    { position + distance } -> std::same_as<Iter>;
};

struct IncompleteOffset {
    int operator[](int) const { return 0; }
    IncompleteOffset operator+(int) const { return {}; }
    // 故意省略 +=；虽能通过不完整检查，但无法实例化前进函数体。
};

template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    position += distance;
}

int main()
{
    static_assert(IndexAndAdd<IncompleteOffset>);
    static_assert(!Offsettable<IncompleteOffset>);
    static_assert(Offsettable<int*>);
    int values[]{4, 5, 6};
    int* position = values;
    advance_position(position, 2);
    assert(*position == 6);
    std::cout << "weak=true complete=false\n";
    std::cout << "advanced=" << *position << '\n';
}
