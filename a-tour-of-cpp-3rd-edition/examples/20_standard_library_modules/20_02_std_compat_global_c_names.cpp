// 对应《A Tour of C++》第 3 版 §A.2；原书第 278 页，PDF 第 291 页。
// 教学重点：使用实现提供的 std.compat，同时获得 std 和全局 C 名称。

import std.compat;

// std.compat 是具名模块，也不导出 C 头文件中的宏。
#ifdef EOF
#error import std.compat must not export the EOF macro
#endif

int main()
{
    // ::printf 来自兼容模块；负返回值表示输出失败。
    const int written = ::printf("global printf: %d\n", 42);
    if (written < 0) {
        return 1;
    }
    std::vector<int> values{1, 2, 3};
    // std.compat 再导出 std；无需再写 import std。
    std::cout << "std vector size: " << values.size() << '\n';
    // 全局数学函数名也可用于迁移旧代码；不对浮点精确相等作断言。
    std::cout << "global sqrt: " << ::sqrt(81.0) << '\n';
    std::cout << "EOF exported: false\n";
}
