// 对应《A Tour of C++》第 3 版 §1.9.1，原书第 17–18 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

int main()
{
    int x{2};
    int y{3};
    x = y;
    x = 99;
    assert(y == 3);
    std::cout << "value copy = " << x << ',' << y << '\n';
    int* pointer{&x};
    int* other{&y};
    // 复制地址后，两指针对象独立，却共享目标 y。
    pointer = other;
    assert(pointer == other);
    *pointer = 8;
    std::cout << "shared target = " << *pointer << ',' << *other << '\n';
    pointer = &x;
    assert(other == &y);
    int& reference{x};
    int& other_reference{y};
    // 给引用赋值不会重新绑定；它把 y 的当前值写入 x。
    reference = other_reference;
    assert(&reference == &x && x == 8);
    std::cout << "reference assignment = " << x << ',' << y << '\n';
}
