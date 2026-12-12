// 对应《A Tour of C++》§4.4，虚函数；原书第 42 页。
// 来源说明：补充示例：原书本节再次使用 Container，Operation 是同一派发机制的整数对照。
// 通过同一个基类引用调用不同最终覆盖者，展示虚函数运行时派发。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>

class Operation {
public:
    // 接口只有操作约定，派生实现决定如何计算；纯虚函数要求具体派生类补足实现。
    virtual int apply(int value) const = 0;
    // 公共虚析构函数保证经基类指针删除对象时，能完整清理派生对象。
    virtual ~Operation() = default;
};

// override 检查签名匹配，Double 与 Increment 分别提供不同的最终覆盖函数。
class Double : public Operation {
public:
    int apply(int value) const override { return value * 2; }
};

class Increment : public Operation {
public:
    int apply(int value) const override { return value + 1; }
};

// 只读基类引用保留动态类型，调用根据实际对象派发，不是按基类值复制。
// 虚表是常见实现方式，标准不规定固定表布局或某个确定的调用开销。
int calculate(const Operation& operation, int value) { return operation.apply(value); }

int main() {
    const Double twice;
    const Increment plus_one;
    // 同一调用表达式得到两种结果，核对的是覆盖实现的选择与计算规则。
    assert(calculate(twice, 3) == 6 && calculate(plus_one, 3) == 4);
    std::cout << "double=" << calculate(twice, 3) << '\n';
    std::cout << "increment=" << calculate(plus_one, 3) << '\n';
}
