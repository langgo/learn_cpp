// 对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
// 教学重点：头文件与标准库具名模块能在同一程序中使用。

#include <cassert>
#include <vector>

import std;

int main()
{
    // 两种方式引入同一组库声明；vector 仍是同一个标准库类型。
    const std::vector<int> values{1, 2, 3};
    assert(values.size() == 3);
    // assert 宏来自 <cassert>，不是由 import std 导出。
    std::cout << "header + std module: true\n";
}
