// 对应《A Tour of C++》第三版 §3.4；书内第 37 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;

int sum(const std::vector<int>& values) {
    int result = 0;
    for (const int value : values) result += value;
    return result; // 返回独立的小值，通过引用只读访问输入。
}

int main() {
    const std::vector fibonacci{1, 2, 3, 5, 8, 13, 21};
    const int result = sum(fibonacci);
    assert(result == 53 && fibonacci.size() == 7);
    std::cout << "sum=" << result << " input_size=" << fibonacci.size() << '\n';
}
