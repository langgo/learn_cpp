// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.5，原书第 181—183 页。
#include <cassert>
import std;

int main()
{
    std::vector<int> values{0, 1, 2, 3, 4, 5};
    std::ranges::for_each(values, [](int& value) { value *= value; });
    std::for_each(values.begin(), values.begin() + 3, [](int& value) {
        value = static_cast<int>(std::sqrt(static_cast<double>(value)));
    });
    assert(values.size() == 6);
    for (std::size_t index = 0; index < values.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << values[index];
    std::cout << '\n';
    const std::vector<int> input{1, 2, 2, 3, 4};
    assert(std::ranges::count(input, 2) == 2);
    assert(std::ranges::count_if(input, [](int value) { return value % 2 == 0; }) == 3);
    auto replaced = input;
    std::ranges::replace(replaced, 2, 20);
    std::ranges::replace_if(replaced, [](int value) { return value > 10; }, 2);
    assert(replaced == input);
    std::vector<int> even;
    std::ranges::copy_if(input, std::back_inserter(even), [](int value) { return value % 2 == 0; });
    std::vector<int> merged;
    const std::vector<int> more{0, 2, 5};
    std::ranges::merge(input, more, std::back_inserter(merged));
    const auto equal = std::ranges::equal_range(merged, 2);
    assert(std::ranges::distance(equal) == 3 && even.size() == 3);
    // 预先构造足够的输出元素；算法 move 不删除源容器中的元素。
    std::vector<std::string> source{"red", "blue"}, target(source.size());
    std::ranges::move(source, target.begin());
    assert(source.size() == 2 && target[0] == "red" && target[1] == "blue");
    auto descending = merged;
    std::ranges::sort(descending, std::greater<>{});
    assert(std::ranges::is_sorted(descending, std::greater<>{}));
    std::cout << "even count=" << even.size() << " equal twos=" << std::ranges::distance(equal) << '\n';
    std::cout << "sum=" << std::accumulate(input.begin(), input.end(), 0) << '\n';
}
