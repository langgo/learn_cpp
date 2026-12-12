// 对应《A Tour of C++》第三版 §3.4.2；书内第 39 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Matrix {
public:
    explicit Matrix(std::vector<int> values) : values_{std::move(values)} {}
    int& operator[](std::size_t index) { return values_.at(index); }
    const int& operator[](std::size_t index) const { return values_.at(index); }
    std::size_t size() const noexcept { return values_.size(); }
private:
    std::vector<int> values_; // 标准容器使对象具备拷贝和移动语义。
};

Matrix operator+(const Matrix& left, const Matrix& right) {
    if (left.size() != right.size()) throw std::invalid_argument{"matrix size"};
    std::vector<int> values(left.size());
    for (std::size_t i = 0; i < left.size(); ++i) values.at(i) = left[i] + right[i];
    Matrix result{std::move(values)};
    return result; // 可以进行 NRVO；未消除构造时可移动，避免返回局部对象引用。
}

int main() {
    const Matrix left{{1, 2, 3}};
    const Matrix right{{4, 5, 6}};
    Matrix result = left + right;
    int& element = result[1]; // 引用借用 result 中的元素，要求 result 仍然存活。
    element = 70;
    assert(result[0] == 5 && result[1] == 70 && result[2] == 9);
    assert(left[1] == 2);
    std::cout << "owned result=" << result[0] << ',' << result[1] << ',' << result[2] << '\n';
}
