// 对应《A Tour of C++》第 3 版 §16.4.2（Conditional Properties）；书页 220。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
template<typename T>
concept Class = std::is_class_v<T> || std::is_union_v<T>;
template<typename T>
class SmartPointer {
public:
    explicit SmartPointer(std::unique_ptr<T> value) : value_{std::move(value)} {}
    T& operator*() const { return *value_; }
    T* operator->() const requires Class<T> { return value_.get(); }
private:
    std::unique_ptr<T> value_; // 唯一所有权由标准智能指针实现。
};
template<typename T>
concept HasArrow = requires(T value) { value.operator->(); };
struct Record { int value = 7; };
int main()
{
    SmartPointer<int> scalar{std::make_unique<int>(3)};
    SmartPointer<Record> object{std::make_unique<Record>()};
    static_assert(!HasArrow<SmartPointer<int>> && HasArrow<SmartPointer<Record>>);
    assert(*scalar == 3 && object->value == 7);
    std::cout << "dereference=" << *scalar << " arrow=" << object->value << '\n';
}
