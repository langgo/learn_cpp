// 对应《A Tour of C++》第三版 §6.2；书内第 74 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

struct Coordinate { int x; int y; };
struct BorrowedNumber { int* value; }; // 只借用，不能在析构时删除。

int main() {
    Coordinate original{1, 2};
    Coordinate copy{original};
    Coordinate assigned{0, 0};
    assigned = copy;
    copy.x = 9;
    assert(original.x == 1 && assigned.x == 1);
    std::cout << "values=" << original.x << ',' << copy.x << ',' << assigned.x << '\n';
    int number = 3;
    BorrowedNumber first{&number};
    auto second = first; // 默认复制指针值，不复制所指对象。
    *second.value = 7;
    assert(first.value == second.value && number == 7);
    std::cout << "borrowed target=" << *first.value << '\n';
}
