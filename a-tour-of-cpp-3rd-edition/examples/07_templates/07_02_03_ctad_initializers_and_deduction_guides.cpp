// 对应《A Tour of C++》第三版 §7.2.3，书第 91 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：模板实参推导。
#include <cassert>
import std;

template<typename T>
class Vector {
public:
    explicit Vector(std::size_t size) : values_(size) {}
    Vector(std::initializer_list<T> values) : values_(values) {}
    template<typename Iter>
    Vector(Iter first, Iter last) : values_(first, last) {}
    std::size_t size() const { return values_.size(); }
    auto begin() { return values_.begin(); }
    auto end() { return values_.end(); }
private:
    std::vector<T> values_;
};

// 迭代器构造参数不能直接推导出 T，由推导指引补充信息。
template<typename Iter>
Vector(Iter, Iter) -> Vector<typename std::iterator_traits<Iter>::value_type>;

int main()
{
    using namespace std::string_literals;
    std::pair pair{1, 5.2};
    static_assert(std::is_same_v<decltype(pair), std::pair<int, double>>);
    Vector values{1, 2, 3, 4, 5};
    Vector copied = values;
    auto owned = std::unique_ptr<Vector<int>>{new Vector{1, 2, 3}};
    Vector<int> sized(1);
    Vector literal_words{"Hello", "World"};
    Vector words{"Hello"s, "World"s};
    Vector<std::string> mixed{"Hello"s, "World"};
    static_assert(std::is_same_v<decltype(literal_words), Vector<const char*>>);
    static_assert(std::is_same_v<decltype(words), Vector<std::string>>);
    Vector range(values.begin(), values.begin() + 2);
    Vector iterator_values{values.begin(), values.begin() + 2};
    static_assert(std::is_same_v<decltype(iterator_values), Vector<std::vector<int>::iterator>>);
    assert(range.size() == 2 && iterator_values.size() == 2);
    assert(copied.size() == 5 && owned->size() == 3 && sized.size() == 1);
    std::cout << "pair=" << pair.first << ',' << pair.second << '\n';
    std::cout << "range=" << range.size() << " iterator elements=" << iterator_values.size() << '\n';
    std::cout << "literal=const char* strings=" << words.size() << " mixed=" << mixed.size() << '\n';
}
