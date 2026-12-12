// 对应《A Tour of C++》§13.3（Passing Arguments）；原书第 143 页。
// 对比线程参数的引用传递与拥有副本的函数对象。

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <thread>
#include <vector>

void double_values(std::vector<double>& values)
{
    // 元素使用非 const 引用，修改的是传入容器内的元素。
    for (double& value : values) value *= 2;
}

class JoinThread {
public:
    explicit JoinThread(std::thread& worker) : worker_{worker} {}
    ~JoinThread() { if (worker_.joinable()) worker_.join(); }
    JoinThread(const JoinThread&) = delete;
    JoinThread& operator=(const JoinThread&) = delete;
private:
    std::thread& worker_;
};

// 原书 F 保存引用：两个并发任务分别借用不同的容器。
struct DoubleReference {
    std::vector<double>& values;
    void operator()() { double_values(values); }
};

// 成员是容器本身，拥有自己的元素；它不同于保存 vector 引用的函数对象。
struct DoubleCopy {
    std::vector<double> values;
    void operator()() { double_values(values); }
};

int main()
{
    std::vector<double> original{1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<double> second{10, 11, 12, 13, 14};
    // std::ref 保留 original 的引用；任务期间主线程不读取或修改它。
    std::thread reference_worker{double_values, std::ref(original)};
    JoinThread reference_guard{reference_worker};
    std::thread second_worker{DoubleReference{second}};
    JoinThread second_guard{second_worker};
    // join 两个任务后再读取；任务引用的容器互不重叠。
    reference_worker.join();
    second_worker.join();
    // DoubleCopy{original} 先复制容器，线程保存这个可调用对象；只修改副本。
    // 原书两个引用任务均已等待完成，再执行副本任务，复制与写入不发生冲突。
    std::thread copy_worker{DoubleCopy{original}};
    copy_worker.join();
    // 第一条任务把元素加倍，第二条任务不写回原对象；断言检查这两个传递方式的差别。
    assert(original.size() == 9 && second.size() == 5);
    assert(std::abs(original[0] - 2.0) < 1e-12 && std::abs(original[2] - 6.0) < 1e-12);
    std::cout << "original:";
    for (double value : original) std::cout << ' ' << value;
    std::cout << '\n';
    std::cout << "second:";
    for (double value : second) std::cout << ' ' << value;
    std::cout << '\n';
}
