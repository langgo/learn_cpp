// 对应《A Tour of C++》§2.4，原书第 19 页。
// 来源说明：封装补充：原书先演示普通 Entry 再改为 union；本代码完整实现其封装建议。
// 教学重点：把联合体与类型标签封装在类中，避免读错活动成员。

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

// 类同时隐藏标签与联合体，构造和访问都由同一接口维护二者的一致性。
class Entry {
public:
    // 文本构造借用字符序列；复制 name 保存条目名字，不复制 text 指向的文字。
    Entry(const std::string& name, const char* text)
        : name_{name}, type_{Type::text}, value_{}
    {
        if (text == nullptr) {
            throw std::invalid_argument{"null text"};
        }
        // 空列表先初始化联合体首成员；这里保存文本地址，标签保持 Type::text。
        value_.text = text;
    }

    Entry(const std::string& name, int number)
        : name_{name}, type_{Type::number}, value_{}
    {
        // 给平凡的 number 成员赋值激活该成员；之后只按 Type::number 解释这份共享存储。
        value_.number = number;
    }

    void print() const
    {
        std::cout << name_ << " = ";
        // 根据标签读取活动成员，不能把同一存储中的文本指针直接当整数读。
        switch (type_) {
        case Type::text:
            std::cout << value_.text;
            break;
        case Type::number:
            std::cout << value_.number;
            break;
        }
        std::cout << '\n';
    }

    int number() const
    {
        // 先检查类型标签；错误访问抛出异常，尚未读取非活动成员。
        if (type_ != Type::number) {
            throw std::logic_error{"entry does not hold a number"};
        }
        return value_.number;
    }

private:
    enum class Type { text, number };
    // 两个成员共享存储，一次只保存其中一种值；实际大小还受对齐要求影响。
    union Value {
        const char* text;
        int number;
    };

    std::string name_;
    // 联合体本身不自动记录活动类型，type_ 是类维护的显式标签。
    Type type_;
    Value value_;
};

int main()
{
    // 文本指向字符串字面量，生命周期覆盖整个程序。
    const Entry text{"language", "C++"};
    // 整数实参选择数值构造重载；两种构造方式都用于创建条目。
    const Entry number{"year", 2011};
    text.print();
    number.print();
    // 核对正确标签允许读取对应值；下面另外核对不匹配标签的访问被拒绝。
    assert(number.number() == 2011);
    try {
        // 显式丢弃结果不绕过成员函数检查；预期在读取前抛出 logic_error。
        static_cast<void>(text.number());
        return 1;
    } catch (const std::logic_error&) {
        std::cout << "wrong member access rejected\n";
    }
}
