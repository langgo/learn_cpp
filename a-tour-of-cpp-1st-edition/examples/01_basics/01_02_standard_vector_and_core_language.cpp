// 对应《A Tour of C++》§1.2，原书第 1–2 页。
// 来源说明：补充示例：原书该节没有完整程序，代码用于组合核心语言与标准库。
// 教学重点：核心语言与标准库共同组成程序；此源文件可先编译为目标文件，再链接。

#include <cassert>
#include <iostream>
// 头文件提供 vector 的声明；容器操作由标准库实现。
#include <vector>

// 通过常量引用借用调用者的容器，不复制整个 vector，也不通过该接口修改元素。
int total(const std::vector<int>& values)
{
    int result{0};
    // 范围循环按值取得每个整数；value 是元素副本，循环只读取容器。
    for (int value : values) {
        result += value;
    }
    return result;
}

int main()
{
    // 容器属于标准库；int、循环和函数属于核心语言。
    // 花括号按元素列表初始化：创建三个元素，而不是创建长度为 2 的容器。
    const std::vector<int> values{2, 3, 5};
    const int result{total(values)};
    // 检查核心语言的循环与标准库容器组合得到的整数求和结果。
    assert(result == 10);
    // std:: 限定标准库名字；size() 返回容器实际保存的元素数。
    std::cout << "elements = " << values.size() << '\n';
    std::cout << "total = " << result << '\n';
}
