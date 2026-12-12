// 最低标准：C++11
// 对应《A Tour of C++》§10.3，原书第 111—112 页。
// 共同迭代操作与不同类别的能力；不依赖迭代器内部布局。
#include <cassert>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <type_traits>
#include <vector>

// 这里只用读取、比较和前进能力，指针和不同容器迭代器均可参与。
// 原书的 Iterator concept 是语义要求，不是 C++20 的 concept 声明。
template<typename Iterator>
void print_sequence(Iterator first, Iterator last)
{
    // first/last 按值复制的是位置，不是元素；二者必须表示同一有效半开范围。
    for (; first != last; ++first)
        std::cout << *first;
    std::cout << '\n';
}

int main()
{
    // vector 迭代器可能用指针或带检查的包装实现；代码不依赖具体表示。
    const std::vector<char> vector{'P', 'i', 'e', 't', 'H', 'e', 'i', 'n'};
    const std::list<char> list{'P', 'i', 'e', 't'};
    const char array[]{'P', 'i', 'e', 't'};
    // cbegin/cend 提供只读迭代器；统一的迭代接口不意味着各类别能力相同。
    print_sequence(vector.cbegin(), vector.cend());
    print_sequence(list.cbegin(), list.cend());
    // 原生数组也能形成指针范围；end 位于最后一个元素之后，不参与读取。
    print_sequence(std::begin(array), std::end(array));
    // iterator_traits 在编译期查询类别；随机访问能力包括偏移与距离，不是在测量速度。
    static_assert(std::is_same<
        std::iterator_traits<std::vector<char>::iterator>::iterator_category,
        std::random_access_iterator_tag>::value, "vector supports random access");
    // list 非空且提供双向迭代器，才可以从 end 后退一次到最后元素。
    // 通用 sort 要求随机访问；list 排序应使用其成员 sort。
    auto last = list.end();
    --last; // list 的双向迭代器可以后退，不能做 last + 1。
    assert(*last == 't');
    // 偏移下标只适用于随机访问且位置合法；索引 2 对原图八个元素有效。
    std::cout << "vector offset: " << vector.cbegin()[2]
              << ", list last: " << *last << '\n';
}
