/*
文件：examples/05_classes/05_03_abstract_container_vector_and_list.cpp
示例：抽象容器接口与不同存储实现
作用：让同一个求和函数分别读取 vector 和 list 派生对象，再尝试链表的越界下标。
知识点：
  - Container 只声明纯虚接口，派生类要提供实现才能创建完整对象。
  - 基类引用调用虚函数时选择实际派生类的函数，虚析构保证删除时清理派生对象。
  - 接口相同不代表速度相同，链表每次按下标访问都要从头遍历。
背景与标准：
  对应《A Tour of C++》第三版 §5.3；书内第 60 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Container {
public:
    virtual double& operator[](std::size_t index) = 0;
    
    virtual std::size_t size() const noexcept = 0;

    // 通过 Container 指针删除时，虚析构会先清理实际派生对象。
    virtual ~Container() = default;
};

class VectorContainer final : public Container {
public:
    VectorContainer(std::initializer_list<double> values) : elements_{values} {}

    double& operator[](std::size_t index) override { return elements_.at(index); }
    
    std::size_t size() const noexcept override { return elements_.size(); }

private:
    std::vector<double> elements_;
};

class ListContainer final : public Container {
public:
    ListContainer(std::initializer_list<double> values) : elements_{values} {}

    // 从头找指定下标并返回原元素的引用；找不到就抛出 out_of_range，元素销毁后引用不能再用。
    double& operator[](std::size_t index) override {
        // 每越过一项便减小剩余下标，减到零时到达目标。
        for (auto& value : elements_) {
            if (index == 0) { return value; }
            --index;
        }

        throw std::out_of_range{"list index"};
    }

    std::size_t size() const noexcept override { return elements_.size(); }

private:
    std::list<double> elements_;
};

// 通过原容器的接口读元素并求和，下标函数抛出的异常交给调用者。
double sum(Container& container) {
    double result = 0;
    // 虚调用会选实际容器的 size 和下标函数，不必知道它用数组还是链表。
    for (std::size_t index = 0; index < container.size(); ++index) { 
        result += container[index]; 
    }
    return result;
}

int main() {
    VectorContainer vector{1, 2, 3};

    // 链表每次下标查找都从头开始，整个 sum 的工作量约随元素数的平方增长。
    ListContainer list{4, 5}; // 具体派生类可直接作为自动对象。

    std::cout << "vector sum=" << sum(vector) << ", list sum=" << sum(list) << '\n';

    assert(vector.size() == 3 && list.size() == 2);

    try { list[2] = 0; }
    catch (const std::out_of_range&) { std::cout << "list index rejected\n"; }
}
