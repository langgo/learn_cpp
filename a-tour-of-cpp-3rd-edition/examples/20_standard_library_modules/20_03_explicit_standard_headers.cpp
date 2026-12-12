// 对应《A Tour of C++》第 3 版 §A.3；原书第 278 页，PDF 第 291 页。
// 教学重点：按实际使用的声明选择标准头文件，缺少模块时仍可运行。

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
    // 每项声明来自对应头文件；<vector> 不保证间接提供算法声明。
    const std::list<int> copied(values.begin(), values.end());
    const auto owned = std::make_unique<int>(copied.front());
    assert((values == std::vector<int>{1, 2, 3}));
    assert(copied.size() == 3 && *owned == 1);
    std::cout << label << ": " << values[0] << ' ' << values[1] << ' ' << values[2] << '\n';
    std::cout << "copied list size: " << copied.size() << '\n';
    std::cout << "owned value: " << *owned << '\n';
}
