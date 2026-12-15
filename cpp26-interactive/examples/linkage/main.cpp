#include "state.hpp"
#include <iostream>

namespace linkage_example {
// 头文件只有 extern 声明，程序在这里提供变量的唯一定义。
int external_limit{8};
static int internal_limit{5};
}

int main() {
    using namespace linkage_example;
    // 比较两个翻译单元提供的地址，输出只显示是否为同一个对象。
    std::cout << std::boolalpha << "external shared: "
              << (&external_limit == external_address_from_other())
              << "\ninline shared: " << (&inline_limit == inline_address_from_other())
              << "\ninternal shared: "
              << (&internal_limit == internal_address_from_other()) << "\n";
}
