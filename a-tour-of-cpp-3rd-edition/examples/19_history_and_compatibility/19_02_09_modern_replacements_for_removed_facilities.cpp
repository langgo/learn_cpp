// 对应《A Tour of C++》第 3 版 §19.2.9（Removed and Deprecated Features）；原书第 267 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

class Resource {
public:
    explicit Resource(int value) : value_{value} {}
    ~Resource() = default;
    Resource(const Resource&) = delete;
    Resource& operator=(const Resource&) = delete;
    int value() const noexcept { return value_; }
private:
    int value_;
};
int main()
{
    auto owner = std::make_unique<Resource>(42); // 用显式独占所有权取代 auto_ptr。
    const std::string text = "answer"; // 不把字符串字面量赋给可写 char*。
    auto add = [offset = 1](int value) { return value + offset; }; // 取代旧绑定适配器。
    const int result = std::invoke(add, owner->value());
    assert(result == 43 && text == "answer");
    std::cout << text << '=' << result << '\n';
}
