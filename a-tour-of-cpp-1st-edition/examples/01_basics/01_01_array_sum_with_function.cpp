// 对应《A Tour of C++》§1.1，原书第 1 页。
// 来源说明：补充示例：原书该节没有求和程序，代码用于说明过程式组织。
// 教学重点：过程式组织：把数组求和封装成函数，区分数据、计算与调用入口。

#include <cassert>
#include <iostream>

// const int* 允许移动指针，但不允许通过它修改元素；size 单独说明可读元素数量。
// 调用者保证 size 非负，且访问范围内的元素有效；函数不拥有或释放数组。
int sum(const int* values, int size)
{
    // 用零初始化局部累加器；每次调用都有独立的 result。
    int result{0};
    // 索引只在这个循环的作用域内可见；条件限制下标在 [0, size) 内。
    for (int index{0}; index < size; ++index) {
        result += values[index];
    }
    return result;
}

int main()
{
    // 根据初始化列表推导数组长度，得到三个元素；const 防止修改原始数据。
    const int values[]{1, 2, 3};
    // 传参时数组转换为首元素指针；函数不能仅凭这个指针得知数组长度。
    const int total{sum(values, 3)};
    // 用确定的整数结果检查返回值，输出只用于展示。
    assert(total == 6);
    std::cout << "sum = " << total << '\n';
}
