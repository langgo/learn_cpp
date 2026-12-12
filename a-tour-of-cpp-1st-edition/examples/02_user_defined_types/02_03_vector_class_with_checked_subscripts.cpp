// 对应《A Tour of C++》§2.3，原书第 17–19 页。
// 来源说明：所有权对照：unique_ptr、范围检查和禁用复制移动是补充，原书裸指针类见文档。
// 教学重点：类区分接口与表示；构造、下标与 size 共同维护对象的使用约束。

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>

// 构造和访问组成公开接口，指针与大小隐藏在私有表示中，使用者无需再从外部初始化。
class Vector {
public:
    // 成员按声明顺序初始化：先分配并接管数组，再保存大小；explicit 防止从 int 隐式转换。
    explicit Vector(int size) : elements_{allocate(size)}, size_{size}
    {
    }

    // 本节只提供构造与访问；禁止复制和移动，避免大小与所有权失去对应关系。
    // 完整的值复制和移动语义见 §4.6。
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;
    Vector(Vector&&) = delete;
    Vector& operator=(Vector&&) = delete;

    // 返回原元素引用，让 values[index] 可以作为赋值和流输入的目标，而不是操作副本。
    double& operator[](int index)
    {
        check_index(index);
        return elements_[static_cast<std::size_t>(index)];
    }

    // const 对象选择只读重载；返回的 const 引用不允许用户通过它改写元素。
    const double& operator[](int index) const
    {
        check_index(index);
        return elements_[static_cast<std::size_t>(index)];
    }

    // 只返回元素数量，不暴露内部可写状态；const 允许通过只读视图查询。
    int size() const
    {
        return size_;
    }

private:
    // static 辅助函数不依赖已构造的对象；它在构造期间检查长度并准备数组资源。
    static std::unique_ptr<double[]> allocate(int size)
    {
        if (size < 0) {
            throw std::invalid_argument{"negative size"};
        }
        // 数组值初始化为零，unique_ptr 接管 new[] 的结果；原书此节略去释放，这里予以补足。
        return std::unique_ptr<double[]>{new double[static_cast<std::size_t>(size)]{}};
    }

    void check_index(int index) const
    {
        // 先拒绝负索引及尾后索引，再转换为 size_t，避免无符号转换掩盖越界。
        if (index < 0 || index >= size_) {
            throw std::out_of_range{"Vector index"};
        }
    }

    // 对象本身保存固定大小的控制信息，元素数组位于别处；成员析构自动释放数组。
    // 非负 size_ 与所拥有的数组对应；禁止移动，源对象就不会残留失效的旧大小。
    std::unique_ptr<double[]> elements_;
    int size_;
};

double read_and_sum(std::istream& input, int size)
{
    // 构造即初始化，调用者不再手动协调元素指针与大小。
    Vector values{size};
    for (int index{0}; index != values.size(); ++index) {
        // 下标接口返回引用，因此 >> 能写入原元素；流失败会抛出异常并释放局部资源。
        if (!(input >> values[index])) {
            throw std::runtime_error{"input failure"};
        }
    }
    double sum{0};
    for (int index{0}; index != values.size(); ++index) {
        sum += values[index];
    }
    return sum;
}

int main()
{
    // 编译期核对受限接口，防止以后无意恢复破坏不变式的隐式移动。
    static_assert(!std::is_copy_constructible<Vector>::value, "copy disabled");
    static_assert(!std::is_copy_assignable<Vector>::value, "copy assignment disabled");
    static_assert(!std::is_move_constructible<Vector>::value, "move disabled");
    static_assert(!std::is_move_assignable<Vector>::value, "move assignment disabled");
    std::istringstream input{"1 2 3 4 5 6"};
    const double sum{read_and_sum(input, 6)};
    // 核对六个输入的求和范围；断言不依赖 double 精确相等。
    assert(sum > 20.99 && sum < 21.01);
    std::cout << "sum = " << sum << '\n';
    Vector values{2};
    values[0] = 7;
    // 绑定只读引用而不复制容器，调用常量下标重载与常量 size。
    const Vector& view{values};
    std::cout << "size = " << view.size() << ", first = " << view[0] << '\n';
    try {
        // 长度为 2 的有效下标只有 0、1；下标检查应先抛出异常，不能写入尾后位置。
        values[2] = 1;
        return 1;
    } catch (const std::out_of_range&) {
        std::cout << "out of range rejected\n";
    }
}
