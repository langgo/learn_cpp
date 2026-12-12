// 对应《A Tour of C++》§13.4（Returning Results）；原书第 144 页。
// 把只读输入与结果位置分开；引用和指针都不自动管理所指对象。

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>

// result 必须指向仍存在、可写的 double；const 输入也不得被其他别名并发修改。
void sum_values(const std::vector<double>& values, double* result)
{
    // 结果写入调用方给出的存储，属于输出参数；它不会自动获得同步保护。
    *result = std::accumulate(values.begin(), values.end(), 0.0);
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

class Sum {
public:
    Sum(const std::vector<double>& values, double* result)
        : values_{values}, result_{result} {}
    void operator()() const { sum_values(values_, result_); }
private:
    // 函数对象只保存输入引用和输出指针，二者都必须活到任务完成。
    const std::vector<double>& values_;
    double* result_;
};

int main()
{
    const std::vector<double> first{1, 2, 3};
    const std::vector<double> second{4, 5};
    // 两个结果各自有独立存储并先初始化，任务与主线程通过等待确定访问时机。
    double first_result = 0;
    double second_result = 0;
    // cref 让 thread 保留只读引用，另一个参数传入结果地址，不复制整个输入容器。
    std::thread first_worker{sum_values, std::cref(first), &first_result};
    JoinThread first_guard{first_worker};
    // 两条任务分别读独立输入，并写独立的 double 输出位置。
    std::thread second_worker{Sum{second, &second_result}};
    JoinThread second_guard{second_worker};
    first_worker.join();
    second_worker.join();
    // 第二次 join 后两个结果均可读取；后文 future 可替代这种输出参数接口。
    assert(std::abs(first_result - 6.0) < 1e-12 && std::abs(second_result - 9.0) < 1e-12);
    std::cout << first_result << ' ' << second_result << '\n';
}
