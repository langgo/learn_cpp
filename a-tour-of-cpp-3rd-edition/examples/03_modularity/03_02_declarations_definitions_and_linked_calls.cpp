// 对应《A Tour of C++》第三版 §3.2；书内第 30 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

// 同一声明可以重复出现；普通非 inline 函数在程序中需要唯一的定义。
int accumulated_score(int first, int second);
int accumulated_score(int first, int second);

int main() {
    const int score = accumulated_score(18, 24);
    assert(score == 42);
    std::cout << "linked score=" << score << '\n';
}

// 单文件基础示例展示调用关系；本节的 header_units 示例再展示分离编译。
int accumulated_score(int first, int second) { return first + second; }
