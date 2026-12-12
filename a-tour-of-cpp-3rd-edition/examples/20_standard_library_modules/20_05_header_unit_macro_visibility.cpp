// 对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
// 教学重点：直接导入头文件单元会引入宏，因此优先使用具名模块。

#include <cassert>
#include <iostream>

import "advice_values.hpp";

#ifndef TOUR_HEADER_UNIT_VALUE
#error a directly imported header unit must expose this macro
#endif

int main()
{
    // 宏在预处理时替换；constexpr 常量则遵循正常的类型与作用域规则。
    const int macro_value = TOUR_HEADER_UNIT_VALUE;
    assert(macro_value == kAdviceValue && kAdviceValue == 42);
    std::cout << "direct header-unit macro: " << macro_value << '\n';
    std::cout << "constexpr value: " << kAdviceValue << '\n';
}
