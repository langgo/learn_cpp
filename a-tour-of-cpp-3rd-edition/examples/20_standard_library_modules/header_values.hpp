// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 教学重点：头文件单元中的声明与宏，在再导出时有不同规则。

#ifndef TOUR_HEADER_VALUES_HPP
#define TOUR_HEADER_VALUES_HPP

#define TOUR_HEADER_UNIT_NUMBER 7

namespace tour {
    inline int header_value()
    {
        return TOUR_HEADER_UNIT_NUMBER;
    }
}

#endif
