/*
文件：examples/03_modularity/03_04_02_owned_value_returns_and_borrowed_elements.cpp
示例：拥有数据的返回值与借用元素引用
作用：把两组整数逐项相加得到新 Matrix，再通过元素引用把第二项改为 70，原输入保持不变。
知识点：
  - Matrix 的 vector 成员负责保存和释放数据，复制和移动由成员处理。
  - 函数按值返回新矩阵，编译器可直接构造结果或移动它，不能返回局部对象的引用。
  - 下标引用指向矩阵内部元素；矩阵销毁或相关存储失效后不能继续使用。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.2；书内第 39 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// vector 成员负责保存和释放数据，Matrix 的复制和移动交给这个成员处理。
class Matrix {
public:
    // values 参数已经是一个独立容器，移动到成员后由成员负责释放它的存储。
    explicit Matrix(std::vector<int> values) : values_{std::move(values)} {}

    // 返回原元素的引用，越界就抛出异常；对象销毁或元素存储失效后不能再用引用。
    int& operator[](std::size_t index) { return values_.at(index); }

    const int& operator[](std::size_t index) const { return values_.at(index); }

    std::size_t size() const noexcept { return values_.size(); }

private:
    std::vector<int> values_;
};

// 逐项相加并返回新矩阵，不改两个输入；长度不同就抛出 invalid_argument。
// 每项相加的结果不能超出 int 的范围。
Matrix operator+(const Matrix& left, const Matrix& right) {
    if (left.size() != right.size())
        throw std::invalid_argument{"matrix size"};

    std::vector<int> values(left.size());
    for (std::size_t i = 0; i < left.size(); ++i)
        values.at(i) = left[i] + right[i];
    Matrix result{std::move(values)};

    return result; // 编译器可直接在返回位置构造 result（NRVO），否则可以移动它；这里没有返回局部对象的引用。
}

int main() {
    const Matrix left{{1, 2, 3}};
    const Matrix right{{4, 5, 6}};
    Matrix result = left + right;
    int& element = result[1]; // element 直接访问 result 的第二项，使用时 result 必须还在。

    // result 还在且元素存储没有失效，通过 element 写入就会改变 result 的第二项。
    element = 70;

    assert(result[0] == 5 && result[1] == 70 && result[2] == 9);
    assert(left[1] == 2);

    std::cout << "owned result=" << result[0] << ',' << result[1] << ',' << result[2] << '\n';
}
