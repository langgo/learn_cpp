// 对应《A Tour of C++》第三版 §3.3；书内第 35 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

namespace measurement {
struct Complex { double real; double imag; };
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

int main() { // 程序入口必须位于全局命名空间。
    int first = 1;
    int second = 2;
    using std::swap; // using 声明只引入一个名字，作用域限制在本函数。
    swap(first, second);
    alternate::swap(first, second);
    assert(first == 1 && second == 2);
    {
        using namespace std; // using 指令仅在这个局部作用域生效。
        cout << "restored=" << first << ',' << second << '\n';
    }
    return measurement::run();
}
