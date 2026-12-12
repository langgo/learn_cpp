// 对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
// 教学重点：从全局模块片段的头文件中，选择要导出的 using 声明。

module;
#include <algorithm>
#include <array>
#include <iostream>

// 应用模块使用自己的名称；std、std2022 等名称被保留。
export module tour_facilities;

export namespace tour {
    using std::array;
    using std::sort;
    using std::cout;
    // 输出字符和字符串还需要非成员重载，不能只导出 cout 对象。
    using std::operator<<;
}
