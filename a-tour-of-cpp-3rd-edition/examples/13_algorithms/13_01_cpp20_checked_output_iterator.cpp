// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.1，原书第 173—175 页。
#include <cassert>
import std;

template<class C>
class CheckedIter {
public:
    using value_type = typename C::value_type;
    using difference_type = std::ptrdiff_t;
    using iterator_concept = std::forward_iterator_tag;
    using iterator_category = std::forward_iterator_tag;
    CheckedIter() = default;
    explicit CheckedIter(C& container) : container_{&container}, position_{container.begin()} {}
    value_type& operator*() const { check(); return *position_; }
    CheckedIter& operator++() { check(); ++position_; return *this; }
    CheckedIter operator++(int) { auto old = *this; ++*this; return old; }
    friend bool operator==(const CheckedIter& left, const CheckedIter& right)
    {
        if (left.container_ != right.container_) return false;
        return !left.container_ || left.position_ == right.position_;
    }
private:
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
    std::vector<int> target(2);
    bool caught = false;
    try {
        std::ranges::copy(source, CheckedIter{target});
    } catch (const std::out_of_range&) {
        caught = true;
        std::cout << "checked output exhausted\n";
    }
    // 错误在第三次写入前报告；前两次写入仍然生效。
    assert(caught && target[0] == 1 && target[1] == 2);
    std::cout << target[0] << ' ' << target[1] << '\n';
}
