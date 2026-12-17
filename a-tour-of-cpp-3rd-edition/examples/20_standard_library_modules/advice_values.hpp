/*
文件：examples/20_standard_library_modules/advice_values.hpp
示例：为宏可见性示例提供头文件
作用：定义值为 42 的宏和同值的 constexpr 常量，供 20_05 示例直接导入。
知识点：
  - 头文件保护宏防止同一份头文件被重复包含。
  - 这个宏用来演示导入行为；通常优先用 constexpr 写常量。
  - 本文件提供声明，没有 main，不能作为独立程序运行。
背景与标准：
对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
教学重点：直接导入头文件单元，仍能看见其中的预处理宏。
*/

#ifndef TOUR_ADVICE_VALUES_HPP
#define TOUR_ADVICE_VALUES_HPP

// 这个宏只用来演示头文件单元；通常优先用 constexpr 写常量。
#define TOUR_HEADER_UNIT_VALUE 42

// 用宏的值初始化这个常量；之后按有类型、有作用域的常量使用它。
inline constexpr int kAdviceValue = TOUR_HEADER_UNIT_VALUE;

#endif
