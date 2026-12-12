// 对应《A Tour of C++》§1.7，原书第 8–9 页。
// 来源说明：原例补全：保留 const/constexpr 与运行期求和区别，增加数组和输出验证。
// 教学重点：const 表达只读要求，constexpr 表达常量表达式要求，两者不能混同。

#include <cassert>
#include <iostream>
#include <vector>

// C++11 的这种计算函数体只用 return；constexpr 允许符合条件的调用参与常量表达式。
constexpr double square(double value)
{
    return value * value;
}

// const 引用保证接口只读且不复制容器；该普通函数不能用于要求常量表达式的求值。
double sum(const std::vector<double>& values)
{
    double result{0};
    for (double value : values) {
        result += value;
    }
    return result;
}

int main()
{
    // 用常量表达式初始化的 const 整数也可在常量表达式中读取，不必一律写 constexpr。
    const int dmv{17};
    // constexpr 变量必须用常量表达式初始化；这里的参数和 square 都满足该要求。
    constexpr double max_value{1.4 * square(dmv)};
    constexpr int extent{3};
    // 内置数组边界需要常量表达式，extent 满足要求；空列表把三个 int 元素初始化为零。
    int buffer[extent]{};
    // sizeof 对这个数组得到总大小，除以单元素大小得到长度；在编译期验证边界。
    static_assert(sizeof(buffer) / sizeof(buffer[0]) == 3, "constant bound");
    int variable{17};
    // 普通 variable 不满足此处常量表达式的要求；constexpr 函数仍可被普通表达式调用。
    // const 只禁止后续改值，不强制编译期求值；优化器是否提前计算是另一回事。
    const double runtime_value{1.4 * square(variable)};
    const std::vector<double> values{1.2, 3.4, 4.5};
    // const double 能保存普通函数结果；若把此声明改成 constexpr，其初始化就无法满足常量表达式的要求。
    const double total{sum(values)};
    // 运行时检查求和值落在预期范围，避免把浮点舍入误当精确相等。
    assert(total > 9.09 && total < 9.11);
    std::cout << "constexpr = " << max_value << '\n';
    std::cout << "const at run time = " << runtime_value << '\n';
    std::cout << "sum = " << total << ", extent = " << extent << '\n';
}
