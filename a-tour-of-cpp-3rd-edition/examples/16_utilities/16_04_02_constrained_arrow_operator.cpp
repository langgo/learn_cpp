/*
文件：examples/16_utilities/16_04_02_constrained_arrow_operator.cpp
示例：让类对象可以用箭头访问，整数只用解引用访问
作用：为整数和记录分别构造独占所有权的包装，编译期检查只有记录包装提供箭头，再核对两种访问结果。
知识点：
  - requires 决定这个成员函数能不能用于当前类型。
  - is_class 不把 union 算进去，concept Class 另外加上 is_union 来支持联合类型。
  - unique_ptr 负责删除对象；包装的 * 和 -> 只用来访问对象。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.4.2（Conditional Properties）；书页 220。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

template<typename T>
concept Class = std::is_class_v<T> || std::is_union_v<T>;

// 接过 unique_ptr 删除对象的责任；可以保存空指针，但用 * 解引用或访问成员前必须有对象。
// 返回的地址和引用都直接取自原对象；原对象被删除后，就不能继续访问。
template<typename T>
class SmartPointer {
public:
    explicit SmartPointer(std::unique_ptr<T> value) : value_{std::move(value)} {}

    T& operator*() const { return *value_; }

    // 只有类或联合类型能调用；返回原对象的地址，不会交出删除责任，也不检查是不是空指针。
    T* operator->() const requires Class<T> { return value_.get(); }

private:
    std::unique_ptr<T> value_;
};

// requires 只在编译时检查能不能这样调用，不会真的创建一个 T 来运行。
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
