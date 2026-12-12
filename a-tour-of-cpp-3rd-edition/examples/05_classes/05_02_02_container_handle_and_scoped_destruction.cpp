// 对应《A Tour of C++》第三版 §5.2.2；书内第 57 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class NumberBuffer {
public:
    explicit NumberBuffer(std::size_t size) : elements_(size, 0.0) {}
    double& operator[](std::size_t index) { return elements_.at(index); }
    const double& operator[](std::size_t index) const { return elements_.at(index); }
    std::size_t size() const noexcept { return elements_.size(); }
private:
    // 成员拥有元素，默认生成的析构、拷贝和移动操作即可满足要求。
    std::vector<double> elements_;
};

int main() {
    NumberBuffer outer{3};
    {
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
