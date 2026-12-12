// 对应《A Tour of C++》§3.2，分离编译；原书第 24 页。
// 来源说明：分离编译对照：标准 vector 与 const/size_t 接口是补全，原 Vector.h/user.cpp 形式见 §3.2 文档。
// 分离编译的实现单元：先包含接口，再定义类成员，生成独立目标文件。
// 最低所需标准：C++11。此文件需和 vector_client.cpp 一起链接。
// 实现也包含共享头文件，使编译器能检查定义是否与公开声明匹配。
// 预处理后的本文件构成一个翻译单元；它和 vector_client.cpp 分别编译，随后链接。
#include "vector_interface.hpp"
// 取得并初始化指定数量的元素；成员 vector 拥有存储，分配失败由异常报告。
Vector::Vector(std::size_t size) : elements_(size) {}
// 类外定义与头文件声明关联；at 拒绝尾后或更大的索引，引用允许修改有效元素。
double& Vector::operator[](std::size_t index) { return elements_.at(index); }
// const 版本不修改对象状态；按值返回 double，避免向调用者泄露可修改引用。
double Vector::operator[](std::size_t index) const { return elements_.at(index); }
// size() 报告成员容器的元素数量；链接器将此定义与 vector_client.cpp 中的调用关联。
std::size_t Vector::size() const { return elements_.size(); }
