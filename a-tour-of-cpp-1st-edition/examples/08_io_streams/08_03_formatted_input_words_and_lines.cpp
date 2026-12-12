// 对应《A Tour of C++》§8.3；原书第 87—89 页。
// 教学重点：输入：目标类型、词与行的边界、空白处理和字符串扩展。

#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // 使用确定输入展示与 cin 相同的格式化提取；默认跳过空格和换行。
    std::istringstream numbers{" 1234\n12.34e5\n"};
    int integer = 0;
    double real = 0;
    // 右侧对象类型分别要求整数和浮点表示；指数形式合法，失败时提前退出。
    if (!(numbers >> integer >> real)) return 1;
    // 整数可精确核对，浮点值则检查合理范围，避免把二进制浮点精确相等当作一般规律。
    assert(integer == 1234 && real > 1233999 && real < 1234001);
    // fixed 与精度 0 只控制显示，不把 real 的存储类型或数值改成整数。
    std::cout << integer << ' ' << std::fixed << std::setprecision(0) << real << '\n';

    std::istringstream words{"Eric Bloodaxe\n"};
    std::string name;
    // string 的 >> 读一个空白分隔词，所以带空格的姓名只能先得到 Eric。
    if (!(words >> name)) return 1;
    assert(name == "Eric");
    std::cout << "Hello, " << name << "!\n";
    std::istringstream lines{"Eric Bloodaxe\nnext\n"};
    // getline 保留行内空格，消费但不保存末尾换行；下一次读取从 next 行开始。
    if (!std::getline(lines, name)) return 1;
    assert(name == "Eric Bloodaxe");
    std::cout << "Hello, " << name << "!\n";
    std::string next;
    if (!std::getline(lines, next)) return 1;
    std::cout << "next line: " << next << '\n';

    // 在 >> 后读整行，先处理尚未消费的换行。
    std::istringstream mixed{"7\nEric Bloodaxe\n"};
    if (!(mixed >> integer)) return 1;
    // ws 跳过所有连续空白，不只一个换行；若需保留姓名前的空格，应另行处理确定的行尾。
    if (!std::getline(mixed >> std::ws, name)) return 1;
    std::cout << "mixed: " << integer << ", " << name << '\n';
    // string 自动扩展以容纳输入，不必预设字符数组上限；这不承诺内存无限。
    std::istringstream large{std::string(4096, ';')};
    std::string grown;
    if (!(large >> grown)) return 1;
    assert(grown.size() == 4096);
    std::cout << "string grew to: " << grown.size() << '\n';
}
