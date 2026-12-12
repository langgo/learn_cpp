// 对应《A Tour of C++》§8.1；原书第 85—86 页。
// 教学重点：流的类型转换：值和字符序列之间的转换及不同字符类型。

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // ostream 把值格式化为字符，istream 按目标类型还原。
    std::ostringstream output;
    // 操作符按类型格式化：char 生成字符，int 生成十进制文本，不会直接写入对象的内存表示。
    output << 'c' << ' ' << 123;
    assert(output.str() == "c 123");
    std::cout << "bytes: " << output.str() << '\n';
    // str() 返回字符串副本；输入流持有该内容，通过目标类型选择逆向转换。
    std::istringstream input{output.str()};
    char letter = '\0';
    int number = 0;
    // 提取返回同一流的引用以支持连写；流条件检查失败状态，成功后才使用两个值。
    if (!(input >> letter >> number)) return 1;
    assert(letter == 'c' && number == 123);
    std::cout << "values: " << letter << ", " << number << '\n';
    // 宽字符流使用 wchar_t，接口仍是同一套流抽象；字符宽度与编码是实现选择。
    std::wostringstream wide;
    wide << L'c' << L' ' << 123;
    // 只验证宽字符输出的内容，不假定它与普通字符串具有相同字节表示。
    assert(wide.str() == L"c 123");
    std::cout << "wide stream roundtrip: true\n";
}
