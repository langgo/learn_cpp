/*
文件：examples/16_utilities/16_04_03_type_generators_and_sfinae_member_template.cpp
示例：去掉类型中的引用和 const，并用旧式模板条件限制箭头访问
作用：去掉整数引用和 const，计算公共类型与枚举底层类型，并用成员模板只为记录包装提供箭头访问。
知识点：
  - 先用 remove_reference 去掉引用，再用 remove_const 去掉最外层的 const。
  - add_lvalue_reference 给 int&& 加上左值引用后，结果为 int&；这遵守引用折叠规则。
  - enable_if 让不满足条件的成员模板在检查时被去掉，不会让整个类失效。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.4.3（Type Generators）；书页 221。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

enum class State : unsigned { ready = 3 };

// 负责删除 unique_ptr 持有的对象；空指针可以保存，但读取对象或成员前必须非空。
// 普通类类型可以用 ->，整数等类型仍可以用 * 读取。
template<typename T>
class LegacyPointer {
public:
    explicit LegacyPointer(std::unique_ptr<T> value) : value_{std::move(value)} {}

    T& operator*() const { return *value_; }

    // U 要和 T 相同，并且是普通类类型；返回地址只用于访问，不交出删除责任。
    // 编译器检查类模板时不会因这个条件报错；检查箭头成员模板时再代入 U，条件不满足就去掉这个成员。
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

    // 先把 const int& 的引用去掉，得到 const int，再去掉 const 得到 int；直接给引用加减 const 不改变所引用对象的类型。
    using Plain = std::remove_const_t<Value>;
    using Common = std::common_type_t<int, double>;
    using Underlying = std::underlying_type_t<State>;

    static_assert(std::is_same_v<Plain, int> && std::is_same_v<Common, double>);

    // 把左值引用和右值引用合并时，结果仍是左值引用；这里的 int&& 加上左值引用后得到 int&。
    static_assert(std::is_same_v<std::add_lvalue_reference_t<int&&>, int&>);

    // 整数包装仍能创建；条件不满足只去掉 ->，不会阻止使用 *。
    LegacyPointer<int> scalar{std::make_unique<int>(2)};
    LegacyPointer<Record> object{std::make_unique<Record>()};

    assert(*scalar == 2 && object->value == 9);

    std::cout << "scalar=" << *scalar << " member=" << object->value
              << " enum=" << static_cast<Underlying>(State::ready) << '\n';
}
