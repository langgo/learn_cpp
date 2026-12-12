// 对应《A Tour of C++》§8.2；原书第 86—87 页。
// 教学重点：输出：流引用连写与字符、整数的不同文本表示。

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// 借用 ostream 引用，让同一输出函数既能写到字符串流，也能写到标准输出或文件流。
void show(std::ostream& output, int value)
{
    // 每次 << 返回同一流，下一次插入接着执行；换行字符本身不要求立即刷新缓冲。
    output << "the value of i is " << value << '\n';
}

int main()
{
    std::ostringstream output;
    show(output, 10);
    // 比较完整文本，确认连写得到预期字符序列；流输出文本，而非参数的二进制表示。
    assert(output.str() == "the value of i is 10\n");
    std::cout << output.str();
    // 字符转换成 int 后选择整数输出接口；当前 ASCII 兼容环境中数值为 98，但标准不固定它。
    const int number = 'b';
    const char letter = 'c';
    // 字符转 int 后以数值输出；编码值由实现决定。
    std::cout << 'a' << number << letter << '\n';
    // boolalpha 改变后续布尔值的文字形式；这里检查转换关系，不断言某个固定编码值。
    std::cout << "numeric output agrees with execution encoding: "
              << std::boolalpha << (number == static_cast<int>('b')) << '\n';
}
