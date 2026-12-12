// 对应《A Tour of C++》§14.1.2（The Early Years）；原书第 155 页。
// 说明构造/析构与异常逐步形成的 RAII；计数模拟资源占用，删除拷贝使用 C++11。

#include <cassert>
#include <iostream>
#include <stdexcept>

class Resource {
public:
    // 构造时登记一次资源占用；live_ 借用外部计数，计数必须比 Resource 活得更久。
    explicit Resource(int& live) : live_{live} { ++live_; }
    // 析构对应撤销占用；离开作用域和异常栈展开都会销毁已经完成构造的局部对象。
    ~Resource() { --live_; }
    // 删除拷贝，防止复制一个引用后出现两次析构却只登记一次的资源计数错误。
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
private:
    int& live_;
};

int main()
{
    // 计数先于 try 内的资源构造，资源析构后计数仍存在，可安全检查释放状态。
    int live = 0;
    try {
        Resource resource{live};
        assert(live == 1);
        // 异常从 try 传播到处理器前，resource 已析构；RAII 不要求手写每条错误路径的释放动作。
        throw std::runtime_error{"work failed"};
    } catch (const std::runtime_error& error) {
        std::cout << error.what() << '\n';
    }
    // 检查异常路径上的配对清理，而不是仅证明正常离开时会析构。
    assert(live == 0);
    std::cout << "live resources=" << live << '\n';
}
