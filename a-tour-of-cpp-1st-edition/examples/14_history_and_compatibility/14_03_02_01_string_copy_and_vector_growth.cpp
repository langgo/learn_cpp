// 对应《A Tour of C++》§14.3.2.1（Style Problems）；原书第 164 页。
// 迁移 C 风格时改进字符串、动态存储和算法结构，不只逐行替换分配函数。

#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main()
{
    const std::string source = "C++";
    // string 的值复制代替 strcpy；容器负责字符存储，复制目标不会共享可写字符数组。
    std::string copy = source;
    std::vector<int> values;
    // reserve 只预留容量，不建立三个元素，也不改变 size；这里先规划后续插入量。
    values.reserve(3);
    // push_back 才创建元素并增加 size，容器自动处理后续内存释放，不手写 realloc/free。
    for (int value : {1, 2, 3}) values.push_back(value);
    // 标准 accumulate 表达求和意图，初值 0 决定整数累加类型；这里只处理有界的示例值。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    // string 的 == 比较字符内容，不比较缓冲区地址；断言同时检查值复制与累加。
    assert(copy == source && sum == 6);
    std::cout << "copy=" << copy << " sum=" << sum << '\n';
}
