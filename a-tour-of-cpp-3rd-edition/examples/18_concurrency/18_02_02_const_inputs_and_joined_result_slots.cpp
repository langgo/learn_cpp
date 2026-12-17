/*
文件：examples/18_concurrency/18_02_02_const_inputs_and_joined_result_slots.cpp
示例：读取输入，把求和结果写入各自的结果变量
作用：用函数、函数对象和 lambda 启动三个求和线程，分别把 6、9、13 写入三个结果变量。
知识点：
  - cref 让任务只读原容器，不复制输入。
  - 三个线程各写一个结果变量，不会同时修改同一变量。
  - join 等待线程结束，并保证主线程能读到线程写入的结果。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.2.2（Returning Results）；原书第 240 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 读取原来的 values，把求和结果写入 result 指向的变量；函数结束前，输入和结果变量都不能销毁。
// result 必须指向有效 int，每次相加都不能超出 int 范围；多个线程不能同时改输入或同一个结果变量。
void sum_values(const std::vector<int>& values, int* result)
{
    *result = std::accumulate(values.begin(), values.end(), 0);
}

// 保存输入的引用和结果地址，只使用它们，不负责释放；每次 operator() 结束前这些对象都必须还在。
// 复制出的对象仍指向同一个结果变量；多个线程不能同时写这个变量，也不能边读边改输入。
class SumValues {
public:
    SumValues(const std::vector<int>& values, int* result)
        : values_{values}, result_{result} {}
    void operator()() const { sum_values(values_, result_); }

private:
    const std::vector<int>& values_;
    int* result_;
};

int main()
{
    const std::vector<int> first{1, 2, 3};
    const std::vector<int> second{4, 5};
    const std::vector<int> third{6, 7};

    // 先创建输入和结果变量，再创建线程；等线程结束后才销毁这些变量。
    int result1 = 0;
    int result2 = 0;
    int result3 = 0;
    {
        // 每个线程只读输入，把求和结果写进自己的结果变量。
        std::jthread worker1{sum_values, std::cref(first), &result1};
        std::jthread worker2{SumValues{second, &result2}};
        std::jthread worker3{[&] { sum_values(third, &result3); }};
    } // 等三个线程全部结束后，才能读取结果变量。

    assert(result1 == 6 && result2 == 9 && result3 == 13);

    std::cout << result1 << ' ' << result2 << ' ' << result3 << '\n';
}
