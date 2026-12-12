// 对应《A Tour of C++》第三版 §11.2；原书第 138—139 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    int number{10};
    std::ostringstream output;
    // operator<< 返回同一流，支持连续插入。
    auto& same_stream = (output << "the value of i is " << number << '\n');
    assert(&same_stream == &output);
    std::cout << output.str();
    const int code = 'b';
    const char letter = 'c';
    std::cout << 'a' << code << letter << '\n';
    // 编码值取决于当前实现；这里只检查字符到整数的转换关系。
    assert(code == static_cast<int>('b'));
    std::cout << "decimal text: " << 10 << '\n';
}
