// 对应《A Tour of C++》第三版 §5.3；书内第 60 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Container {
public:
    virtual double& operator[](std::size_t index) = 0;
    virtual std::size_t size() const noexcept = 0;
    virtual ~Container() = default; // 基类指针删除时必须执行派生类析构。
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
    double& operator[](std::size_t index) override {
        // 线性遍历仅用于展示另一种表示，不是随机访问接口的推荐实现。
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

double sum(Container& container) {
    double result = 0;
    for (std::size_t index = 0; index < container.size(); ++index) { result += container[index]; }
    return result;
}

int main() {
    VectorContainer vector{1, 2, 3};
    ListContainer list{4, 5}; // 具体派生类可直接作为自动对象。
    std::cout << "vector sum=" << sum(vector) << ", list sum=" << sum(list) << '\n';
    assert(vector.size() == 3 && list.size() == 2);
    try { list[2] = 0; }
    catch (const std::out_of_range&) { std::cout << "list index rejected\n"; }
}
