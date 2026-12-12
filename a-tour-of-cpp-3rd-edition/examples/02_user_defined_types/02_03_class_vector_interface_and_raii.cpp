// 对应《A Tour of C++》第 3 版 §2.3，原书第 23–25 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；教学重点见本节文档。

#include <cassert>
import std;

class Vector {
public:
    explicit Vector(int size)
        : elem_{std::make_unique<double[]>(checked_size(size))}, sz_{size} {}
    // 本章只设计唯一所有权；复制和移动的语义留到后续章节。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    Vector(Vector&&) = delete;
    Vector& operator=(Vector&&) = delete;
    double& operator[](int index)
    {
        if (index < 0 || index >= sz_) { throw std::out_of_range{"Vector index"}; }
        return elem_[static_cast<std::size_t>(index)];
    }
    int size() const { return sz_; }
private:
    static std::size_t checked_size(int size)
    {
        if (size <= 0) { throw std::invalid_argument{"positive size required"}; }
        return static_cast<std::size_t>(size);
    }
    // 所有者析构时自动执行 delete[]，读取输入抛出异常时也会释放数组。
    std::unique_ptr<double[]> elem_;
    int sz_;
};

double read_and_sum(std::istream& input, int size)
{
    Vector value(size);
    for (int index{0}; index != value.size(); ++index) {
        if (!(input >> value[index])) { throw std::runtime_error{"missing input"}; }
    }
    double total{0};
    for (int index{0}; index != value.size(); ++index) { total += value[index]; }
    return total;
}

int main()
{
    Vector small(2);
    Vector large(6);
    small[0] = 10;
    const int size{small.size()};
    assert(size == 2 && large.size() == 6);
    std::istringstream input{"1 2 3"};
    const double total{read_and_sum(input, 3)};
    std::cout << "sizes = " << size << ',' << large.size()
              << ", object bytes = " << sizeof(Vector) << '\n';
    std::cout << "element = " << small[0] << ", class sum = " << total << '\n';
    try {
        small[2] = 99;
        return 1;
    } catch (const std::out_of_range&) {
        std::cout << "index rejected\n";
    }
}
