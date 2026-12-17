/*
文件：examples/18_concurrency/18_02_01_reference_arguments_and_function_objects.cpp
示例：让两个线程修改各自的容器
作用：启动两个 jthread，分别把 first 的元素乘二、把 second 的元素加一；等两个线程结束后检查结果。
知识点：
  - std::ref 让线程使用原容器，不复制容器。
  - 函数对象保存容器引用，只使用容器，不负责释放它。
  - jthread 析构时等待线程结束；被引用的容器在这之前不能销毁。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.2.1（Passing Arguments）；原书第 239 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 直接把 values 的元素乘二，不复制容器；函数结束前容器不能销毁，其他线程不能同时读写这些元素。
void double_values(std::vector<int>& values)
{
    for (int& value : values) value *= 2;
}

// 这个对象引用已有容器，每次调用给元素加一；复制对象不复制容器，也不会延长容器的生命周期。
// 调用结束前容器必须仍然存在；修改元素时，其他线程不能同时读写这些元素。
struct Increment {
    std::vector<int>& values;

    void operator()() const { for (int& value : values) ++value; }
};

int main()
{
    std::vector<int> first{1, 2, 3};
    std::vector<int> second{10, 11};
    {
        // 线程默认复制参数；std::ref 让它直接修改原来的 first。
        std::jthread worker1{double_values, std::ref(first)};
        std::jthread worker2{Increment{second}};

        // 两个线程各改一个容器；容器先于线程创建，线程结束后才销毁。
    }

    // 两个 jthread 都已等待线程结束，现在主线程可以读取修改后的容器。
    assert((first == std::vector<int>{2, 4, 6}));
    assert((second == std::vector<int>{11, 12}));

    std::cout << "first:";
    for (int value : first) std::cout << ' ' << value;
    std::cout << "\nsecond:";
    for (int value : second) std::cout << ' ' << value;
    std::cout << '\n';
}
