/*
文件：examples/19_history_and_compatibility/19_02_03_cpp17_structured_bindings_and_fold_expressions.cpp
示例：用 C++17 分解 pair、展开加法并直接构造结果
作用：从 pair 取出 2、3，用折叠表达式加上 4 得到 9；返回 Result 时不调用拷贝或移动构造。
知识点：
  - 结构化绑定取出 pair 的两个成员；类模板实参推导省去显式模板参数。
  - 折叠表达式以 0 结束，因此参数包为空时也能得到 0。
  - C++17 保证同类型纯右值直接构造结果，这不依赖可选的 NRVO。
  - 在 if 中声明的 total 只在整个 if 语句里可用。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.3（C++17 Language Features）；原书第 264 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 从右侧的 0 开始展开加法；没有参数时结果就是 0，这是一种右折叠。
template<class... Values>
constexpr auto sum(Values... values) { return (values + ... + 0); }

// Result 不能复制也不能移动，用它检查 C++17 是否直接构造返回结果。
struct Result {
    Result() = default;

    Result(const Result&) = delete;

    Result(Result&&) = delete;
    int value = 42;
};

// 返回 Result{} 这个同类型纯右值；C++17 直接创建最终结果对象，不依赖可选的 NRVO。
Result make_result() { return Result{}; }

int main()
{
    auto [first, second] = std::pair{2, 3};

    // 函数返回同类型纯右值 Result{}，这里直接构造 result；即使删除拷贝和移动构造也能编译。
    Result result = make_result();
    if (const int total = sum(first, second, 4); total == 9) {
        assert(result.value == 42);
        std::cout << "fold_sum=" << total << " direct_result=" << result.value << '\n';
    } else return 1;
}
