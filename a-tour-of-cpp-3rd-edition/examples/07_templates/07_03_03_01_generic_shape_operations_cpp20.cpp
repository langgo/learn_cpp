// 对应《A Tour of C++》第三版 §7.3.3.1，书第 96 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：Lambda 作为函数实参。
#include <cassert>
import std;

struct Shape {
    int angle = 0;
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

template<typename Container, typename Operation>
void apply_each(Container& container, Operation operation)
{
    for (auto& element : container) operation(element);
}

template<ShapePointer Pointer>
void rotate_and_draw(std::vector<Pointer>& shapes, int rotation)
{
    // 本例显式捕获所用的外围变量；指针元素按引用传入。
    apply_each(shapes, [rotation](ShapePointer auto& shape) {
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
    std::vector<Shape*> borrowed{&local};
    rotate_and_draw(owned, 45);
    rotate_and_draw(borrowed, 90);
    assert(owned[0]->angle == 45 && local.angle == 90);
}
