// 对应《A Tour of C++》第三版 §6.5.4；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

struct Point { int x; int y; };

std::ostream& operator<<(std::ostream& output, const Point& point) {
    return output << '(' << point.x << ',' << point.y << ')';
}

std::istream& operator>>(std::istream& input, Point& point) {
    char open = 0, comma = 0, close = 0;
    Point candidate{0, 0};
    if (input >> open >> candidate.x >> comma >> candidate.y >> close) {
        if (open == '(' && comma == ',' && close == ')') { point = candidate; }
        else { input.setstate(std::ios::failbit); }
    }
    return input; // 读入失败时保留目标值，调用者检查流状态。
}

int main() {
    Point point{9, 9};
    std::istringstream valid{"(1,2)"};
    valid >> point;
    assert(!valid.fail() && point.x == 1 && point.y == 2);
    std::cout << "read=" << point << ", shift=" << (1 << 3) << '\n';
    std::istringstream invalid{"[3,4]"};
    invalid >> point;
    assert(invalid.fail() && point.x == 1 && point.y == 2);
    std::cout << "failed=" << std::boolalpha << invalid.fail() << ", preserved=" << point << '\n';
}
