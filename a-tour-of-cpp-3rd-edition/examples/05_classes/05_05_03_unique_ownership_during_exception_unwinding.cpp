/*
文件：examples/05_classes/05_05_03_unique_ownership_during_exception_unwinding.cpp
示例：异常展开时的唯一所有权与存活计数
作用：分别用局部 unique_ptr 和容器中的 unique_ptr 创建两个 Circle，抛出异常后确认存活数从 2 降为 0。
知识点：
  - 每个 unique_ptr 负责删除一个对象，vector 负责销毁其中的 unique_ptr。
  - 虚析构让基类指针删除实际派生对象，同时减少共同计数器。
  - 异常退出时局部对象按创建的逆序析构，计数器必须比所有图形存活更久。
背景与标准：
  对应《A Tour of C++》第三版 §5.5.3；书内第 67 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

class Shape {
public:
    // 使用调用者的计数器，创建时加一、销毁时减一；计数器必须比图形存活更久。
    explicit Shape(int& live) : live_{live} { ++live_; }

    Shape(const Shape&) = delete;

    Shape& operator=(const Shape&) = delete;

    virtual ~Shape() { --live_; }

private:
    // 使用 main 中的计数器，不负责释放它；所有图形销毁后计数器仍在。
    int& live_;
};

class Circle final : public Shape { public: using Shape::Shape; };

int main() {
    int live = 0;
    try {
        auto local = std::make_unique<Circle>(live);

        // shapes 比 local 后构造，异常退出时先销毁容器内图形，再销毁 local 中的图形。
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
