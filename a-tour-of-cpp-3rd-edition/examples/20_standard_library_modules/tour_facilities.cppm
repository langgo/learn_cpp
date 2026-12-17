/*
文件：examples/20_standard_library_modules/tour_facilities.cppm
示例：定义一个只导出选定名称的模块
作用：定义 tour_facilities，把 std::array、sort、cout 和输出运算符放到导出的 tour 命名空间中。
知识点：
  - 标准头文件先在全局模块片段处理，保留声明原有的归属。
  - 导入者只能使用本模块明确导出的声明。
  - 这是模块接口，没有 main，要先编译它再编译使用者。
背景与标准：
对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
教学重点：从全局模块片段的头文件中选择名称，用 using 声明导出。
*/

// 先在全局模块片段处理标准头文件，让这些声明保留原有归属，不属于应用模块。
module;
#include <algorithm>
#include <array>
#include <iostream>

// 应用模块要使用自己的名称；std、std2022 等名称留给标准库实现使用。
export module tour_facilities;

// 只有这里明确导出的声明，使用者导入模块后才能看到。
export namespace tour {
    using std::array;
    using std::sort;
    using std::cout;

    // 输出字符和字符串还要用到非成员 operator<<；只导出 cout 对象不够。
    using std::operator<<;
}
