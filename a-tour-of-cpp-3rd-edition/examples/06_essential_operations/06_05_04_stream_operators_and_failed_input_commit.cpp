/*
文件：examples/06_essential_operations/06_05_04_stream_operators_and_failed_input_commit.cpp
示例：流运算符与输入成功后的提交
作用：读取合法坐标后尝试错误分隔符，验证失败状态和目标坐标保留。
知识点：
  - 输入输出运算符返回同一个流，让调用者可以接着写 >> 或 <<。
  - 先把输入读到临时对象，检查括号和逗号，全部正确后才修改目标。
  - failbit 告诉调用者读取失败；目标值没变，不代表已经读过的字符会退回。
背景与标准：
  对应《A Tour of C++》第三版 §6.5.4；书内第 84 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

struct Point { int x; int y; };

// 输出 (x,y) 并返回原流引用，支持继续链式输出。
std::ostream& operator<<(std::ostream& output, const Point& point) {
    return output << '(' << point.x << ',' << point.y << ')';
}

// 读取 (x,y)；失败时 point 不变，调用者检查流状态。已经读过的字符不会退回。
// 返回同一个流；如果调用者配置流在相应错误状态下抛异常，读取失败也可能抛出异常。
std::istream& operator>>(std::istream& input, Point& point) {
    char open = 0, comma = 0, close = 0;

    // 先把坐标读进 candidate；确认括号和逗号都正确后，才更新 point。
    Point candidate{0, 0};
    if (input >> open >> candidate.x >> comma >> candidate.y >> close) {
        if (open == '(' && comma == ',' && close == ')') { point = candidate; }
        else { input.setstate(std::ios::failbit); }
    }

    return input;
}

int main() {
    Point point{9, 9};
    std::istringstream valid{"(1,2)"};
    valid >> point;

    assert(!valid.fail() && point.x == 1 && point.y == 2);

    // 同一个 << 符号随操作数类型执行流插入或整数移位，括号先形成移位结果。
    std::cout << "read=" << point << ", shift=" << (1 << 3) << '\n';

    std::istringstream invalid{"[3,4]"};
    invalid >> point;

    assert(invalid.fail() && point.x == 1 && point.y == 2);

    std::cout << "failed=" << std::boolalpha << invalid.fail() << ", preserved=" << point << '\n';
}
