// 对应《A Tour of C++》§14.5（Advice）；原书第 168 页。
// 综合原书现代化建议：构造不变式、RAII、容器与算法、移动所有权以及异常。

#include <cassert>
#include <iostream>
#include <memory>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

class Batch {
public:
    // 按值接收容器，使调用者可复制或移动输入；成员从参数移动取得元素，避免再复制一遍。
    explicit Batch(std::vector<int> values) : values_{std::move(values)}
    {
        // 构造完成的 Batch 必须非空；违反不变式时抛异常，已构造的 vector 成员自动析构。
        if (values_.empty()) throw std::invalid_argument{"empty batch"};
    }
    // 只读查询用标准算法表达，初值 0 规定整数累加；不暴露内部容器的可写引用。
    int sum() const { return std::accumulate(values_.begin(), values_.end(), 0); }
private:
    std::vector<int> values_;
};

int main()
{
    // new 结果立即交给唯一所有者，Batch 构造若抛异常，new 表达式自动释放已分配存储。
    // 这是 C++11 可用写法；C++14 可用 make_unique 在创建对象时直接取得资源句柄。
    std::unique_ptr<Batch> first{new Batch{{1, 2, 3}}};
    // 转移的是 unique_ptr 的所有权，Batch 对象本身不因该操作被复制或移动。
    auto owner = std::move(first);
    // unique_ptr 的源句柄保证变空；不要据此断言前面被移动的任意 vector 参数也必须为空。
    assert(!first && owner->sum() == 6);
    std::cout << "sum=" << owner->sum() << '\n';
    try {
        // 空输入触发构造不变式检查；调用者用异常处理器接收本地无法建立对象的错误。
        Batch invalid{std::vector<int>{}};
        // 如果空对象意外构造成功，用非零退出标记验证失败；正确行为应到达异常处理器。
        return 1;
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
}
