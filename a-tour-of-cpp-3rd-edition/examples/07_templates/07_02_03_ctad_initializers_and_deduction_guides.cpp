/*
文件：examples/07_templates/07_02_03_ctad_initializers_and_deduction_guides.cpp
示例：类模板实参推导与初始化列表的优先级
作用：推导 pair 和 Vector 类型，比较按大小、范围、字符串与迭代器列表构造的结果。
知识点：
  - C++17 起，可以从构造实参确定类模板类型，例如 pair{1,5.2} 得到 pair<int,double>。
  - 推导指引从迭代器的值类型取出元素类型，再确定要创建哪种 Vector。
  - 花括号优先考虑 initializer_list，可能把迭代器本身当作元素。
  - 字符串字面量与 string 对象推导出不同元素类型。
背景与标准：
  对应《A Tour of C++》第三版 §7.2.3，书第 91 页起。
  最低标准：C++23（标准库模块）；不使用模块导入时，可运行版本的最低标准为 C++17；主题：模板实参推导。
*/

#include <cassert>

import std;

template<typename T>
class Vector {
public:
    // size 只告诉编译器要几个元素，没有告诉它元素是什么类型，所以要明确写 Vector<int>。
    explicit Vector(std::size_t size) : values_(size) {}
    Vector(std::initializer_list<T> values) : values_(values) {}
    // 从 first 读取到 last 之前；这段区间必须有效，读出的元素必须能创建 T 对象。
    template<typename Iter>
    Vector(Iter first, Iter last) : values_(first, last) {}

    std::size_t size() const { return values_.size(); }
    auto begin() { return values_.begin(); }
    auto end() { return values_.end(); }

private:
    std::vector<T> values_;
};

// 构造参数只给出迭代器，无法直接确定 T；这个推导指引从迭代器的 value_type 取出元素类型。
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

    // 字面量在这里推导为 const char* 元素；带 s 后缀的表达式才得到拥有字符的 string。
    Vector literal_words{"Hello", "World"};
    Vector words{"Hello"s, "World"s};
    Vector<std::string> mixed{"Hello"s, "World"};

    static_assert(std::is_same_v<decltype(literal_words), Vector<const char*>>);
    static_assert(std::is_same_v<decltype(words), Vector<std::string>>);

    // 圆括号选取范围构造，由指引推导出 int；区间右端不包含在结果中。
    Vector range(values.begin(), values.begin() + 2);

    // 花括号优先选 initializer_list，所以这里存的是两个迭代器，而不是它们之间的两个整数。
    Vector iterator_values{values.begin(), values.begin() + 2};

    static_assert(std::is_same_v<decltype(iterator_values), Vector<std::vector<int>::iterator>>);
    assert(range.size() == 2 && iterator_values.size() == 2);
    assert(copied.size() == 5 && owned->size() == 3 && sized.size() == 1);

    std::cout << "pair=" << pair.first << ',' << pair.second << '\n';
    std::cout << "range=" << range.size() << " iterator elements=" << iterator_values.size() << '\n';
    std::cout << "literal=const char* strings=" << words.size() << " mixed=" << mixed.size() << '\n';
}
