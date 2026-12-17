/*
文件：examples/01_basics/01_03_function_signatures_and_overloads.cpp
示例：函数声明、指针类型与重载选择
作用：传入整数、浮点数和字符串，观察调用哪个 print；计算平方并检查 sqrt(2) 的范围。
知识点：
  - 调用前需要看到函数声明，函数体可以写在调用后。
  - 函数指针的类型包括返回类型和各参数类型。
  - 重载根据参数类型和转换选择，只改变返回类型不能区分重载。
背景与标准：
对应《A Tour of C++》第 3 版 §1.3，原书第 4–5 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

double square(double value);
void print(int value);
void print(double value);
void print(std::string value);

int main()
{
    // 前面已有声明，因此这里可以调用函数；函数体可以写在后面。
    static_assert(std::is_same<decltype(&square), double (*)(double)>::value,
                  "function signature");

    // 42 的类型是 int，所以选择 print(int)；若要让 42 选择 double 版本，需要先转换。
    print(42);
    print(9.65);

    // 这里没有 const char* 版本；先用字面量构造 std::string 参数，再调用字符串版本。
    print("Barcelona");
    const double root{std::sqrt(2)};

    assert(root > 1.4 && root < 1.5);

    std::cout << "square(3) = " << square(3) << '\n';
}

double square(double value) { return value * value; }

// 这些同名函数都负责输出，分别接收 int、double 和 std::string。
void print(int value) { std::cout << "int: " << value << '\n'; }

void print(double value) { std::cout << "double: " << value << '\n'; }

void print(std::string value) { std::cout << "string: " << value << '\n'; }
