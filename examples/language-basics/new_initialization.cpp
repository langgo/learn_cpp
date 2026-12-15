// 教学补充：new 创建单个 double 和 double 数组时的初始化。
// 最低标准：C++11（new 的花括号初始化）；默认按 C++23 验证。

#include <iostream>

int main()
{
    double* one = new double{3.5};
    std::cout << "one = " << *one << '\n';
    delete one;

    double* zero = new double{};
    std::cout << "zero = " << *zero << '\n';
    delete zero;

    const int size{3};
    // size 已知为正；[] 指定元素数量，尾部 {} 把各 double 值初始化为零。
    double* array = new double[static_cast<unsigned>(size)]{};
    std::cout << "array =";
    for (int i = 0; i < size; ++i) {
        std::cout << ' ' << array[i];
    }
    std::cout << '\n';
    delete[] array;

    // 只给出前两个初值；剩余 double 元素初始化为零。
    double* partial = new double[4]{1.5, 2.5};
    std::cout << "partial =";
    for (int i = 0; i < 4; ++i) {
        std::cout << ' ' << partial[i];
    }
    std::cout << '\n';
    delete[] partial;
}
