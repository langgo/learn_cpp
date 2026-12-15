/*
文件：examples/07_templates/07_02_vector_interfaces_and_empty_ranges.cpp
示例：参数化数组、边界检查与 ADL 范围接口
作用：创建多种元素类型的 Vector，遍历字符串，验证空范围、负长度及越界拒绝。
知识点：
  - 同一个 Vector 模板可以创建字符数组、字符串数组和链表数组。
  - 默认初始化的标量元素必须先赋值再读取。
  - const 下标只读元素，自由 begin/end 给范围 for 提供起止位置。
  - 自己负责删除裸数组时，要禁止错误的浅拷贝；没有元素时，让首尾位置相同。
背景与标准：
  对应《A Tour of C++》第三版 §7.2，书第 88 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：参数化类型。
*/

#include <cassert>

import std;

// Vector 销毁数组元素并释放数组存储；这里禁止复制，也不会自动生成移动操作。
// 如果元素是裸指针，不会自动删除它所指的对象。
template<typename T>
class Vector {
public:
    // size 是元素个数，不能为负，否则抛 length_error；int 等标量元素创建后还没有初值，必须先赋值再读取。
    explicit Vector(int size);

    // delete[] 对应数组 new，并逐个析构 string 或 list 等类类型元素。
    ~Vector() { delete[] elem_; }

    // 原书省略拷贝、移动操作；删除复制并抑制隐式移动，避免浅拷贝重复释放。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    // 两个下标重载都在 index 不属于 [0,size_) 时抛 out_of_range。
    T& operator[](int index)
    {
        if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
        return elem_[index];
    }

    const T& operator[](int index) const;
    int size() const { return size_; }
    // data 只返回数组地址，不让调用者负责删除；Vector 销毁后，这个地址不能再用。
    T* data() { return elem_; }
    const T* data() const { return elem_; }

private:
    T* elem_;
    int size_;
};

// 在类外定义成员时仍需模板参数列表，并用 Vector<T> 指明所属实例。
template<typename T>
Vector<T>::Vector(int size)
{
    if (size < 0) throw std::length_error{"Vector constructor: negative size"};

    // 保留原书不带 {} 的 new T[size]：类类型默认构造，标量不清零。
    elem_ = new T[size];
    size_ = size;
}

template<typename T>
const T& Vector<T>::operator[](int index) const
{
    if (index < 0 || size_ <= index) throw std::out_of_range{"Vector::operator[]"};
    return elem_[index];
}

// 范围 for 能根据 Vector 类型找到这些自由函数，这叫参数相关查找（ADL）；不一定要有成员 begin/end。
template<typename T>
T* begin(Vector<T>& values) { return values.data(); }

template<typename T>
T* end(Vector<T>& values) { return values.data() + values.size(); }

template<typename T>
const T* begin(const Vector<T>& values) { return values.data(); }

template<typename T>
const T* end(const Vector<T>& values) { return values.data() + values.size(); }

int main()
{
    Vector<char> chars(200);
    Vector<std::string> words(17);
    Vector<std::list<int>> lists(45);
    chars[0] = 'C';
    words[0] = "generic";
    words[1] = "vector";
    lists[0].push_back(7);
    const auto& read_only = words;

    // 展示赋过值的两项；所有 17 项均可按范围 for 遍历。
    std::cout << read_only[0] << '\n' << read_only[1] << '\n';

    int visited = 0;
    for (const auto& word : read_only) { static_cast<void>(word); ++visited; }

    assert(visited == 17 && chars.size() == 200 && lists.size() == 45);

    // 零长度 new[] 仍可形成合法数组指针；空范围只比较首尾，不解引用元素。
    Vector<int> empty(0);

    assert(begin(empty) == end(empty));

    bool negative_rejected = false;
    try { Vector<int> bad(-1); }
    catch (const std::length_error&) { negative_rejected = true; }
    bool bounds_rejected = false;
    try { static_cast<void>(words[words.size()]); }
    catch (const std::out_of_range&) { bounds_rejected = true; }

    assert(negative_rejected && bounds_rejected && chars[0] == 'C');

    std::cout << "nested=" << lists[0].front() << " empty=" << empty.size() << '\n';
    std::cout << "negative/bounds rejected\n";

    // 此模板直接分配 bool 数组，因此它与标准 vector<bool> 的专门存储实现不同。
    Vector<bool> bits(1);
    bits[0] = true;
    const auto& read_only_bits = bits;

    // 裸 bool 数组返回真正的 bool 引用，没有标准 vector<bool> 的代理。
    const bool bit = read_only_bits[0];

    assert(bit);

    std::cout << std::boolalpha << "bit=" << bit << '\n';
}
