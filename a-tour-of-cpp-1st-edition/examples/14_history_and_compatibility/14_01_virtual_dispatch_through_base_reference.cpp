// 对应《A Tour of C++》§14.1（History）；原书第 153 页。
// 以继承和虚函数说明 Simula 对 C++ 抽象机制的影响；当前写法使用 C++11。

#include <cassert>
#include <iostream>

// 早期 C++ 已有类与虚函数；这里把运行期可替换的行为定义为一个接口。
class Operation {
public:
    // 虚析构保证将来通过基类指针销毁派生对象时正确析构；=default 的语法来自 C++11。
    virtual ~Operation() = default;
    // 纯虚函数使 Operation 不能直接实例化；const 表示调用不修改此对象的普通成员。
    virtual int apply(int value) const = 0;
};

class Double : public Operation {
public:
    // override 是 C++11 的检查标记，要求签名确实重写基类虚函数，而非意外新建重载。
    int apply(int value) const override { return value * 2; }
};

int main()
{
    Double operation;
    // 基类引用借用仍存在的 Double 对象，不产生对象切片，也不转移所有权。
    const Operation& interface = operation;
    // 通过基类接口调用，行为由对象的动态类型选择；只在需要运行期选择时使用虚调用。
    const int result = interface.apply(6);
    // 验证派生实现被调用；这一结果不能说明虚函数在具体机器上的成本。
    assert(result == 12);
    std::cout << "result=" << result << '\n';
}
