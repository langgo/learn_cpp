// 对应《A Tour of C++》§3.2，分离编译；原书第 24 页。
// 来源说明：分离编译对照：标准 vector 与 const/size_t 接口是补全，原 Vector.h/user.cpp 形式见 §3.2 文档。
// 分离编译的共享接口：完整类定义和声明，不提供非 inline 函数体。
// 头文件保护避免在一个翻译单元中重复定义类；它不负责跨翻译单元的链接。
#ifndef CPP_TOUR_VECTOR_HPP
#define CPP_TOUR_VECTOR_HPP
#include <cstddef>
// 接口使用的成员类型在此完整声明，使编译器在处理任一包含者时都能确定对象布局。
#include <vector>
// vector_client.cpp 和 vector_implementation.cpp 都包含这个定义，编译器由同一接口核对调用与实现。
// 表示是 private，调用者不能直接操作它；具体类的布局仍会影响用户代码的编译。
class Vector {
public:
    explicit Vector(std::size_t size);
    // 可变重载返回元素引用；只读重载返回数值，调用者只能读取。
    double& operator[](std::size_t index);
    double operator[](std::size_t index) const;
    std::size_t size() const;
private:
    // 元素资源归该成员管理，省去手写析构和深复制；Vector 析构时，成员也会自动析构。
    std::vector<double> elements_;
};
// 函数声明可以出现在多个翻译单元中，非 inline 定义只放在 vector_client.cpp。
// 这里不写 using namespace std，避免改变包含本头文件的代码的名字查找。
double sqrt_sum(const Vector& values);
#endif
