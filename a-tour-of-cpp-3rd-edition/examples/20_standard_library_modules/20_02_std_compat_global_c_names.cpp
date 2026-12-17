/*
文件：examples/20_standard_library_modules/20_02_std_compat_global_c_names.cpp
示例：用 std.compat 兼容旧代码中的 C 名称
作用：导入 std.compat 后调用全局 printf、sqrt，也使用 std::vector，并检查 EOF 宏不可见。
知识点：
  - std.compat 同时提供 std 中的名称和兼容的全局 C 名称。
  - 名称前面的 :: 表示从全局命名空间查找。
  - std.compat 也是具名模块，不会导入 C 头文件里的宏。
背景与标准：
对应《A Tour of C++》第 3 版 §A.2；原书第 278 页，PDF 第 291 页。
教学重点：使用实现提供的 std.compat，同时获得 std 中的名称和全局 C 名称。
*/

// 导入 std.compat 也能使用 std 中的名称，还能使用旧代码中的全局 C 名称。
import std.compat;

// std.compat 也是具名模块，不会提供 C 头文件中的宏。
#ifdef EOF
#error import std.compat must not export the EOF macro
#endif

int main()
{
    // std.compat 提供 ::printf；返回负数时，说明输出失败。
    // 开头的 :: 表示在全局命名空间查找这个函数。
    const int written = ::printf("global printf: %d\n", 42);
    if (written < 0) {
        return 1;
    }

    std::vector<int> values{1, 2, 3};

    std::cout << "std vector size: " << values.size() << '\n';

    // 旧代码也可以继续使用全局数学函数名；这里不要求浮点结果精确相等。
    std::cout << "global sqrt: " << ::sqrt(81.0) << '\n';
    std::cout << "EOF exported: false\n";
}
