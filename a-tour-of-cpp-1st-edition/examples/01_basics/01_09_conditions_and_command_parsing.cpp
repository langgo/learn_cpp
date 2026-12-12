// 对应《A Tour of C++》§1.9，原书第 12–14 页。
// 来源说明：解析对照：固定输入并返回累计位移；原书逐字符 move/update 的片段见文档。
// 教学重点：if、switch、break、while 与范围循环；固定输入核对选择和命令解析。

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// 以流引用接收输入源；同一读取逻辑既能处理 cin，也能处理固定的字符串流。
bool accept(std::istream& input)
{
    // 值初始化为零，避免读取失败后使用未初始化字符；本例失败时也不会误判为 y。
    char answer{};
    // 格式化字符提取默认跳过空白；右操作数是 char，因此这里只取一个字符。
    input >> answer;
    // if 只在相等条件成立时进入分支；return 直接结束 accept。
    if (answer == 'y') {
        return true;
    }
    return false;
}

bool accept_choice(std::istream& input)
{
    char answer{};
    input >> answer;
    // case 标签必须是互不重复的常量；没有匹配项时执行 default。
    switch (answer) {
    case 'y':
        return true;
    case 'n':
        return false;
    default:
        std::cout << "I'll take that for a no.\n";
        return false;
    }
}

// 结构体把两个坐标合成一个值；这里的成员默认公开。
struct Point {
    int x;
    int y;
};

// 常量引用读取整条命令；返回值是累计位移，函数不依赖原书未给出的显示系统。
Point parse_action(const std::string& action)
{
    // 从零位移开始，两个成员都显式初始化，避免累计时读取无效初值。
    Point delta{0, 0};
    for (char command : action) {
        switch (command) {
        // u 与 n 共享纵向操作，连续 case 标签用于表达同一含义。
        case 'u':
        case 'n':
            ++delta.y;
            // break 只退出当前 switch，随后范围循环继续处理下一个字符。
            break;
        case 'r':
        case 'e':
            ++delta.x;
            break;
        // 未知命令只报告，不改累计位移；switch 后仍继续遍历整条命令。
        default:
            std::cout << "I freeze!\n";
        }
    }
    return delta;
}

int main()
{
    std::istringstream yes{"y"};
    std::cout << std::boolalpha << "if accepts y = " << accept(yes) << '\n';
    // 固定数据覆盖接受、拒绝、默认三个分支，保留流读取而无需交互。
    std::istringstream choices{"y n ?"};
    int index{0};
    // 循环有明确上限；每轮从同一个流读取下一项，再递增计数。
    while (index < 3) {
        const bool result{accept_choice(choices)};
        std::cout << "choice " << index << " = " << result << '\n';
        ++index;
    }
    const Point delta{parse_action("uner?")};
    // 两个方向分别累计两次，未知字符不产生位移；整数断言核对解析语义。
    assert(delta.x == 2 && delta.y == 2);
    std::cout << "delta = " << delta.x << ',' << delta.y << '\n';
}
