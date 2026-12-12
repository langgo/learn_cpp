// 对应《A Tour of C++》§2.2，原书第 16–17 页。
// 来源说明：安全补全：保留公开结构体与动态数组，增加局部拥有者和输入检查；原名见文档。
// 教学重点：结构体组织公开数据；演示成员访问，并为原书裸数组补足局部所有权。

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

// struct 默认公开成员；大小与地址组合描述数组，但不自动建立所有权。
struct Vector {
    int size;
    // 原始指针只保存地址；复制 Vector 时不会复制所指数组。
    double* elements;
};

// 非常量引用修改调用者的结构体；只初始化尚未拥有数组的对象，重复覆盖指针会丢失原地址。
void vector_init(Vector& value, int size)
{
    if (size < 0) {
        throw std::invalid_argument{"negative size"};
    }
    // 先排除负长度，再转成无符号大小；new[] 分配动态数组，空列表把元素初始化为零。
    value.elements = new double[static_cast<std::size_t>(size)]{};
    value.size = size;
}

void show_sizes(Vector value, Vector& reference, Vector* pointer)
{
    // 此处按值复制结构体，只读取元数据；不会复制它指向的数组。
    // 对象名字和引用用 . 访问；下一行的指针用 ->，且这里的 pointer 保证非空。
    std::cout << "sizes = " << value.size << ',' << reference.size
              << ',' << pointer->size << '\n';
}

double read_and_sum(std::istream& input, int size)
{
    // 聚合初始化给公开成员明确初值；空指针表示此时没有元素数组。
    Vector value{0, nullptr};
    vector_init(value, size);
    // 用智能指针负责原书略去的数组释放；即使读取失败，数组也会释放。
    // 数组专用 unique_ptr 是唯一所有者，作用域结束时执行 delete[]；value 只保留观察地址。
    // owner 本身为 const 不影响其析构释放，也不会让所指 double 数组变成只读。
    const std::unique_ptr<double[]> owner{value.elements};
    show_sizes(value, value, &value);
    for (int index{0}; index != size; ++index) {
        // 输入结果按流状态判断；读取失败立即退出，避免把失败当作有效输入。
        if (!(input >> value.elements[index])) {
            throw std::runtime_error{"input failure"};
        }
    }
    double sum{0};
    for (int index{0}; index != size; ++index) {
        sum += value.elements[index];
    }
    // 先保存返回值，再由局部 owner 的析构释放数组；离开函数后不能继续使用 elements。
    return sum;
}

int main()
{
    std::istringstream input{"1 2 3"};
    const double sum{read_and_sum(input, 3)};
    // 用范围核对 double 求和结果，避免假设十进制小数在浮点中精确表示。
    assert(sum > 5.99 && sum < 6.01);
    std::cout << "sum = " << sum << '\n';
}
