// 对应《A Tour of C++》§8.9；原书第 93—94 页。
// 教学重点：应用本章建议：检查流输入、错误报告与局部格式化输出。

#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // 内存流采用与标准输入、文件流相同的提取和格式控制。
    std::istringstream input{" 1234 2.5"};
    // 目标类型决定读入的格式，默认跳过开头空白；连写可保持同一输入源。
    int number = 0;
    double price = 0;
    // 必须检查读入结果，失败时用 cerr 报错并退出，普通结果才交给 cout。
    if (!(input >> number >> price)) {
        std::cerr << "invalid input\n";
        return 1;
    }
    // 检查成功读取的值；浮点验证采用区间，不把十进制书写当作二进制精确表示的普遍保证。
    assert(number == 1234 && price > 2.49 && price < 2.51);
    // 把显示格式集中在局部字符串流中，不改变 cout 的全局格式状态。
    std::ostringstream message;
    // 整数使用默认十进制，浮点用 fixed 和两位小数；操作符按不同类型选择表示。
    message << "number=" << number << ", price="
            << std::fixed << std::setprecision(2) << price;
    assert(message.str() == "number=1234, price=2.50");
    // str() 返回当前文本的副本，适合把组装完成的消息交给其他接口。
    std::cout << message.str() << '\n';
    // 格式和精度是持久状态，追加的 1.25 继续使用 fixed 的两位小数。
    message << ", next=" << 1.25;
    assert(message.str() == "number=1234, price=2.50, next=1.25");
    std::cout << message.str() << '\n';
}
