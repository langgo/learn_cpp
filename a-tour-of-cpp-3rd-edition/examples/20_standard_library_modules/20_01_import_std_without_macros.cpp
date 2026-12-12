// 对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
// 教学重点：真实标准库具名模块提供 std 名称，不导出预处理宏。

import std;

// EOF 是 <cstdio> 的宏；单独导入 std 不应使它可见。
#ifdef EOF
#error import std must not export the EOF macro
#endif

int main()
{
    std::vector<int> values{3, 1, 2};
    // 同一次导入提供容器、ranges 算法和格式化函数的声明。
    std::ranges::sort(values);
    if (values != std::vector<int>{1, 2, 3}) {
        return 1;
    }
    std::cout << std::format("sorted: {} {} {}\n", values[0], values[1], values[2]);
    std::cout << "EOF exported: false\n";
}
