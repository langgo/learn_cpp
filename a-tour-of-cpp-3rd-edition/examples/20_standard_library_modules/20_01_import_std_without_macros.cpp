/*
文件：examples/20_standard_library_modules/20_01_import_std_without_macros.cpp
示例：用 std 模块导入标准库声明
作用：导入 std 后，把 3、1、2 排好序并输出，同时检查 EOF 宏没有被导入。
知识点：
  - import std 一次提供容器、算法和格式化函数的声明。
  - 具名模块不会导入宏，所以这里不能直接使用 EOF。
  - 程序用返回码检查排序结果，不需要 assert 宏。
背景与标准：
对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
教学重点：真实标准库具名模块提供 std 名称，不导出预处理宏。
*/

// 导入一次 std，就能使用这里的容器、ranges 算法和格式化函数。
import std;

// EOF 是 <cstdio> 中的宏；只导入 std 时，这个宏应当不可见。
#ifdef EOF
#error import std must not export the EOF macro
#endif

int main()
{
    std::vector<int> values{3, 1, 2};

    // 把整个 vector 交给 ranges::sort，排序会直接修改其中的元素。
    std::ranges::sort(values);

    // 排序结果不对就返回 1，用返回码检查结果，不需要 assert 宏。
    if (values != std::vector<int>{1, 2, 3}) {
        return 1;
    }

    std::cout << std::format("sorted: {} {} {}\n", values[0], values[1], values[2]);
    std::cout << "EOF exported: false\n";
}
