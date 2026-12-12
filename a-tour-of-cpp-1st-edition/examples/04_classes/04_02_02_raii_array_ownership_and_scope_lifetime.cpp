// 对应《A Tour of C++》§4.2.2，容器；原书第 36 页。
// 来源说明：RAII 对照：原书以 int 大小和循环清零；本代码用 size_t、值初始化与范围检查。
// 构造获取数组、析构释放数组，观察嵌套作用域中 RAII 的清理时机。
// 最低所需标准：C++11。
#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>

class Vector {
public:
    // 申请的数组由此对象独占；花括号值初始化让全部 double 元素开始为零。
    explicit Vector(std::size_t size) : elements_{new double[size]{}}, size_{size} {
        std::cout << "acquire " << size_ << '\n';
    }
    // 构造与析构配套：离开作用域自动清理，调用者不必手动安排 delete。
    ~Vector() {
        // 数组 new 必须匹配数组 delete[]，释放的是元素存储，不是自动对象 Vector 本身。
        delete[] elements_;
        std::cout << "release " << size_ << '\n';
    }
    // 暂时禁用复制，避免默认复制原始指针后两个析构函数重复释放同一数组。
    // 用户声明析构和复制操作也会影响隐式移动生成；完整复制、移动见 §4.6。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    double& operator[](std::size_t index) {
        // 只在 [0, size()) 内返回元素引用；越界通过异常拒绝，不执行无效访问。
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    std::size_t size() const noexcept { return size_; }
private:
    // 这是拥有型指针，其职责来自类的构造和析构契约，原始指针本身不会自动释放资源。
    double* elements_;
    std::size_t size_;
};

int main() {
    Vector outer(3);
    {
        // inner 的作用域比 outer 短；先析构 inner，外层对象仍可继续使用。
        Vector inner(2);
        inner[0] = 7;
        assert(inner.size() == 2);
        std::cout << "inner[0]=" << inner[0] << '\n';
    }
    // 此输出发生在 inner 已释放之后；main 结束时 outer 再释放自己的数组。
    std::cout << "outer alive: " << outer.size() << '\n';
}
