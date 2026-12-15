/*
文件：examples/16_utilities/16_01_small_utilities_composed_in_validation.cpp
示例：组合秒数、上下限和函数，检查输入是否在区间内
作用：保存 2 到 5 秒的闭区间，把判定封装为函数对象，检验 3 秒被接受而 8 秒被拒绝。
知识点：
  - chrono::seconds 把单位固定为秒，比较时两边都按秒计算。
  - lambda 把 limit 复制进自己内部，原 limit 销毁后仍能使用这份副本。
  - function 固定参数和返回类型，可以把具体类型不同的 lambda 放进去。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.1（Introduction）；书页 213。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

int main()
{
    auto limit = std::make_pair(std::chrono::seconds{2}, std::chrono::seconds{5});

    // lambda 内部保存了一份 limit，即使原二元组销毁，这份区间仍能使用。
    std::function<bool(std::chrono::seconds)> accepts = [limit](auto duration) {
        return limit.first <= duration && duration <= limit.second;
    }; // 把秒数、区间和函数放在一起，就能判断输入是否在范围内。

    assert(accepts(std::chrono::seconds{3}) && !accepts(std::chrono::seconds{8}));

    std::cout << "3s=" << accepts(std::chrono::seconds{3})
              << " 8s=" << accepts(std::chrono::seconds{8}) << '\n';
}
