// 对应《A Tour of C++》第 3 版 §1.8，原书第 14–16 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

bool accept(std::istream& input)
{
    char answer{};
    input >> answer;
    if (answer == 'y') { return true; }
    return false;
}

bool accept_choice(std::istream& input)
{
    char answer{};
    input >> answer;
    switch (answer) {
    case 'y': return true;
    case 'n': return false;
    default:
        std::cout << "I'll take that for a no.\n";
        return false;
    }
}

struct Point { int x; int y; };
Point operator+(Point left, Point right) { return {left.x + right.x, left.y + right.y}; }
Point operator*(Point point, int scale) { return {point.x * scale, point.y * scale}; }

Point actions(std::istream& input)
{
    Point current{0, 0};
    constexpr int kScale{1};
    std::string action;
    // 输入结束或读取失败时停止循环，处理每个字符的其余顺序与原例一致。
    while (input >> action) {
        Point delta{0, 0};
        for (char command : action) {
            switch (command) {
            case 'u': case 'n': ++delta.y; break;
            case 'r': case 'e': ++delta.x; break;
            default: std::cout << "I freeze!\n";
            }
            current = current + delta * kScale;
            std::cout << "display = " << current.x << ',' << current.y << '\n';
        }
    }
    return current;
}

int main()
{
    std::istringstream yes{"y"};
    const bool accepted{accept(yes)};
    std::cout << std::boolalpha << "if accepts = " << accepted << '\n';
    std::istringstream choices{"y n ?"};
    for (int index{0}; index != 3; ++index) {
        const bool result{accept_choice(choices)};
        std::cout << "choice " << index << " = " << result << '\n';
    }
    std::istringstream commands{"ur?"};
    const Point final{actions(commands)};
    assert(final.x == 2 && final.y == 3);
    const std::vector<int> values{1, 2, 3};
    if (auto count = values.size(); count != 0) {
        std::cout << "if-init size = " << count << '\n';
    }
    // 条件声明隐式与零比较，count 只在该 if 内可见。
    if (auto count = values.size()) { std::cout << "condition size = " << count << '\n'; }
}
