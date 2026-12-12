// 对应《A Tour of C++》第三版 §5.5.3；书内第 67 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class Shape {
public:
    explicit Shape(int& live) : live_{live} { ++live_; }
    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;
    virtual ~Shape() { --live_; }
private:
    int& live_; // 借用计数器；main 中计数器的生命周期超过所有图形。
};

class Circle final : public Shape { public: using Shape::Shape; };

int main() {
    int live = 0;
    try {
        auto local = std::make_unique<Circle>(live);
        std::vector<std::unique_ptr<Shape>> shapes;
        shapes.push_back(std::make_unique<Circle>(live));
        assert(live == 2);
        std::cout << "before exception=" << live << '\n';
        throw std::runtime_error{"stop"}; // 两层所有者都参与异常展开。
    } catch (const std::runtime_error&) {
        assert(live == 0);
        std::cout << "after exception=" << live << '\n';
    }
}
