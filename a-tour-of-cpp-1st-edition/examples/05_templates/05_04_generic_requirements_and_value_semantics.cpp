// 对应《A Tour of C++》§5.4，原书第 62—64 页。
// 来源说明：补充示例：原书提到 Matrix 但未实现，本代码补标量对角矩阵和 Regular 值语义验证。
// 学习重点：C++11 非形式概念同时约定操作与语义。
// 最低标准：C++11。概念是对操作及语义的要求，此处没有语言级 concept。
#include <cassert>
#include <iostream>
#include <list>
#include <string>
#include <vector>

// 此类型只保存标量对角矩阵的对角值，用一个整数展示自定义数值类型的加法要求。
struct Matrix {
    int diagonal = 0;
    explicit Matrix(int value = 0) : diagonal(value) {}
    // 按通常的加法语义更新对角值；能否编译和是否具有正确的数学语义，是两层要求。
    Matrix& operator+=(const Matrix& other)
    {
        diagonal += other.diagonal;
        return *this;
    }
};

// 原书 C++11 的 concept 指设计要求，此处没有 concept 关键字或语言级约束。
template<typename Container, typename Value>
Value sum(const Container& container, Value value)
{
    // 依赖参数的遍历和 += 是否成立，在对应实例化中检查；并不要求 Matrix 继承某个数值基类。
    for (const auto& element : container) value += element;
    return value;
}

int main()
{
    // vector 与 list 的存储方式不同，但都提供范围；泛化同时涉及容器形式与元素操作。
    const std::vector<Matrix> vector_values{Matrix{2}, Matrix{3}};
    const std::list<Matrix> list_values{Matrix{4}, Matrix{5}};
    // Matrix{} 的对角值为零，本例将它用作加法初值；模板本身不会替类型定义这个语义。
    const auto vector_sum = sum(vector_values, Matrix{});
    const auto list_sum = sum(list_values, Matrix{});
    assert(vector_sum.diagonal == 5 && list_sum.diagonal == 9);
    std::cout << "matrix sums=" << vector_sum.diagonal << ',' << list_sum.diagonal << '\n';

    std::string original{"alpha"};
    // Regular 的拷贝语义要求副本初值相等且彼此独立，这些语义不能只靠函数签名说明。
    std::string copy = original;
    assert(copy == original);
    // 只修改副本后原字符串仍为 alpha；断言验证本次拷贝确实是独立的值。
    copy[0] = 'o';
    assert(original == "alpha" && copy != original);
    // 默认构造的 string 为空；字符串还提供有序比较，下面按字典序比较 alpha 与 olpha。
    std::string default_value;
    std::cout << std::boolalpha << "default empty=" << default_value.empty() << '\n';
    std::cout << "copy independent=" << (copy != original) << '\n';
    std::cout << "ordered=" << (original < copy) << '\n';
}
