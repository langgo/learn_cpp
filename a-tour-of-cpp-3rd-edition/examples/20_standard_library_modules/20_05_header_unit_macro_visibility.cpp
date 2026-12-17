/*
文件：examples/20_standard_library_modules/20_05_header_unit_macro_visibility.cpp
示例：检查直接导入头文件单元时的宏可见性
作用：直接导入 advice_values.hpp，读取值为 42 的宏，并与 constexpr 常量比较。
知识点：
  - 直接导入头文件单元时，其中的宏会变得可见。
  - 宏先被替换为代码，constexpr 常量按类型和作用域规则使用。
  - 两者的数值相同，使用方式和编译规则仍不同。
背景与标准：
对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
教学重点：直接导入头文件单元会引入宏，因此优先使用具名模块。
*/

#include <cassert>
#include <iostream>

import "advice_values.hpp";

#ifndef TOUR_HEADER_UNIT_VALUE
#error a directly imported header unit must expose this macro
#endif

int main()
{
    // 宏先被替换成代码；constexpr 常量有自己的类型和作用域。
    // 这个宏名会被替换成整数 42；宏名本身不是一个有类型的变量。
    const int macro_value = TOUR_HEADER_UNIT_VALUE;

    assert(macro_value == kAdviceValue && kAdviceValue == 42);

    std::cout << "direct header-unit macro: " << macro_value << '\n';
    std::cout << "constexpr value: " << kAdviceValue << '\n';
}
