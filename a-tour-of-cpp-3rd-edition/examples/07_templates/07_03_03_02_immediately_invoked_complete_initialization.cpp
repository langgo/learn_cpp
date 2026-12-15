/*
文件：examples/07_templates/07_03_03_02_immediately_invoked_complete_initialization.cpp
示例：立即调用 Lambda 完成分支初始化
作用：按模式产生零值、范围副本、复制值或交替序列，直接初始化 const 结果。
知识点：
  - Lambda 先执行 switch 并返回完整序列，再用这个结果直接初始化 const 变量。
  - 所有 return 都要推导出同一个返回类型，否则 Lambda 无法编译。
  - 引用捕获在当前调用期间使用，未知模式和负数量显式拒绝。
背景与标准：
  对应《A Tour of C++》第三版 §7.3.3.2，书第 97 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：用 Lambda 初始化。
*/

#include <cassert>

import std;

enum class InitMode { zero, sequence, copy, pattern };

// zero/pattern 创建 count 个元素，sequence/copy 复制 source；返回序列有自己的元素。
// 所有模式都要求 count 非负；负数量或未知模式抛 invalid_argument。
std::vector<int> initialize(InitMode mode, int count, const std::vector<int>& source)
{
    if (count < 0) throw std::invalid_argument{"negative count"};

    // 每个分支都返回 vector<int>，所以编译器可以确定 Lambda 的返回类型。
    // 结果在分支完成后一次初始化，因此可以声明为 const，不需要先造空容器再赋值。
    const std::vector<int> result = [&] {
        switch (mode) {
        case InitMode::zero: return std::vector<int>(static_cast<std::size_t>(count));
        case InitMode::sequence: return std::vector<int>(source.begin(), source.end());

        // 这里返回 vector<int> 对象，会复制 source；不是把 source 的引用作为结果。
        case InitMode::copy: return source;
        case InitMode::pattern: {
            std::vector<int> values(static_cast<std::size_t>(count));
            for (std::size_t i = 0; i < values.size(); ++i)
                values[i] = static_cast<int>(i % 2);
            return values;
        }
        }

        throw std::invalid_argument{"unknown mode"};

    // 结尾的圆括号立即执行 Lambda；捕获引用不会留到外围局部对象失效之后。
    }();
    return result;
}

int main()
{
    const std::vector<int> source{7, 8};
    const auto zeros = initialize(InitMode::zero, 3, source);
    const auto sequence = initialize(InitMode::sequence, 0, source);
    const auto copy = initialize(InitMode::copy, 0, source);
    const auto pattern = initialize(InitMode::pattern, 4, source);

    assert(std::all_of(zeros.begin(), zeros.end(), [](int value) { return value == 0; }));
    assert(sequence == source && copy == source);
    assert((pattern == std::vector<int>{0, 1, 0, 1}));

    std::cout << "zero=" << zeros.size() << " sequence=" << sequence.size() << " copy=" << copy.size() << '\n';
    std::cout << "pattern:";
    for (int value : pattern) std::cout << ' ' << value;
    std::cout << '\n';
}
