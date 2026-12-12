// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 教学重点：具名模块再导出头文件单元时，保留声明而不导出宏。

#include <cassert>
#include <iostream>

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
