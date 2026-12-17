/*
文件：examples/09_standard_library/09_02_representative_library_components.cpp
示例：把几个标准库类型一起使用
作用：读取 unique_ptr 管理的三个整数并求和，再输出复数模的平方与毫秒数。
知识点：
  - unique_ptr 负责销毁 vector；span 只读取其中的元素，不负责释放，读取时 vector 必须还在。
  - optional 可以没有值；本例先放入 0，所以能够解引用并累加。
  - norm 求复数模的平方；秒和毫秒相加后，结果统一用毫秒计数。
背景与标准：
  对应《A Tour of C++》第三版 §9.2；原书第 120—121 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    auto owner = std::make_unique<std::vector<int>>(std::initializer_list<int>{2, 4, 6});

    // span 直接读取 owner 中的整数，不复制或释放；读取期间 owner 管理的 vector 必须还在。
    std::span<const int> view{*owner};

    // sum 一开始就保存 0，所以能用 *sum 累加；空 optional 不能这样解引用。
    std::optional<int> sum{0};
    for (int value : view) *sum += value;
    const std::complex<double> number{3, 4};
    using namespace std::chrono_literals;

    // 2 秒加 500 毫秒后，结果按毫秒计数，count() 就是 2500。
    const auto duration = 2s + 500ms;

    assert(sum.value() == 12 && duration.count() == 2500);

    std::cout << "sum: " << *sum << "; norm: " << std::norm(number)
              << "; milliseconds: " << duration.count() << '\n';
}
