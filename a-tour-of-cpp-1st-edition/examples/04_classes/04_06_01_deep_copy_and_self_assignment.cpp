// 对应《A Tour of C++》§4.6.1，复制容器；原书第 49 页。
// 来源说明：原例补全：保留深复制申请、复制、提交次序，增加 size_t、列表和自赋值验证。
// 资源句柄通过深复制保持独立存储，赋值先准备新资源再提交。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>

class Vector {
public:
    // 不变式是拥有恰好 size 个元素的数组；花括号把初始 double 元素清零。
    explicit Vector(std::size_t size) : elements_{new double[size]{}}, size_{size} {}
    // 委托构造复用数组获取，再把列表值复制进自己的存储，不保存列表中的引用。
    Vector(std::initializer_list<double> values) : Vector(values.size()) {
        std::size_t index = 0;
        for (double value : values) { elements_[index++] = value; }
    }
    // 数组由当前对象独占，析构释放它；默认复制裸指针会导致重复释放，因此必须重新定义复制操作。
    ~Vector() { delete[] elements_; }
    // 复制构造先分配独立数组，再复制每个 double；不共享源对象拥有的存储。
    Vector(const Vector& other) : Vector(other.size_) {
        for (std::size_t index = 0; index != size_; ++index) { elements_[index] = other.elements_[index]; }
    }
    Vector& operator=(const Vector& other) {
        // 赋值先申请临时新数组；如果分配失败，目标仍保持旧资源和原值。
        double* next = new double[other.size_];
        for (std::size_t index = 0; index != other.size_; ++index) { next[index] = other.elements_[index]; }
        // 到此，新元素已复制成功，才释放旧数组并提交指针和大小。
        // double 复制不会抛异常；若推广到可抛的元素类型，临时存储也必须由 RAII 管理。
        delete[] elements_;
        elements_ = next;
        size_ = other.size_;
        // this 指向已有目标对象，返回其引用符合赋值运算符语义；此处不构造新目标。
        return *this;
    }
    double& operator[](std::size_t index) {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    // const 重载允许读取只读容器，返回的引用不能修改元素，且依赖容器仍存活。
    const double& operator[](std::size_t index) const {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    std::size_t size() const noexcept { return size_; }
    // 返回观察指针，不转移所有权；数组被释放或赋值替换后，旧指针不可继续使用。
    const double* data() const noexcept { return elements_; }
private:
    double* elements_;
    std::size_t size_;
};

int main() {
    Vector original{1, 2, 3};
    Vector copied = original;
    original[0] = 9;
    Vector assigned(1);
    assigned = copied;
    const Vector& alias = assigned;
    // alias 与目标是同一对象；先复制完再删除旧存储的顺序使自赋值仍正确。
    assigned = alias;
    // 比较的是独立存储身份，不依赖某个具体地址值；配合元素检查验证深复制语义。
    assert(original.data() != copied.data() && copied.data() != assigned.data());
    assert(std::abs(copied[0] - 1) < 1e-10 && assigned.size() == 3);
    std::cout << "original[0]=" << original[0] << '\n';
    std::cout << "copied[0]=" << copied[0] << '\n';
    std::cout << "assigned size=" << assigned.size() << ", first=" << assigned[0] << '\n';
}
