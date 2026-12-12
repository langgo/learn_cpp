// 对应《A Tour of C++》§3.4.1，异常；原书第 27 页。
// 来源说明：原例补全：保留拒绝尾后下标与调用层处理，存储和清理跟踪为补充。
// 边界检查先于内存访问；用局部析构观察异常栈展开的顺序。
// 最低所需标准：C++11。
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class ScopeTrace {
public:
    // 离开已完成构造的局部对象作用域时会析构；这里的输出用来观察栈展开。
    ~ScopeTrace() { std::cout << "scope cleaned\n"; }
};

class Vector {
public:
    // 本例调用方传入非负大小；一般接口应像 §3.4.2 那样先检查再转换。
    explicit Vector(int size) : elements_(static_cast<std::size_t>(size)) {}
    double& operator[](int index) {
        // 先拒绝负索引，再检查半开区间上界；抛出异常后不会执行数组访问。
        if (index < 0 || static_cast<std::size_t>(index) >= elements_.size()) {
            throw std::out_of_range{"Vector::operator[]"};
        }
        return elements_[static_cast<std::size_t>(index)];
    }
    // size 只报告元素数量；它承诺异常不会逃出，但其他成员仍可能失败。
    int size() const noexcept { return static_cast<int>(elements_.size()); }
private:
    std::vector<double> elements_;
};

void write_past_end(Vector& values) {
    // 先完成 trace 构造；后续异常展开到调用者时，先调用它的析构函数。
    ScopeTrace trace;
    // 尾后下标不满足 [0, size())；这里运行的是检查式抛异常路径，不是越界内存访问。
    values[values.size()] = 7;
}

int main() {
    Vector values(2);
    try {
        write_past_end(values);
    } catch (const std::out_of_range& error) {
        // 处理器在调用层匹配异常类型；进入此处之前，write_past_end 的局部作用域已退出。
        std::cout << "caught: " << error.what() << '\n';
    }
    std::cout << "size=" << values.size() << '\n';
}
