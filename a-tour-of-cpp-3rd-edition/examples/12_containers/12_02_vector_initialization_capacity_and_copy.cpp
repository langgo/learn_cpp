// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.2，原书第 158—160 页。
#include <cassert>
import std;

int main()
{
    std::vector<int> values{1, 2, 3, 4};
    const std::vector<std::string> empty;
    const std::vector<const int*> pointers(23);
    const std::vector<double> filled(32, 9.9);
    const std::vector<int> sizes(4, 2);
    const std::vector<int> elements{4, 2};
    assert(empty.empty() && pointers[0] == nullptr && filled.size() == 32);
    std::cout << "parentheses=" << sizes.size() << " braces=" << elements.size() << '\n';

    // reserve 只预留存储空间；应在取得元素地址之前调用。
    values.reserve(16);
    int* first = &values.front();
    const auto old_size = values.size();
    values.push_back(5);
    assert(values.size() == old_size + 1 && first == &values.front());
    std::cout << "address retained=" << std::boolalpha << (first == &values.front()) << '\n';
    values.resize(7);
    assert(values[5] == 0 && values[6] == 0);

    // 复制得到独立的元素；修改副本不会修改原元素。
    auto copy = values;
    copy[0] = 99;
    assert(values[0] == 1);
    std::istringstream input{"8 9 stop 10"};
    for (int value; input >> value;)
        values.push_back(value);
    for (std::size_t index = 0; index < values.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << values[index];
    std::cout << '\n';
}
