// 对应《A Tour of C++》§11.2.1（unique_ptr and shared_ptr）；原书第 118 页。
// 重点：区分独占所有权转移、共享句柄复制和最后一个拥有者触发的析构。

#include <cassert>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Shape {
public:
    // 经 unique_ptr<Shape> 删除派生对象，需要虚析构。
    virtual ~Shape() = default;
    virtual int area_units() const = 0;
};

class Square : public Shape {
public:
    explicit Square(int side) : side_{side} {}
    int area_units() const override { return side_ * side_; }
private:
    int side_;
};

// 返回拥有对象的句柄，转交所有权。
std::unique_ptr<Shape> make_shape()
{
    // C++14：标准 make_unique；原书 C++11 自定义工厂。
    return std::make_unique<Square>(3);
}

struct Payload {
    // 计数器不归 Payload 所有，必须比它活得久。统计的是对象数。
    explicit Payload(int& live) : live_{live} { ++live_; }
    // 最后一个拥有者释放对象时，析构函数减少对象数。
    ~Payload() { --live_; }
private:
    int& live_;
};

// 原书 S 的三组构造实参；补构造函数使 make_shared 在 C++11 也合法。
struct S {
    int i;
    std::string s;
    double d;
    S(int value, std::string text, double number)
        : i{value}, s{std::move(text)}, d{number} {}
};

namespace book {
// 原书 C++11 花括号工厂，区别于后来的标准 make_unique 圆括号初始化。
template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args)
{
    return std::unique_ptr<T>{new T{std::forward<Args>(args)...}};
}
}

int main()
{
    std::shared_ptr<S> p1{new S{1,"Ankh Morpork",4.65}};
    auto p2 = std::make_shared<S>(2,"Oz",7.62);
    auto p3 = book::make_unique<S>(3,"Atlantis",11.3);
    assert(p1->i == 1 && p2->i == 2 && p3->i == 3);
    for (const S* value : {p1.get(), p2.get(), p3.get()})
        std::cout << value->i << ' ' << value->s << ' ' << value->d << '\n';

    // 以下是补充：多态独占所有权与最后一个共享拥有者析构。
    auto owner = make_shape();
    // 移动转交独占所有权，不复制 Square。
    auto next_owner = std::move(owner);
    // 源句柄为空是 unique_ptr 的特定保证。
    assert(!owner && next_owner->area_units() == 9);
    std::cout << "area=" << next_owner->area_units() << '\n';

    int live = 0;
    // live 先构造，并存活到共享对象析构之后。
    auto first = std::make_shared<Payload>(live);
    // 复制句柄增加拥有者，不再构造 Payload。
    auto second = first;
    // second 仍保持对象存活；引用计数安全不等于对象访问安全。
    first.reset();
    assert(live == 1);
    std::cout << "after first reset: live=" << live << '\n';
    // 最后一个拥有者释放，Payload 析构并减少 live。
    second.reset();
    assert(live == 0);
    std::cout << "after last reset: live=" << live << '\n';
}
