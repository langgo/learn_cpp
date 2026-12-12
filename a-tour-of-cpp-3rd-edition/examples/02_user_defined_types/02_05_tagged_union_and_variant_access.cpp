// 对应《A Tour of C++》第 3 版 §2.5，原书第 27–28 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

struct Node { int value; };
enum class Type { ptr, num };
union Value { Node* pointer; int number; };

class TaggedValue {
public:
    explicit TaggedValue(int number) : tag_{Type::num}, value_{} { value_.number = number; }
    explicit TaggedValue(Node* pointer) : tag_{Type::ptr}, value_{} { value_.pointer = pointer; }
    int number() const
    {
        if (tag_ != Type::num) { throw std::logic_error{"not a number"}; }
        return value_.number;
    }
    Node* pointer() const
    {
        if (tag_ != Type::ptr) { throw std::logic_error{"not a pointer"}; }
        return value_.pointer;
    }
private:
    // 标签与活动成员共同封装；用户不能分别改写它们。
    Type tag_;
    Value value_;
};

struct Entry { std::string name; std::variant<Node*, int> value; };

int main()
{
    static_assert(sizeof(Value) >= sizeof(Node*) && sizeof(Value) >= sizeof(int),
                  "union accommodates each member");
    Node node{7};
    const TaggedValue number{42};
    const TaggedValue pointer{&node};
    assert(number.number() == 42 && pointer.pointer() == &node);
    std::cout << "tagged = " << number.number() << ',' << pointer.pointer()->value << '\n';
    Entry entry{"answer", 42};
    if (std::holds_alternative<int>(entry.value)) {
        std::cout << entry.name << " = " << std::get<int>(entry.value) << '\n';
    }
    // variant 切换并管理活动成员；其中的指针借用 node，要求 node 仍然存活。
    entry.value = &node;
    const auto observed = std::get_if<Node*>(&entry.value);
    assert(observed != nullptr && *observed == &node);
    std::cout << "variant node = " << (*observed)->value << '\n';
    try {
        const int wrong{std::get<int>(entry.value)};
        std::cout << wrong << '\n';
        return 1;
    } catch (const std::bad_variant_access&) {
        std::cout << "wrong alternative rejected\n";
    }
    std::cout << "union bytes = " << sizeof(Value) << '\n';
}
