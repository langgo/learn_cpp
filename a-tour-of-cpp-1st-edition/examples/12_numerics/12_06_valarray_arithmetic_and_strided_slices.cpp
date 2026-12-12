// 对应《A Tour of C++》§12.6（Vector Arithmetic）；原书第 138 页。
// 重点：用数值数组表达逐元素运算，保留原书浮点运算、表达式结果与跨步索引。

#include <cassert>
#include <cstddef>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <valarray>

int main()
{
    // 补齐原书调用数据：同长且至少八项，所有除数非零。
    std::valarray<double> left{1, 2, 3, 4, 5, 6, 7, 8};
    std::valarray<double> right{8, 7, 6, 5, 4, 3, 2, 1};
    // 保留原书 double、3.14 与三个算术操作；浮点除法不是整数截断。
    std::valarray<double> result = left * 3.14 + right / left;
    // result 已物化为独立数组，不随 right 的修改变化。
    right += left * 3.14;
    // 逐元素取绝对值；本例全部结果为有限正值。
    result = std::abs(result);
    // 下标不检查越界，遍历须限定在 size 以内。
    assert(result.size() == 8 && std::abs(result[0] - 11.14) < 1e-12);
    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t index = 0; index < result.size(); ++index) {
        std::cout << result[index] << ' ';
    }
    std::cout << '\n';
    // slice 参数为起点、项数、步长；索引 0、2 均有效。
    // 从索引 0 开始，每隔两项选一个，共两项。
    // 将切片物化为独立数组，不保留对 left 的代理引用。
    const std::valarray<double> selected = left[std::slice{0, 2, 2}];
    assert(selected.size() == 2);
    std::cout << "slice=" << selected[0] << ' ' << selected[1] << '\n';
    // 原书还读取 a2[7]；这里八项保证该下标有效。
    std::cout << "a2[7]=" << right[7] << '\n';
    // sum 归约整个 right；实际效率仍需测量。
    std::cout << "sum=" << right.sum() << '\n';
}
