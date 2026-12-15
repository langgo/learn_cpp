/*
文件：examples/20_standard_library_modules/tour_header.cppm
示例：通过具名模块提供头文件单元的声明
作用：定义 tour_header，把已编译的 header_values.hpp 中的声明提供给 20_04 示例。
知识点：
  - export import 让导入者也能使用被导入的声明。
  - 具名模块不会把头文件里的宏继续传给使用者。
  - 这是模块接口，没有 main；构建时需要匹配的 BMI。
背景与标准：
对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
教学重点：再导出已预编译的头文件单元，避免重写其全部接口。
*/

// 使用者要按这里的模块名导入；编译器不会根据文件名自动确定模块名。
export module tour_header;

// 让导入者也能使用头文件单元里的声明，但头文件中的宏不会传过去。
export import "header_values.hpp";
