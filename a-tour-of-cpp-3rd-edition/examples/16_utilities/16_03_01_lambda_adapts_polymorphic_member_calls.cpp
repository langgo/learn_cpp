// 对应《A Tour of C++》第 3 版 §16.3.1（Lambdas as Adaptors）；书页 216。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;
struct Shape {
    virtual ~Shape() = default;
    virtual void draw() = 0;
};
struct Circle : Shape {
    int calls = 0;
    void draw() override { ++calls; std::cout << "circle\n"; }
};
struct Square : Shape {
    int calls = 0;
    void draw() override { ++calls; std::cout << "square\n"; }
};
int main()
{
    Circle circle;
    Square square;
    std::vector<Shape*> shapes{&circle, &square}; // 借用仍存活的局部对象。
    std::for_each(shapes.begin(), shapes.end(), [](Shape* shape) {
        shape->draw(); // 算法调用 f(x)，lambda 转为 x->draw()。
    });
    assert(circle.calls == 1 && square.calls == 1);
}
