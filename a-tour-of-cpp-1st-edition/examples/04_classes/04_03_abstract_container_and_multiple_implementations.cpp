// 对应《A Tour of C++》§4.3，抽象类型；原书第 39 页。
// 来源说明：接口对照：保留原书十一项向量与九项链表数据，大小类型和输出排版作了调整。
// 抽象接口屏蔽具体表示，同一使用函数对向量与链表实现进行虚调用。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <list>
#include <stdexcept>
#include <vector>

// 纯虚函数使 Container 成为抽象类；不能创建它本身的完整对象。
class Container {
public:
    // 派生类要提供有效元素访问；返回引用使抽象接口仍可支持修改元素。
    virtual double& operator[](std::size_t index) = 0;
    virtual std::size_t size() const = 0;
    // 经基类指针删除派生对象时，需要虚析构让最派生类及其成员完整清理。
    virtual ~Container() = default;
};

// 公开派生表达接口继承，成员 vector 提供具体存储和常数时间下标访问。
class VectorContainer : public Container {
public:
    // 大小构造转发给存储成员；标准 vector 在此把 double 元素值初始化为零。
    explicit VectorContainer(std::size_t size) : elements_(size) {}
    VectorContainer(std::initializer_list<double> values) : elements_{values} {}
    double& operator[](std::size_t index) override { return elements_.at(index); }
    std::size_t size() const override { return elements_.size(); }
private:
    std::vector<double> elements_;
};

// 另一具体表示实现同一接口；链表只能逐步前进，随机下标访问是线性复杂度。
class ListContainer : public Container {
public:
    // 无实参创建空链表；初始化列表构造则直接提供元素。
    ListContainer() = default;
    ListContainer(std::initializer_list<double> values) : elements_{values} {}
    double& operator[](std::size_t index) override {
        // 找到原元素并返回其引用，而不是返回局部副本的引用；遍历完仍找不到就抛异常。
        for (double& value : elements_) {
            if (index == 0) { return value; }
            --index;
        }
        throw std::out_of_range{"ListContainer index"};
    }
    std::size_t size() const override { return elements_.size(); }
private:
    std::list<double> elements_;
};

// 按基类引用借用对象，既不复制也不切片；size 和下标调用由实际派生类型提供。
void use(Container& container) {
    for (std::size_t index = 0; index != container.size(); ++index) {
        if (index != 0) { std::cout << ' '; }
        std::cout << container[index];
    }
    std::cout << '\n';
}

int main() {
    // 具体派生对象可以是局部对象，再交给基类引用；抽象接口不要求对象必须堆分配。
    VectorContainer vector{10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
    ListContainer list{1, 2, 3, 4, 5, 6, 7, 8, 9};
    use(vector);
    use(list);
    // 原书两组数据大小不同；同一 use 只依赖各自 size 和下标接口。
    assert(vector.size() == 11 && list.size() == 9);
    VectorContainer sized(2);
    ListContainer empty;
    assert(sized.size() == 2 && empty.size() == 0);
}
