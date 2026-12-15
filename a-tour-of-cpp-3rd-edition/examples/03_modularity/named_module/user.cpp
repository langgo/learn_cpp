/*
文件：examples/03_modularity/named_module/user.cpp
示例：命名模块的导入与导出模板调用
作用：导入 tour_samples，比较两组样本并求平方根和，再让导出的模板打印整数 vector。
知识点：
  - 先构建模块接口信息，调用端才可导入它；程序还要链接模块实现。
  - 调用者直接使用导出的名称，模块内未导出的帮助函数不在这个接口中。
  - import 可以与普通标准头文件共存，模板从 vector<int> 判断元素类型。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++20；import 与普通标准头文件可以共存。
*/

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>
// 导入后本文件才能使用导出的名称，构建时先编译模块接口。
import tour_samples;

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};

    assert(samples == same);

    double total = 0;
    for (std::size_t i = 0; i < samples.size(); ++i)
      total += std::sqrt(samples[i]);

    assert(std::abs(total - 9.0) < 1e-12);

    std::cout << "module equal=" << std::boolalpha << (samples == same) << " root_sum=" << total << '\n';

    // 这个临时 vector 一直活到调用结束，打印函数只读它，不负责保存或释放它。
    print_values(std::vector<int>{1, 2, 3}, std::cout);
}
