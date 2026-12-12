// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
// 对应《A Tour of C++》第三版 §12.2.1，原书第 160—161 页。
#include <cassert>
import std;

struct Shape {
    virtual ~Shape() = default;
    virtual int sides() const = 0;
};
struct Triangle : Shape {
    int sides() const override { return 3; }
};
struct Square : Shape {
    int sides() const override { return 4; }
};

int main()
{
    int source = 7;
    std::vector<int> values;
    values.push_back(source);
    source = 99;
    assert(values[0] == 7);
    std::cout << "stored=" << values[0] << " source=" << source << '\n';
    // 容器拥有智能指针，智能指针拥有完整的派生对象。
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Triangle>());
    shapes.push_back(std::make_unique<Square>());
    assert(shapes[0]->sides() == 3 && shapes[1]->sides() == 4);
    for (const auto& shape : shapes)
        std::cout << "sides=" << shape->sides() << '\n';
}
