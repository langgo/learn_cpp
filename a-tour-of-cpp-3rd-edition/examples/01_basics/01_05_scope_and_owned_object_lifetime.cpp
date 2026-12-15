/*
文件：examples/01_basics/01_05_scope_and_owned_object_lifetime.cpp
示例：名字作用域与拥有对象的生命周期
作用：在 inspect 中创建 Record，让局部 unique_ptr 负责删除，观察何时构造、何时销毁。
知识点：
  - 局部 unique_ptr 和动态 Record 是两个对象，unique_ptr 负责删除 Record。
  - struct 可以定义构造和析构函数；explicit 禁止相应的隐式转换。
  - 成员先初始化再执行构造函数体，先执行析构函数体再销毁成员。
  - inspect 结束时，unique_ptr 自动删除它管理的对象。
背景与标准：
对应《A Tour of C++》第 3 版 §1.5，原书第 9–10 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++14；具体规则见本节文档。
*/

#include <cassert>

import std;

std::vector<int> values{1, 2};

// struct 定义一个类，成员默认可从类外访问（public）；也可以定义构造和析构函数。
struct Record {
    std::string name;

    // 创建 Record 时调用这个构造函数；它与类型同名，没有返回类型。
    // explicit 禁止用这个构造函数把 std::string 隐式转成 Record，但仍允许直接初始化。
    // 冒号后的成员初始化列表先构造 name，随后才执行函数体。
    // std::move 让 name 可以从参数 text 移动构造，接收它管理的字符串内容。
    explicit Record(std::string text) : name{std::move(text)}
    {
        std::cout << "construct " << name << '\n';
    }

    // 销毁 Record 时调用析构函数；名字是 ~ 加类型名，没有返回类型和参数。
    // 本例中，局部 unique_ptr 在 inspect 结束时销毁，并负责删除它管理的 Record。
    // 执行这个函数体时仍可读取 name；函数体结束后，name 自动销毁。
    ~Record()
    {
        std::cout << "destroy " << name << '\n';
    }
};

// 创建并显示一个 Record，本例要求 argument 为 2；函数返回前删除 Record，输出显示创建和销毁顺序。
void inspect(int argument)
{
    const std::string motto{"Who dares wins"};

    // owner 是局部 unique_ptr，负责删除另行创建的动态 Record；这个 Record 没有自己的名字。
    // const 禁止修改 owner 本身，不会让它管理的 Record 变成 const；这里仅读取 name。
    const auto owner = std::make_unique<Record>("Hume");

    assert(argument == 2 && owner->name == "Hume");

    std::cout << "local: " << motto << ", argument = " << argument << '\n';
}

int main()
{
    // size 返回无符号大小类型；本例只有两个元素，能转成 inspect 要求的 int。
    inspect(static_cast<int>(values.size()));

    // inspect 返回前，owner 已删除它管理的 Record。
    std::cout << "back in main\n";
}
