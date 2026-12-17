/*
文件：examples/07_templates/07_03_03_01_generic_shape_operations_cpp20.cpp
示例：受约束泛型 Lambda 统一操作指针元素
作用：对 unique_ptr 和借用裸指针保存的 Shape 执行旋转和绘制。
知识点：
  - ShapePointer 检查能否访问指针目标、判断空值，以及调用 rotate 和 draw。
  - Lambda 用引用接收原 unique_ptr，不复制它，因此能处理这种禁止复制的元素。
  - 概念检查指针类型能做什么，不知道当前值是否为空；空值仍要在运行时检查。
背景与标准：
  对应《A Tour of C++》第三版 §7.3.3.1，书第 96 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：Lambda 作为函数实参。
*/

#include <cassert>

import std;

struct Shape {
    int angle = 0;

    // 把 degrees 加到 angle 上；结果不能超出 int 的范围。
    void rotate(int degrees) { angle += degrees; }
    void draw() const { std::cout << "angle=" << angle << '\n'; }
};

template<typename Pointer>
concept ShapePointer = requires(Pointer& pointer, int degrees) {
    *pointer;
    { static_cast<bool>(pointer) } -> std::same_as<bool>;
    { pointer->rotate(degrees) } -> std::same_as<void>;
    { pointer->draw() } -> std::same_as<void>;
};

// operation 必须能直接接收当前元素；执行时不能让循环正在使用的迭代器失效。
// 保存操作对象的副本，对原元素执行操作；如果抛异常，本函数不处理，之前已经完成的操作也不会撤销。
template<typename Container, typename Operation>
void apply_each(Container& container, Operation operation)
{
    // 循环拿到原来的指针元素，不复制 unique_ptr，否则会因为禁止复制而编译失败。
    for (auto& element : container) operation(element);
}

// 通过现有指针修改图形，不接管图形的删除责任；图形必须还在，空指针会抛 invalid_argument。
// 后面的元素出错时，前面的旋转不会撤销；旋转数值还要满足具体图形的限制。
template<ShapePointer Pointer>
void rotate_and_draw(std::vector<Pointer>& shapes, int rotation)
{
    // 本例显式捕获所用的外围变量；指针元素按引用传入。
    apply_each(shapes, [rotation](ShapePointer auto& shape) {
        // 满足 ShapePointer 不代表当前值非空，使用箭头运算前仍要检查。
        if (!static_cast<bool>(shape)) throw std::invalid_argument{"null shape"};
        shape->rotate(rotation);
        shape->draw();
    });
}

int main()
{
    std::vector<std::unique_ptr<Shape>> owned;
    owned.push_back(std::make_unique<Shape>());
    Shape local;

    // 裸指针容器不拥有 local；rotate_and_draw 同步执行，返回前 local 始终存活。
    std::vector<Shape*> borrowed{&local};
    rotate_and_draw(owned, 45);
    rotate_and_draw(borrowed, 90);

    assert(owned[0]->angle == 45 && local.angle == 90);
}
