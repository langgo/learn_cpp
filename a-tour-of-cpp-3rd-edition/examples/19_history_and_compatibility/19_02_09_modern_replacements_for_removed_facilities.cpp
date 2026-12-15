/*
文件：examples/19_history_and_compatibility/19_02_09_modern_replacements_for_removed_facilities.cpp
示例：替换已移除的旧接口，明确谁释放对象
作用：用 unique_ptr 管理值为 42 的 Resource；lambda 保存偏移量 1，invoke 调用它得到 43。
知识点：
  - C++11 的 unique_ptr 由一个指针负责释放，移动时转交这个责任。
  - auto_ptr 和旧绑定适配器在 C++17 被移除；make_unique 从 C++14 提供。
  - lambda 保存局部计算需要的数据，C++17 invoke 统一调用不同可调用对象。
  - string 保存并管理文本，不把字符串字面量当作可写字符数组。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.9（Removed and Deprecated Features）；原书第 267 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。
*/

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
    auto owner = std::make_unique<Resource>(42); // 用 unique_ptr 代替 auto_ptr，由 owner 负责释放 Resource。
    const std::string text = "answer"; // 用 string 保存文本，不把只读字面量当成可写 char*。
    auto add = [offset = 1](int value) { return value + offset; }; // lambda 保存 offset，代替旧式绑定适配器。

    // invoke 在当前线程调用 lambda；offset 已复制进去，即使 owner 销毁，这个 offset 仍然存在。
    const int result = std::invoke(add, owner->value());

    assert(result == 43 && text == "answer");

    std::cout << text << '=' << result << '\n';
}
