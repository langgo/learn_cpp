/*
文件：examples/19_history_and_compatibility/19_01_02_constructors_destructors_and_exception_cleanup.cpp
示例：抛出异常时，局部对象仍会析构
作用：构造 Resource 时把活动计数加一，然后抛出异常；栈展开调用析构，把计数减回零。
知识点：
  - 让对象负责清理资源，正常退出和异常退出都执行析构，这就是 RAII。
  - 异常离开函数时，已经构造完成的局部对象会被销毁。
  - 禁止复制，避免两个对象对同一次登记都执行减计数。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.1.2（The Early Years）；原书第 257 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

// Resource 把活动对象登记在已有的 active 上：创建时加一，销毁时减一，抛异常离开时也会减一。计数器必须比 Resource 活得久。
// 不能复制 Resource，否则两个对象可能对同一次创建都执行减计数。
class Resource {
public:
    explicit Resource(int& active) : active_{active} { ++active_; }

    ~Resource() { --active_; }

    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;

private:
    int& active_;
};

// 创建局部 Resource 后抛异常，离开函数时自动析构；active 在调用期间必须还在，异常交给调用者处理。
void operation(int& active)
{
    Resource resource{active};
    throw std::runtime_error{"operation failed"};
}

int main()
{
    int active = 0;
    bool caught = false;
    try { operation(active); }
    catch (const std::runtime_error&) { caught = true; }

    // 外层已经 catch 到异常，operation 中的局部 Resource 也已销毁，所以计数回到零。
    assert(caught && active == 0);

    std::cout << "caught=" << std::boolalpha << caught << " active=" << active << '\n';
}
