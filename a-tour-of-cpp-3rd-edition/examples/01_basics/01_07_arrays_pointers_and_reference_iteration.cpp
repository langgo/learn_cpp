/*
文件：examples/01_basics/01_07_arrays_pointers_and_reference_iteration.cpp
示例：数组元素别名与引用遍历
作用：用指针和引用访问同一个字符，再递增整数数组的元素、排序 vector 并求和。
知识点：
  - 指针和引用都可以访问同一对象，但指针赋值和引用赋值的作用不同。
  - 普通整数的范围 for 值变量是副本，引用变量直接访问原元素。
  - 可写引用参数能修改原容器，const 引用参数只能通过它读取。
背景与标准：
对应《A Tour of C++》第 3 版 §1.7，原书第 11–13 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

// 把调用者的 values 按升序排列；引用直接访问原容器，不复制容器，也不负责释放它。
void sort_values(std::vector<double>& values)
{
    std::sort(values.begin(), values.end());
}

// 读取调用者的容器并返回总和，空容器返回 0；不复制、不修改，也不负责释放容器。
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

    // reference 和 pointer 都访问 letters[3]；改完后，用 *pointer 读到的也是新值。
    reference = 'x';

    assert(*pointer == 'x');

    int values[]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // auto& 直接引用当前数组元素，++ 会修改原数组；如果改用 auto，只会修改副本。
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
