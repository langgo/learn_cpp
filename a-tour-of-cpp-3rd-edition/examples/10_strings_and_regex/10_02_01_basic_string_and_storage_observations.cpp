// 对应《A Tour of C++》第三版 §10.2.1；原书第 127—128 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    static_assert(std::is_same_v<std::string, std::basic_string<char>>);
    std::string short_text{"Annemarie"};
    std::string long_text{"Annemarie Stroustrup"};
    // 这里只观察当前实现的容量，不据此断言 SSO 的阈值或布局。
    std::cout << "short size/capacity: " << short_text.size() << '/' << short_text.capacity() << '\n';
    std::cout << "long size/capacity: " << long_text.size() << '/' << long_text.capacity() << '\n';
    const std::u8string utf8{u8"中文"};
    const std::u16string utf16{u"中文"};
    const std::u32string utf32{U"中文"};
    assert(utf8.size() == 6 && utf16.size() == 2 && utf32.size() == 2);
    // size 统计代码单元；UTF-8 的字节数与字符数不同。
    std::cout << "code units UTF-8/16/32: " << utf8.size() << '/' << utf16.size() << '/' << utf32.size() << '\n';
}
