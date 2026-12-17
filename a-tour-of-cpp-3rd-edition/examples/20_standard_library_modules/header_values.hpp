/*
文件：examples/20_standard_library_modules/header_values.hpp
示例：为再导出示例提供函数和宏
作用：用值为 7 的宏定义 header_value 函数，由 tour_header 模块提供给调用者。
知识点：
  - 宏在编译函数体时就已展开，调用函数时不用再看到这个宏。
  - 函数声明可通过具名模块提供，头文件里的宏不会一起提供。
  - 本文件提供声明，没有 main，需要与使用它的程序一起构建。
背景与标准：
对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
教学重点：头文件单元中的声明与宏，在再导出时有不同规则。
*/

#ifndef TOUR_HEADER_VALUES_HPP
#define TOUR_HEADER_VALUES_HPP

#define TOUR_HEADER_UNIT_NUMBER 7

namespace tour {
    // 返回编译头文件单元时由宏确定的整数；调用者不用再看到宏定义。
    inline int header_value()
    {
        return TOUR_HEADER_UNIT_NUMBER;
    }
}

#endif
