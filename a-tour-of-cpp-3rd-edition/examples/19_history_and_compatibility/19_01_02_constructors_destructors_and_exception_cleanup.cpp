// 对应《A Tour of C++》第 3 版 §19.1.2（The Early Years）；原书第 257 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

class Resource {
public:
    explicit Resource(int& active) : active_{active} { ++active_; }
    ~Resource() { --active_; } // 异常展开时也会销毁局部对象。
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
private:
    int& active_;
};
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
    assert(caught && active == 0);
    std::cout << "caught=" << std::boolalpha << caught << " active=" << active << '\n';
}
