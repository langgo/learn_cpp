/*
文件：examples/02_user_defined_types/02_05_tagged_union_and_variant_access.cpp
示例：带标签联合体与 variant 活动类型访问
作用：分别保存整数和 Node 指针，比较手写标签与 variant 的类型检查，再故意读取错误类型。
知识点：
  - union 的成员使用同一块内存，本例只读取当前正在保存的那个成员。
  - TaggedValue 把标签和数据放在一起，先查标签再决定能读取哪个成员。
  - variant 自己记录当前类型；get 取错类型会抛出异常，get_if 会返回空指针。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.5，原书第 27–28 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。
*/

#include <cassert>

import std;

struct Node { int value; };

enum class Type { ptr, num };

union Value { Node* pointer; int number; };

// 类让标签始终对应当前保存的成员；保存 Node 指针时不负责删除 Node。
class TaggedValue {
public:
    // 传整数就设置 num 标签并保存整数，传指针就设置 ptr 标签并保存指针。
    explicit TaggedValue(int number) : tag_{Type::num}, value_{} { value_.number = number; }
    // 允许保存空指针；用非空指针访问 Node 时，那个 Node 必须还在。
    explicit TaggedValue(Node* pointer) : tag_{Type::ptr}, value_{} { value_.pointer = pointer; }

    // 只有当前保存整数时才能读取 number，否则抛出 logic_error。
    int number() const
    {
        if (tag_ != Type::num) { throw std::logic_error{"not a number"}; }
        return value_.number;
    }

    // 返回原来保存的 Node 指针，不接管 Node；当前不是指针时抛出 logic_error。
    Node* pointer() const
    {
        if (tag_ != Type::ptr) { throw std::logic_error{"not a pointer"}; }
        return value_.pointer;
    }

private:
    // 这个标签记录 value_ 当前保存的是整数还是指针，必须与数据保持一致。
    Type tag_;
    Value value_;
};

struct Entry {
    std::string name;
    std::variant<Node*, int> value;
};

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

    // 赋值把 variant 从整数换成 Node 指针；它不删除 node，后续访问要求 node 还在。
    entry.value = &node;

    // get_if 返回保存着 Node* 的位置，所以 observed 是指向指针的指针。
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
