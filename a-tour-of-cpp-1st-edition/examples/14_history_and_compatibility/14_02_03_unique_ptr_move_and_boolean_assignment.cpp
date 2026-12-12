// 对应《A Tour of C++》§14.2.3（Deprecated Features）；原书第 160 页。
// 运行 C++11 对历史弃用设施的替代写法；不用旧 auto_ptr、register 存储类说明符或 bool++。

#include <cassert>
#include <iostream>
#include <memory>
#include <utility>

int main()
{
    // 字符串字面量不能写入，const char* 只提供只读访问；它不负责释放字面量。
    const char* text = "read only";
    // 用 unique_ptr 管理唯一所有权，new 创建的 int 立即被资源句柄接管。
    // auto_ptr 在 C++11 弃用、C++17 移除；unique_ptr 用显式移动代替复制时转移所有权。
    // C++14 才加入 make_unique；当前示例保持 C++11 可用写法。
    std::unique_ptr<int> first{new int{7}};
    // 必须显式移动 unique_ptr，不能复制；移动后 first 保证为空，second 负责最终 delete。
    std::unique_ptr<int> second = std::move(first);
    bool ready = false;
    // 布尔状态用赋值明确表达，不使用 C++11 弃用、C++17 移除的 bool 自增。
    ready = true;
    // 检查源句柄为空、目标仍持有值及布尔赋值结果；不推测任意类型的移动后状态。
    assert(!first && *second == 7 && ready);
    std::cout << text << " value=" << *second
              << " ready=" << std::boolalpha << ready << '\n';
}
