// 对应《A Tour of C++》第 3 版 §16.4.3（Type Generators）；书页 221。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
enum class State : unsigned { ready = 3 };
template<typename T>
class LegacyPointer {
public:
    explicit LegacyPointer(std::unique_ptr<T> value) : value_{std::move(value)} {}
    T& operator*() const { return *value_; }
    // U 使替换延迟到成员模板；false 不会使整个类实例化失败。
    template<typename U = T>
    std::enable_if_t<std::is_same_v<U, T> && std::is_class_v<U>, U*> operator->() const
    { return value_.get(); }
private:
    std::unique_ptr<T> value_;
};
struct Record { int value = 9; };
int main()
{
    using Value = std::remove_reference_t<const int&>;
    using Plain = std::remove_const_t<Value>;
    using Common = std::common_type_t<int, double>;
    using Underlying = std::underlying_type_t<State>;
    static_assert(std::is_same_v<Plain, int> && std::is_same_v<Common, double>);
    static_assert(std::is_same_v<std::add_lvalue_reference_t<int&&>, int&>);
    LegacyPointer<int> scalar{std::make_unique<int>(2)};
    LegacyPointer<Record> object{std::make_unique<Record>()};
    assert(*scalar == 2 && object->value == 9);
    std::cout << "scalar=" << *scalar << " member=" << object->value
              << " enum=" << static_cast<Underlying>(State::ready) << '\n';
}
