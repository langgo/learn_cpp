// 对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
// 教学重点：直接导入头文件单元，仍能看见其中的预处理宏。

#ifndef TOUR_ADVICE_VALUES_HPP
#define TOUR_ADVICE_VALUES_HPP

// 此宏只为演示头文件单元的行为；普通常量优先用 constexpr。
#define TOUR_HEADER_UNIT_VALUE 42

inline constexpr int kAdviceValue = TOUR_HEADER_UNIT_VALUE;

#endif
