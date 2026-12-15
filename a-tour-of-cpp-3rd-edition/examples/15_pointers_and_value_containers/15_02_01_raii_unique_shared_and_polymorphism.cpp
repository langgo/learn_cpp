/*
文件：examples/15_pointers_and_value_containers/15_02_01_raii_unique_shared_and_polymorphism.cpp
示例：异常时自动清理资源，转交形状对象，并共享计数资源对象
作用：抛出异常检验锁和资源清理，转交正方形的唯一所有权，并检验最后一个共享拥有者离开后 weak_ptr 报告对象过期。
知识点：
  - 局部对象在正常离开或抛异常退出时都会析构，因此能自动清理资源；这就是 RAII。
  - 移动 unique_ptr 后，原指针为空；通过基类指针删除派生对象时，要能调用正确的析构函数。
  - 最后一个 shared_ptr 放弃对象时，对象才被删除；weak_ptr 不负责让对象继续活着。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.2.1（unique_ptr and shared_ptr）；书页 197。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

struct Shape {
    // 允许通过基类指针销毁派生对象。
    virtual ~Shape() = default;

    virtual int area() const = 0;
};

// 保存整数边长，并实现 Shape 接口中的面积计算。
struct Square : Shape {
    explicit Square(int side) : side_{side} {}

    // 边长的平方不能超出 int 范围；函数不会检查是否溢出。
    int area() const override { return side_ * side_; }

private:
    int side_;
};

// 创建边长为 3 的正方形；调用者通过返回的 unique_ptr 负责删除它。
std::unique_ptr<Shape> make_shape()
{
    return std::make_unique<Square>(3);
}

// 创建对象时计数加一，销毁时减一；更新后的计数不能超出 int 范围。
// 使用调用者的计数器，不复制它；Resource 销毁前，计数器必须还在。
struct Resource {
    explicit Resource(int& count) : count_{count} { ++count_; }

    ~Resource() { --count_; }

    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;

private:
    int& count_;
};

int main()
{
    int live = 0;
    std::mutex mutex;
    try {
        std::scoped_lock lock{mutex};

        // resource 在 lock 后创建，抛异常离开时会先删除资源，再释放锁。
        auto resource = std::make_unique<Resource>(live);
        throw std::runtime_error{"stop"}; // 抛异常退出这个作用域时，也会清理资源和锁。
    } catch (const std::runtime_error&) {}
    std::scoped_lock lock{mutex}; // 前一个作用域的锁已经释放。

    assert(live == 0);

    auto shape = make_shape();

    // std::move 让后续构造选择移动操作；unique_ptr 的移动构造才真正把删除责任交给新指针。
    auto transferred = std::move(shape);

    assert(!shape && transferred->area() == 9);

    auto shared = std::make_shared<Resource>(live);
    std::weak_ptr<Resource> observer{shared};
    {
        // second_owner 也负责这个对象，因此 shared.reset() 后 Resource 还不会被删除。
        auto second_owner = shared;
        shared.reset();
        assert(live == 1 && !observer.expired());
    } // 最后一个 shared_ptr 离开作用域后删除资源；weak_ptr 不阻止删除。

    assert(live == 0 && observer.expired());

    std::cout << "exception cleanup=" << live << " area=" << transferred->area()
              << " expired=" << observer.expired() << '\n';
}
