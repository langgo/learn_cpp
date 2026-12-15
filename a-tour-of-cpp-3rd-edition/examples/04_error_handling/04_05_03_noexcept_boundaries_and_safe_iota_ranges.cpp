/*
文件：examples/04_error_handling/04_05_03_noexcept_boundaries_and_safe_iota_ranges.cpp
示例：noexcept 传播边界与尾后迭代器
作用：把三项容器填成 1、2、3，检查 noexcept 并演示内部 catch；传入 --terminate 时观察进程以状态 72 结束。
知识点：
  - noexcept 函数内部可以抛异常，但异常没处理就离开函数时会调用 terminate。
  - noexcept 表达式只在编译时检查可能抛异常的情况，不执行被查询的调用。
  - iota 用 begin 和 end 指定要写的范围；_Exit 结束进程，不做正常退出清理。
背景与标准：
  对应《A Tour of C++》第三版 §4.5.3；书内第 50 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

// 本例的长度只有 3；noexcept 不检查数值范围，不能保证任意长度都能装进 int。
int safe_size(const std::vector<int>& values) noexcept { 
    return static_cast<int>(values.size());
}

void fail_task() { 
    throw std::runtime_error{"task failed"};
}

// 不处理 fail_task 的异常；它离开 noexcept 函数时会调用 terminate，函数不会正常返回。
void fatal_boundary() noexcept { 
    fail_task(); 
}

// 在函数内处理这次 runtime_error；仍有异常没处理就离开函数时会调用 terminate。
void recovered_boundary() noexcept {
    try { fail_task(); }
    catch (const std::runtime_error&) { std::cout << "handled inside noexcept\n"; }
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view{argv[1]} == "--terminate") {
        std::set_terminate([] {
            std::cerr << "terminate handler\n";
            std::_Exit(72); // 用单独进程验证终止边界；这里不保证展开整个栈。
        });

        // 此调用不会返回到 main 的普通路径；处理器选择以状态 72 结束整个进程。
        fatal_boundary();
    }

    std::vector<int> values(3);
    std::iota(values.begin(), values.end(), 1); // 迭代器提供尾后位置，不访问 values[size()]。

    static_assert(noexcept(safe_size(values)));
    static_assert(!noexcept(fail_task()));
    assert(safe_size(values) == 3 && values.at(2) == 3);

    std::cout << "noexcept size=" << std::boolalpha << noexcept(safe_size(values)) << '\n';
    std::cout << "iota=" << values.at(0) << ',' << values.at(1) << ',' << values.at(2) << '\n';

    recovered_boundary();
}
