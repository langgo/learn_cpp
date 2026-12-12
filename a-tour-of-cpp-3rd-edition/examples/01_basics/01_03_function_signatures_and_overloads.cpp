// 对应《A Tour of C++》第 3 版 §1.3，原书第 4–5 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

double square(double value);
void print(int value);
void print(double value);
void print(std::string value);

int main()
{
    // 声明足以支持调用；定义可位于调用之后。
    static_assert(std::is_same<decltype(&square), double (*)(double)>::value,
                  "function signature");
    print(42);
    print(9.65);
    print("Barcelona");
    const double root{std::sqrt(2)};
    assert(root > 1.4 && root < 1.5);
    std::cout << "square(3) = " << square(3) << '\n';
}

double square(double value) { return value * value; }
// 同名重载均执行输出，类型不同并不改变操作含义。
void print(int value) { std::cout << "int: " << value << '\n'; }
void print(double value) { std::cout << "double: " << value << '\n'; }
void print(std::string value) { std::cout << "string: " << value << '\n'; }
