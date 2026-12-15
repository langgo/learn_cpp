/*
文件：examples/17_numerics/17_06_valarray_elementwise_arithmetic_and_strides.cpp
示例：逐项计算数值数组，保存结果，再隔固定项数读取和修改
作用：对两个八元素数组执行缩放和逐项除法，读取修改后的第八项，再复制第二列并通过切片将源列清零。
知识点：
  - valarray 把对应元素分别计算；两个数组长度要相同，本例每项除数都不能为零。
  - 把计算结果保存进另一个 valarray，之后就不依赖临时表达式对象。
  - slice 指定从哪里开始、取多少项、每次跳多少项；给切片赋值会修改原数组。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.6；书页 233。
  重点：逐项计算数组，把结果保存下来，并隔固定项数访问元素。
*/

#include <cassert>

import std;

int main()
{
    // 两数组同长且除数非零；这里保留原书的 3.14 运算与第八项读取。
    std::valarray<double> left{1, 2, 3, 4, 5, 6, 7, 8};
    std::valarray<double> right{2, 4, 6, 8, 10, 12, 14, 16};

    // 库可能先返回描述计算的临时对象；这里把结果保存到独立的 valarray 中。
    std::valarray<double> result = left * 3.14 + right / left;
    right += left * 3.14;
    result = std::abs(result);

    // 下标从零开始，因此 7 对应第八项；这里数组有八项，访问满足范围前提。
    const double eighth = right[7];

    assert(result.size() == 8 && std::abs(eighth - 41.12) < 1e-12);

    std::cout << std::fixed << std::setprecision(2) << "result:";

    for (std::size_t index = 0; index < result.size(); ++index) std::cout << ' ' << result[index];

    std::cout << "\neighth=" << eighth << '\n';

    // 把数组看成按行排列的 2x4 表格，第二列在一维数组中的下标是 1 和 5。
    // column 复制了切片的两项值，接下来修改 left 不会改变它。
    const std::valarray<double> column = left[std::slice{1, 2, 4}];

    assert(column.size() == 2 && std::abs(column[0] - 2.0) < 1e-12);

    std::cout << "column=" << column[0] << ' ' << column[1] << '\n';

    // 切片赋值修改源数组，独立的 column 快照不随之改变。
    // 这里直接把 left 的第 2、6 项改为零；已经复制出的 column 不变。
    left[std::slice{1, 2, 4}] = 0.0;

    std::cout << "after slice assignment:";

    for (std::size_t index = 0; index < left.size(); ++index) std::cout << ' ' << left[index];

    std::cout << '\n';
}
