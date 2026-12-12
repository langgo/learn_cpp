// 对应《A Tour of C++》第 3 版 §1.7，原书第 11–13 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

void sort_values(std::vector<double>& values)
{
    // 非常量引用避免复制；排序修改调用者的序列。
    std::sort(values.begin(), values.end());
}

double sum(const std::vector<double>& values)
{
    double result{0};
    for (double value : values) { result += value; }
    return result;
}

int main()
{
    char letters[6]{'a', 'b', 'c', 'd', 'e', 'f'};
    char* pointer{&letters[3]};
    char& reference{letters[3]};
    std::cout << "fourth = " << *pointer << '\n';
    reference = 'x';
    assert(*pointer == 'x');
    int values[]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    // 以引用作为循环变量，修改的是原元素，而非复制出的局部整数。
    for (auto& value : values) { ++value; }
    std::cout << "incremented:";
    for (int index{0}; index != 10; ++index) { std::cout << ' ' << values[index]; }
    std::cout << "\nlist:";
    for (int value : {10, 21, 32, 43, 54, 65}) { std::cout << ' ' << value; }
    std::vector<double> sequence{3, 1, 2};
    sort_values(sequence);
    std::cout << "\nsorted:";
    for (double value : sequence) { std::cout << ' ' << value; }
    std::cout << ", sum = " << sum(sequence) << '\n';
}
