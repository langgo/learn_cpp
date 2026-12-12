// 对应《A Tour of C++》§5.2，原书第 59—62 页。
// 来源说明：存储对照：标准 vector/array 替代原书裸数组及自由 begin/end，原片段与数据见文档。
// 学习重点：类型参数、值参数、资源管理与范围接口。
// 最低标准：C++11。用标准容器管理资源，保留原文的类型参数与边界检查。
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

// 类模板只把元素类型参数化；T 仍须满足实际调用的构造、访问等操作要求。
template<typename T>
class Vector {
public:
    // value_type 对外公开元素类型；typename 指明依赖 T 的 iterator 名称表示类型。
    using value_type = T;
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    explicit Vector(int size);
    // 返回引用允许修改原元素；先拒绝负索引，再由 at 拒绝达到或超过大小的索引。
    T& operator[](int index) { return elements_.at(checked_index(index)); }
    // const 重载只提供只读元素引用；不会通过容器的 const 接口返回可写 T&。
    const T& operator[](int index) const
    {
        return elements_.at(checked_index(index));
    }
    std::size_t size() const { return elements_.size(); }
    // 首迭代器与尾后迭代器构成范围，尾后位置不可解引用；const 容器选用 const_iterator。
    iterator begin() { return elements_.begin(); }
    iterator end() { return elements_.end(); }
    const_iterator begin() const { return elements_.begin(); }
    const_iterator end() const { return elements_.end(); }

private:
    static std::size_t checked_size(int size)
    {
        // 必须先检查负数，避免转换为无符号 size_t 后，申请数量变得很大。
        if (size < 0) throw std::length_error{"negative size"};
        return static_cast<std::size_t>(size);
    }
    static std::size_t checked_index(int index)
    {
        // 负索引属于错误输入；显式类型转换本身不会替程序完成范围检查。
        if (index < 0) throw std::out_of_range{"negative index"};
        return static_cast<std::size_t>(index);
    }
    // 标准容器拥有存储，无需手写 delete[] 来析构，也无需手写深拷贝。
    // 此教学包装器的 T& 接口覆盖普通元素类型，不适配 vector<bool> 的代理引用。
    std::vector<T> elements_;
};

// 类外定义仍需模板参数前缀与 Vector<T>；构造 size 个元素，要求 T 可按该方式构造。
template<typename T>
Vector<T>::Vector(int size) : elements_(checked_size(size)) {}

// T 是类型参数，N 是值参数且必须为常量表达式；不同 N 得到不同 Buffer 类型。
template<typename T, std::size_t N>
struct Buffer {
    using value_type = T;
    // array 把元素内嵌在对象中，固定大小存储自身无需动态分配；元素类型仍可能自行分配资源。
    std::array<T, N> elements{};
    // constexpr 允许在常量表达式中查询固定大小；它不表示所有调用只能发生在编译期。
    constexpr std::size_t size() const { return N; }
};

// 全局缓冲区具有静态存储期；main 内的 local_buffer 具有自动存储期。
Buffer<char, 1024> global_buffer;

int main()
{
    Vector<char> letters{200};
    Vector<std::string> words{2};
    // 模板可以嵌套，元素本身又是容器；C++11 允许用相邻的 >> 结束模板实参。
    Vector<std::list<int>> lists{1};
    words[0] = "type";
    words[1] = "value";
    lists[0] = {1, 2, 3};
    for (const auto& word : words) std::cout << word << '\n';
    std::cout << "sizes=" << letters.size() << ',' << lists[0].size() << '\n';

    // 该引用只访问 words，不复制容器；view[0] 会选择 const 下标重载。
    const Vector<std::string>& view = words;
    assert(view[0] == "type");
    Vector<std::string> empty{0};
    // 空范围的正确性质是 begin 等于 end，不要求迭代器的内部表示为空指针。
    assert(empty.begin() == empty.end());
    // 通过受控错误输入演示异常报告；越界访问由检查拒绝，没有执行无效元素访问。
    try { Vector<int> invalid{-1}; }
    catch (const std::length_error&) { std::cout << "negative size rejected\n"; }
    try { static_cast<void>(view[2]); }
    catch (const std::out_of_range&) { std::cout << "bad index rejected\n"; }

    Buffer<int, 10> local_buffer;
    // 断言在编译期验证模板值参数决定的大小，与观察某次运行结果不同。
    static_assert(Buffer<int, 10>{}.size() == 10, "fixed extent");
    std::cout << "buffers=" << global_buffer.size() << ',' << local_buffer.size() << '\n';
}
