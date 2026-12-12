// 对应《A Tour of C++》第 3 版 §15.2.1（unique_ptr and shared_ptr）；书页 197。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
struct Shape {
    virtual ~Shape() = default; // 通过基类删除派生对象需要虚析构。
    virtual int area() const = 0;
};
struct Square : Shape {
    explicit Square(int side) : side_{side} {}
    int area() const override { return side_ * side_; }
private:
    int side_;
};
std::unique_ptr<Shape> make_shape()
{
    return std::make_unique<Square>(3); // 返回值转交唯一所有权。
}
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
        auto resource = std::make_unique<Resource>(live);
        throw std::runtime_error{"stop"}; // 异常展开也析构资源和锁。
    } catch (const std::runtime_error&) {}
    std::scoped_lock lock{mutex}; // 前一个作用域的锁已经释放。
    assert(live == 0);
    auto shape = make_shape();
    auto transferred = std::move(shape);
    assert(!shape && transferred->area() == 9);
    auto shared = std::make_shared<Resource>(live);
    std::weak_ptr<Resource> observer{shared};
    {
        auto second_owner = shared;
        shared.reset();
        assert(live == 1 && !observer.expired());
    } // 最后一个 shared_ptr 释放资源；weak_ptr 不保活。
    assert(live == 0 && observer.expired());
    std::cout << "exception cleanup=" << live << " area=" << transferred->area()
              << " expired=" << observer.expired() << '\n';
}
