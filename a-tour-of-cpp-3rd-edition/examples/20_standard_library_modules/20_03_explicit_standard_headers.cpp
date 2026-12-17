/*
文件：examples/20_standard_library_modules/20_03_explicit_standard_headers.cpp
示例：按使用的功能包含标准头文件
作用：包含所需头文件，把整数排序，复制到 list，再用 unique_ptr 管理一个独立整数。
知识点：
  - 每个功能要包含规定的头文件，不能依赖别的头文件顺带包含它。
  - 排序会改动原 vector，复制出的 list 有自己的元素。
  - unique_ptr 负责释放它管理的整数。
背景与标准：
对应《A Tour of C++》第 3 版 §A.3；原书第 278 页，PDF 第 291 页。
教学重点：按实际使用的声明选择标准头文件，缺少模块时仍可运行。
*/

// 用到什么功能，就包含它规定的头文件；不能靠 <vector> 顺带提供算法声明。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <list>
#include <memory>
#include <string>
#include <vector>

int main()
{
    const std::string label{"headers"};
    std::vector<int> values{3, 1, 2};
    std::sort(values.begin(), values.end());

    const std::list<int> copied(values.begin(), values.end());

    // 新整数是 list 中值的副本，有独立存储，不依赖 list 元素的地址。
    const auto owned = std::make_unique<int>(copied.front());

    assert((values == std::vector<int>{1, 2, 3}));
    assert(copied.size() == 3 && *owned == 1);

    std::cout << label << ": " << values[0] << ' ' << values[1] << ' ' << values[2] << '\n';
    std::cout << "copied list size: " << copied.size() << '\n';
    std::cout << "owned value: " << *owned << '\n';
}
