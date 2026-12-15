/*
文件：examples/01_basics/01_08_selection_scopes_and_game_commands.cpp
示例：选择语句、输入状态与局部作用域
作用：从字符串流读取 y/n/? 和 ur?，显示所选分支、坐标变化以及 if 中的局部变量。
知识点：
  - 流读取成功时条件为真，输入结束或普通读取失败时退出循环。
  - switch 的多个 case 可以执行同一操作，default 处理其他字符。
  - if 开头初始化的变量在整个 if 内可见，离开 if 后不可见。
  - 每读入一个词先清零 delta，再逐个字符累计，每轮把累计值加到坐标上。
背景与标准：
对应《A Tour of C++》第 3 版 §1.8，原书第 14–16 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++17；具体规则见本节文档。
*/

#include <cassert>

import std;

// 读取一个回答字符，只有 y 返回 true，普通读取失败返回 false。若流抛异常，本函数不处理，交给调用者。
bool accept(std::istream& input)
{
    char answer{};
    input >> answer;
    if (answer == 'y') { return true; }
    return false;
}

// 读取一个选择字符，y 返回 true，其余返回 false；字符不是 y 或 n 时还会输出提示。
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

// 读取方向词并返回最后的坐标；每处理一个字符，都更新并输出坐标。
// 输入结束或普通读取失败时返回已有结果；若流抛异常，本函数不处理，交给调用者。
Point actions(std::istream& input)
{
    Point current{0, 0};
    constexpr int kScale{1};
    std::string action;

    while (input >> action) {
        // 每读入一个词，把 delta 置零；处理词中的字符时继续累计，保持原书的做法。
        Point delta{0, 0};
        for (char command : action) {
            switch (command) {
            case 'u': case 'n': ++delta.y; break;
            case 'r': case 'e': ++delta.x; break;
            default: std::cout << "I freeze!\n";
            }

            // default 输出提示后仍会执行这一行；因此 ur? 最后得到坐标 2,3。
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

    // count 为零时条件为假，非零时为真；count 只在这个 if 内可见。
    if (auto count = values.size()) { std::cout << "condition size = " << count << '\n'; }
}
