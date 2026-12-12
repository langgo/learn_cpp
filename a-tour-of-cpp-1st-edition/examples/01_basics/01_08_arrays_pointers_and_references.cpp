// 对应《A Tour of C++》§1.8，原书第 9–12 页。
// 来源说明：勘误补全：修正原书 count_x 的终止条件，增加固定数据和标准排序。
// 教学重点：数组、指针、引用与范围循环；字符串遍历保留原书意图并修正终止条件。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// 借用零终止字符数组，允许空指针；const 限制所指字符，局部指针本身仍可前移。
int count_x(const char* text, char target)
{
    // 先处理没有对象的情形，避免在检查字符串内容时解引用空指针。
    if (text == nullptr) {
        return 0;
    }
    int count{0};
    // 指针自增不会自动变成空指针；必须检查字符串终止字符。
    while (*text != '\0') {
        if (*text == target) {
            ++count;
        }
        // 指针递增移到数组中的下一个字符；调用者必须保证终止字符在有效数组内。
        ++text;
    }
    return count;
}

// 非常量引用使算法修改调用者的 vector；按值传入则只会排序副本。
void sort_values(std::vector<double>& values)
{
    // 迭代器表示半开区间 [begin, end)；end 指向尾后位置，不是最后一个元素。
    std::sort(values.begin(), values.end());
}

// 只读借用向量；求和不需要复制或修改原容器。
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
    // 这是六元素字符数组，下标范围为 0 到 5；没有终止零，不能当作 C 风格字符串遍历。
    char letters[6]{'a', 'b', 'a', 'c', 'd', 'e'};
    // & 取得第四个元素地址；pointer 只观察数组元素，不拥有数组。
    char* pointer{&letters[3]};
    // 引用绑定到同一元素，之后不可改绑；对 reference 赋值就是改该元素。
    char& reference{letters[3]};
    std::cout << "fourth = " << *pointer << '\n';
    reference = 'x';
    // 指针与引用指向同一元素，因此通过引用改写后，解引用指针也读到新值。
    assert(*pointer == 'x');
    // 省略数组边界，由十个初始化器推导长度；这不是可变长度数组。
    const int source[]{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int destination[10]{};
    // 两个数组都含十个元素；循环逐个复制，内置数组没有自动越界检查。
    for (int index{0}; index != 10; ++index) {
        destination[index] = source[index];
    }
    // auto& 绑定原元素，递增直接改变 destination 的内容。
    for (auto& value : destination) {
        ++value;
    }
    std::cout << "incremented:";
    // 这里按值取得整数副本，只用于显示；不会再次改变数组。
    for (auto value : destination) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
    std::vector<double> values{3, 1, 2};
    sort_values(values);
    assert(values.front() < values.back());
    std::cout << "sorted endpoints = " << values.front() << ',' << values.back()
              << ", sum = " << sum(values) << '\n';
    // 字符串字面量自带终止零；三个断言分别核对普通字符串、空指针与空字符串。
    assert(count_x("banana", 'a') == 3);
    assert(count_x(nullptr, 'a') == 0);
    assert(count_x("", 'a') == 0);
    std::cout << "a count = " << count_x("banana", 'a')
              << ", null count = " << count_x(nullptr, 'a') << '\n';
}
