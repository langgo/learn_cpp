// 对应《A Tour of C++》§4.5.3，层次导航；原书第 47 页。
// 来源说明：查询补全：保留指针失败与引用异常，工厂数据替换为存活的局部对象。
// 层次导航用 dynamic_cast 查询派生类型，区分指针失败与引用失败。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <typeinfo>

class Shape {
public:
    // 虚析构使 Shape 成为多态基类，为这类运行时向下转换提供类型信息。
    virtual ~Shape() = default;
};
class Circle : public Shape {};
class Smiley : public Circle {
public:
    void wink() const { std::cout << "wink\n"; }
};

int main() {
    Smiley smiley;
    Circle circle;
    // 原始指针只借用局部对象，既不转移所有权也不负责删除；两对象在循环期间存活。
    Shape* shapes[] = {&smiley, &circle};
    for (Shape* shape : shapes) {
        // 指针转换成功才调用专有操作；不匹配返回 nullptr，是本循环允许的正常分支。
        if (auto* face = dynamic_cast<Smiley*>(shape)) { face->wink(); }
        else { std::cout << "not a smiley\n"; }
    }
    bool rejected = false;
    try {
        // 引用转换要求对象属于所需类型；实际对象是 Circle，转换失败将抛出 bad_cast。
        (void)dynamic_cast<Smiley&>(circle);
    } catch (const std::bad_cast&) {
        // 在能处理失败的位置捕获引用转换异常；转换并不会把 Circle 改造成 Smiley。
        rejected = true;
        std::cout << "reference cast failed\n";
    }
    // 核对引用转换的失败契约，而不是根据对象地址或实现的虚表布局判断类型。
    assert(rejected);
}
