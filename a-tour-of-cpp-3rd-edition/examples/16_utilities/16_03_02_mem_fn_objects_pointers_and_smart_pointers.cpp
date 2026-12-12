// 对应《A Tour of C++》第 3 版 §16.3.2（mem_fn()）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;
struct Shape {
    int calls = 0;
    virtual ~Shape() = default;
    virtual void draw() { ++calls; std::cout << "draw=" << calls << '\n'; }
};
int main()
{
    Shape local;
    std::vector<Shape*> shapes{&local};
    auto draw = std::mem_fn(&Shape::draw); // 保留虚调用语义。
    std::for_each(shapes.begin(), shapes.end(), draw);
    draw(local); // 对象引用和指针都可作为第一个参数。
    auto owned = std::make_unique<Shape>();
    draw(owned); // 同样适配可解引用的智能指针。
    assert(local.calls == 2 && owned->calls == 1);
}
