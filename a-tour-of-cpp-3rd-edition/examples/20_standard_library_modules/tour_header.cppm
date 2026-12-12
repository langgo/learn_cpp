// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 教学重点：再导出已预编译的头文件单元，避免重写其全部接口。

export module tour_header;

// 再导出声明，但具名模块不会把头文件中的宏交给使用者。
export import "header_values.hpp";
