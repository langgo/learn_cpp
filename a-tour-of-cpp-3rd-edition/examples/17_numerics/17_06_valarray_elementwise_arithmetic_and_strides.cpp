// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.6；书页 233。
// 重点：数值数组逐元素运算，物化结果和跨步访问。
#include <cassert>
import std;

int main()
{
    // 两数组同长且除数非零；这里保留原书的 3.14 运算与第八项读取。
    std::valarray<double> left{1, 2, 3, 4, 5, 6, 7, 8};
    std::valarray<double> right{2, 4, 6, 8, 10, 12, 14, 16};
    // 实现可采用表达式代理；显式物化为独立 valarray 值。
    std::valarray<double> result = left * 3.14 + right / left;
    right += left * 3.14;
    result = std::abs(result);
    const double eighth = right[7];
    assert(result.size() == 8 && std::abs(eighth - 41.12) < 1e-12);
    std::cout << std::fixed << std::setprecision(2) << "result:";
    for (std::size_t index = 0; index < result.size(); ++index) std::cout << ' ' << result[index];
    std::cout << "\neighth=" << eighth << '\n';
    // 按二维 2x4 行优先布局理解一维数组；取第二列的索引 1、5。
    const std::valarray<double> column = left[std::slice{1, 2, 4}];
    assert(column.size() == 2 && std::abs(column[0] - 2.0) < 1e-12);
    std::cout << "column=" << column[0] << ' ' << column[1] << '\n';
    // 切片赋值修改源数组，独立的 column 快照不随之改变。
    left[std::slice{1, 2, 4}] = 0.0;
    std::cout << "after slice assignment:";
    for (std::size_t index = 0; index < left.size(); ++index) std::cout << ' ' << left[index];
    std::cout << '\n';
}
