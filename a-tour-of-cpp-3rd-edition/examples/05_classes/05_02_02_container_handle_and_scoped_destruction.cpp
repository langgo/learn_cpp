/*
文件：examples/05_classes/05_02_02_container_handle_and_scoped_destruction.cpp
示例：容器成员与嵌套唯一所有者的析构
作用：创建外层缓冲区和由 unique_ptr 管理的内层缓冲区，离开内层作用域后继续使用外层对象，并拒绝越界下标。
知识点：
  - vector 成员负责释放元素，编译器生成的析构、复制和移动就能处理它。
  - unique_ptr 删除内层 NumberBuffer，后者的 vector 再释放元素存储。
  - at 检查范围，返回引用指向原元素，元素销毁后引用不能再用。
背景与标准：
  对应《A Tour of C++》第三版 §5.2.2；书内第 57 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

// vector 成员负责释放元素，编译器生成的析构、复制和移动会调用成员的对应操作。
class NumberBuffer {
public:
    explicit NumberBuffer(std::size_t size) : elements_(size, 0.0) {}

    double& operator[](std::size_t index) { return elements_.at(index); }
    
    const double& operator[](std::size_t index) const { return elements_.at(index); }
    
    std::size_t size() const noexcept { return elements_.size(); }

private:
    // 这个 vector 负责保存和释放元素。
    std::vector<double> elements_;
};

int main() {
    NumberBuffer outer{3};
    {
        // inner 负责删除 NumberBuffer，NumberBuffer 中的 vector 再负责释放元素。
        auto inner = std::make_unique<NumberBuffer>(2);
        (*inner)[0] = 7;
        assert(inner->size() == 2);
        std::cout << "inner=" << (*inner)[0] << '\n';
    } // inner 释放 NumberBuffer，再释放它拥有的元素。

    assert(outer.size() == 3);

    std::cout << "outer size=" << outer.size() << '\n';

    try { outer[3] = 1; }
    catch (const std::out_of_range&) { std::cout << "index rejected\n"; }
}
