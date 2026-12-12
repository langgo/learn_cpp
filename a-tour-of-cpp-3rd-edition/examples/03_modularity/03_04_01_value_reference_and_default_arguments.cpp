// 对应《A Tour of C++》第三版 §3.4.1；书内第 38 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

void change(std::vector<int> copy, std::vector<int>& shared) {
    copy.at(1) = 99; // 修改形参副本，不会写入调用者的对象。
    shared.at(2) = 66; // 非 const 引用明确允许修改调用者的对象。
    std::cout << "local=" << copy.at(1) << '\n';
}

void print(int value, int base = 10) {
    // 用商和余数求出任意基数下的各个数位；base=60 无需自定义字符表。
    assert(value >= 0 && base >= 2);
    std::cout << value << " base " << base << " digits=";
    std::vector<int> digits;
    do { digits.push_back(value % base); value /= base; } while (value != 0);
    for (auto i = digits.rbegin(); i != digits.rend(); ++i) {
        if (i != digits.rbegin()) std::cout << ':';
        std::cout << *i;
    }
    std::cout << '\n';
}

int main() {
    std::vector<int> values{1, 2, 3, 5, 8, 13, 21};
    change(values, values);
    assert(values.at(1) == 2 && values.at(2) == 66);
    std::cout << "caller=" << values.at(1) << ',' << values.at(2) << '\n';
    print(125, 16);
    print(125, 60);
    print(125); // 默认实参在调用点补足，只需一个函数定义。
}
