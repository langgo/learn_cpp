// 对应《A Tour of C++》第三版 §11.1；原书第 137—138 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::ostringstream output;
    // 流按值的类型生成字符，不写出 int 对象的原始内存布局。
    output << 'c' << ' ' << 123;
    std::istringstream input{output.str()};
    char letter = '\0';
    int number = 0;
    if (!(input >> letter >> number)) return 1;
    assert(letter == 'c' && number == 123);
    std::cout << "characters: " << output.str() << '\n';
    std::cout << "values: " << letter << ", " << number << '\n';
    std::wostringstream wide;
    wide << L'c' << ' ' << 123;
    assert(wide.str() == L"c 123");
    std::cout << "wide character roundtrip: true\n";
}
