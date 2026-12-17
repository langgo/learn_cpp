/*
文件：examples/20_standard_library_modules/20_04_header_unit_reexport.cpp
示例：通过模块使用头文件单元中的函数
作用：导入 tour_header 后调用 header_value 得到 7，并检查头文件里的宏没有被一并导出。
知识点：
  - 头文件单元先编译好，再由 tour_header 把声明提供给导入者。
  - 函数可以调用，但经过具名模块再导出后，头文件里的宏不可见。
  - 需要先构建模块和头文件单元，再编译这个程序。
背景与标准：
对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
教学重点：具名模块再导出头文件单元时，保留声明而不导出宏。
*/

#include <cassert>
#include <iostream>

// 模块把函数声明提供给调用者；函数体中使用的宏在构建头文件单元时就已展开。
import tour_header;

#ifdef TOUR_HEADER_UNIT_NUMBER
#error a named module must not export a header unit macro
#endif

int main()
{
    const int value = tour::header_value();

    assert(value == 7);

    std::cout << "reexported value: " << value << '\n';
    std::cout << "reexported macro: false\n";
}
