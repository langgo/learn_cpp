// 对应《A Tour of C++》第三版 §7.2.1，书第 89 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：受约束的模板实参。
#include <cassert>
import std;

// 按大小构造容器并支持拷贝，需要满足这两组操作要求。
template<typename T>
concept Element = std::copyable<T> && std::default_initializable<T>;

template<Element T>
struct CopyVector {
    explicit CopyVector(std::size_t size) : values(size) {}
    std::vector<T> values;
};

int main()
{
    static_assert(Element<int>);
    static_assert(!Element<std::thread>);
    CopyVector<int> first(2);
    first.values[0] = 9;
    auto second = first;
    second.values[0] = 3;
    assert(first.values[0] == 9 && second.values[0] == 3);
    std::cout << "copy independent: " << first.values[0] << ' ' << second.values[0] << '\n';
    std::cout << "thread rejected by Element\n";
}
