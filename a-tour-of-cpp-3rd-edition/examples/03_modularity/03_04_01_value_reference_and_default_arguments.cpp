/*
文件：examples/03_modularity/03_04_01_value_reference_and_default_arguments.cpp
示例：值参数、可写引用参数与默认实参
作用：把同一个 vector 分别作为副本和引用传入，比较写入结果，再按 16、60 和默认 10 进制输出 125。
知识点：
  - 值参数复制容器，修改它只影响副本；引用参数修改调用者的原容器。
  - 省略 base 时，调用点补上默认值 10，不会生成另一个重载。
  - 数位算法要求 value 非负且 base 至少为 2；关闭 assert 后这些要求仍成立。
背景与标准：
  对应《A Tour of C++》第三版 §3.4.1；书内第 38 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 改副本的第二项和原容器的第三项；容器没有那一项时 at 抛出 out_of_range。
void change(std::vector<int> copy, std::vector<int>& shared) {
    copy.at(1) = 99; // 这里只改复制来的容器，调用者的第二项不变。
    shared.at(2) = 66; // 这里直接改原容器的第三项，调用者能看到这个变化。

    std::cout << "local=" << copy.at(1) << '\n';
}

// 按 base 指定的进制输出 value 的各个数位，value 要非负、base 至少为 2；默认用十进制。
// assert 只在调试时检查，定义 NDEBUG 后调用者也要满足这些要求。
void print(int value, int base = 10) {
    // 用商和余数求出任意进制下的各个数位；base=60 无需自定义字符表。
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

    // 第一个参数复制整个容器，第二个参数直接访问原容器，两次写入改的是不同对象。
    change(values, values);

    assert(values.at(1) == 2 && values.at(2) == 66);

    std::cout << "caller=" << values.at(1) << ',' << values.at(2) << '\n';

    print(125, 16);
    print(125, 60);
    print(125); // 默认实参在调用点补足，只需一个函数定义。
}
