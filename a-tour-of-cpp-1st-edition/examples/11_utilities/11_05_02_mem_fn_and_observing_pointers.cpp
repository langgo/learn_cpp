// 对应《A Tour of C++》§11.5.2（mem_fn()）；原书第 126 页。
// 重点：把成员调用适配给算法，说明观察指针与局部对象的生命周期。

#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Shape {
public:
    // 字符串移入成员；不要求移动后的参数变空。
    explicit Shape(std::string name) : name_{std::move(name)} {}
    void draw() const { std::cout << name_ << '\n'; }
private:
    std::string name_;
};

int main()
{
    Shape circle{"circle"};
    Shape square{"square"};
    // 只保存观察指针，两次遍历期间局部对象均存活。
    const std::vector<Shape*> shapes{&circle, &square};
    assert(shapes.size() == 2);
    // mem_fn 保存成员指针，通过传入对象调用，不复制 Shape。
    auto draw = std::mem_fn(&Shape::draw);
    std::cout << "mem_fn:\n";
    // for_each 将每个观察指针传给适配器。
    std::for_each(shapes.begin(), shapes.end(), draw);
    std::cout << "lambda:\n";
    // lambda 表达相同调用；经 const 指针只能观察。
    std::for_each(shapes.begin(), shapes.end(), [](const Shape* shape) { shape->draw(); });
}
