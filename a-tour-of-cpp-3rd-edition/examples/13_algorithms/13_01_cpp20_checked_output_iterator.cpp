/*
文件：examples/13_algorithms/13_01_cpp20_checked_output_iterator.cpp
示例：输出迭代器耗尽时报告部分写入
作用：把 1、2、3 复制到只有两个元素的目标。写第三项前报告越界，并观察前两项已经写成 1、2。
知识点：
  - 普通 copy 只接收输出起点，不知道目标有几个可写元素。
  - CheckedIter 在通过 * 访问当前位置或 ++ 前进之前检查是否已经到末尾。
  - 报错不会撤销已写入的值，也不能检查外部修改造成的迭代器失效。
  - concept 检查操作能否编译，不能替代使用时的有效位置检查。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.1，原书第 173—175 页。
*/

#include <cassert>

import std;

// 使用 C 的现有元素，不负责释放它们。迭代器要能重复向前遍历，并返回 value_type&。
// 使用期间 C 必须还在，保存的迭代器也必须仍有效。
// 这里只检查有没有容器、是否到末尾；外部修改使旧迭代器失效时，本类无法检测。
template<class C>
class CheckedIter {
public:
    using value_type = typename C::value_type;
    using difference_type = std::ptrdiff_t;
    using iterator_concept = std::forward_iterator_tag;
    using iterator_category = std::forward_iterator_tag;

    CheckedIter() = default;
    explicit CheckedIter(C& container) : container_{&container}, position_{container.begin()} {}

    // 没有关联容器或已经到 end 时，执行 * 或 ++ 都会抛出 out_of_range。
    value_type& operator*() const { check(); return *position_; }
    CheckedIter& operator++() { check(); ++position_; return *this; }
    CheckedIter operator++(int) { auto old = *this; ++*this; return old; }

    friend bool operator==(const CheckedIter& left, const CheckedIter& right)
    {
        if (left.container_ != right.container_) return false;
        return !left.container_ || left.position_ == right.position_;
    }

private:
    // 保存的位置必须仍有效；没有容器或已到末尾时，抛出 out_of_range。
    void check() const
    {
        if (!container_ || position_ == container_->end())
            throw std::out_of_range{"checked iterator exhausted"};
    }

    C* container_{};
    typename C::iterator position_{};
};

static_assert(std::forward_iterator<CheckedIter<std::vector<int>>>);
static_assert(std::output_iterator<CheckedIter<std::vector<int>>, int>);

int main()
{
    const std::vector<int> source{1, 2, 3};

    // target(2) 创建了两个可写整数；仅 reserve(2) 只是准备空间，没有可写元素。
    std::vector<int> target(2);
    bool caught = false;
    try {
        std::ranges::copy(source, CheckedIter{target});
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "checked output exhausted\n";
    }

    // 第三项没有写入；发生异常也不会把前两项恢复成原值。
    assert(caught && target[0] == 1 && target[1] == 2);

    std::cout << target[0] << ' ' << target[1] << '\n';
}
