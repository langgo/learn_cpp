/*
文件：examples/03_modularity/03_03_qualified_names_and_local_using.cpp
示例：命名空间限定与局部名称引入
作用：先用 std::swap 交换两个整数，再用 alternate::swap 交换回来，并调用 measurement 中的函数。
知识点：
  - 命名空间把相关名称放在一起，限定名明确选中哪个空间中的函数。
  - using 声明引入指定名字，using 指令扩大当前作用域能查找的名字范围。
  - 局部 using 不会影响整个文件，程序入口 main 必须在全局命名空间。
背景与标准：
  对应《A Tour of C++》第三版 §3.3；书内第 35 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

namespace measurement {
struct Complex { double real; double imag; };

// 复制传入的复数，只增加副本的实部，调用者的原对象不变。
Complex add_real(Complex value, double amount) { return {value.real + amount, value.imag}; }

int run();
}

int measurement::run() {
    const Complex value = add_real({1, 2}, 2); // 在命名空间内使用本空间的名称，无需重复限定。

    std::cout << "measurement={" << value.real << ',' << value.imag << "}\n";

    return 0;
}

namespace alternate {
void swap(int& left, int& right) { const int old = left; left = right; right = old; }
}

// 程序入口必须位于全局命名空间。
int main() {
    int first = 1;
    int second = 2;
    using std::swap; // using 声明只引入一个名字，作用域限制在本函数。
    swap(first, second);

    // 显式写出 alternate::swap，选中另一个函数，再交换一次，把两数恢复到原顺序。
    alternate::swap(first, second);

    assert(first == 1 && second == 2);

    {
        using namespace std; // using 指令仅在这个局部作用域生效。
        cout << "restored=" << first << ',' << second << '\n';
    }

    return measurement::run();
}
