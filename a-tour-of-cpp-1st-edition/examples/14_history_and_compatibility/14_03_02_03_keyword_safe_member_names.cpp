// 对应《A Tour of C++》§14.3.2.3（C++ Keywords）；原书第 165 页。
// 迁移 C 标识符时避开 C++ 关键字，并用类封装值与读取接口。

#include <cassert>
#include <iostream>
#include <memory>
#include <string>

// class 在 C++ 中是关键字，不能作为变量名；class_name 只是普通标识符，不发生冲突。
class Record {
public:
    // 参数用 new_value 避开 new 关键字；初始化按成员声明顺序进行。
    Record(std::string class_name, int new_value)
        : class_name_{class_name}, value_{new_value} {}
    // 返回成员的只读引用，避免复制；引用只在 Record 存活且该成员未失效时可使用。
    const std::string& class_name() const { return class_name_; }
    int value() const { return value_; }
private:
    // 对象拥有 string 的字符存储，private 让调用者通过接口读取，而非随意更改成员。
    std::string class_name_;
    int value_;
};

int main()
{
    // new 是正常的分配表达式，资源立即交给 unique_ptr；这里保持 C++11 的构造方式。
    std::unique_ptr<Record> record{new Record{"sample", 7}};
    // 通过仍存活的 record 句柄读取成员，检查改名后的接口行为及所保存的值。
    assert(record->class_name() == "sample" && record->value() == 7);
    std::cout << record->class_name() << '=' << record->value() << '\n';
}
