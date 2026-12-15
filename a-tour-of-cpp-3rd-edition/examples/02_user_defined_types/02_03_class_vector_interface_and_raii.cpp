/*
文件：examples/02_user_defined_types/02_03_class_vector_interface_and_raii.cpp
示例：封装数组所有权的 Vector 类
作用：创建长度为 2 和 6 的 Vector，读写元素并从输入求和，访问不存在的元素时抛出异常。
知识点：
  - 构造函数先检查长度大于零，再创建数组并记下长度。
  - unique_ptr<double[]> 负责释放数组，正常退出或抛出异常时都会清理。
  - 下标函数返回原元素的引用，可以用来赋值；本例不允许复制或移动 Vector。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.3，原书第 23–25 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；教学重点见本节文档。
*/

#include <cassert>

import std;

// Vector 负责管理正长度数组；本章不允许复制和移动，避免多个对象误管同一数组。
class Vector {
public:
    // checked_size 先检查长度；通过后才分配数组，并让 sz_ 记录同一长度。
    explicit Vector(int size)
        : elem_{std::make_unique<double[]>(checked_size(size))}
        , sz_{size} {}

    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    Vector(Vector&&) = delete;
    Vector& operator=(Vector&&) = delete;

    // 返回原元素的引用，可以赋值；越界抛出 out_of_range，使用引用时 Vector 必须还在。
    double& operator[](int index)
    {
        if (index < 0 || index >= sz_) { throw std::out_of_range{"Vector index"}; }

        return elem_[static_cast<std::size_t>(index)];
    }

    int size() const { return sz_; }

private:
    // 长度不大于零就抛出异常，通过检查后转成数组分配需要的无符号数。
    static std::size_t checked_size(int size)
    {
        if (size <= 0) { throw std::invalid_argument{"positive size required"}; }
        return static_cast<std::size_t>(size);
    }

    // 这个 unique_ptr 析构时会 delete[] 数组，读取输入抛出异常也不会漏掉。
    std::unique_ptr<double[]> elem_;
    int sz_;
};

// 读取 size 个元素并求和；size 要大于零，输入失败时局部 Vector 会释放数组。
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

    // sizeof(Vector) 包括对象自身的成员和可能的填充字节，不包括另外分配的 double 数组。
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
