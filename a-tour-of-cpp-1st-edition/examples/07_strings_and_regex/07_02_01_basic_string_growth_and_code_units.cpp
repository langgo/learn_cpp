// 对应《A Tour of C++》§7.2.1；原书第 77—78 页。
// 来源说明：实现对照：原书两个独立字符串改为同一字符串增长缩短，UTF-16 为字符类型补充。
// 教学重点：字符串实现：basic_string 别名、长度变化及 SSO 的实现边界。

#include <cassert>
#include <iostream>
#include <string>
#include <type_traits>

int main()
{
    // 编译期验证 string 是 basic_string<char> 的别名；这不证明任何存储布局。
    static_assert(std::is_same<std::string, std::basic_string<char>>::value,
                  "string aliases basic_string<char>");
    // 原书介绍 SSO：短内容可放在对象内部，但采用与否、阈值和布局均由实现选择。
    std::string name = "Annemarie";
    // size() 不计算结尾零字符；原书示意存储空间与这里的字符数不是同一数值。
    std::cout << name << ": " << name.size() << '\n';
    // 增长后的内容仍由 string 管理；不能仅凭长度就断言是否需要动态分配。
    name += " Stroustrup";
    assert(name.size() == 20);
    std::cout << name << ": " << name.size() << '\n';
    // resize 缩短逻辑内容，不保证释放容量或切回某种 SSO 表示。
    name.resize(9);
    assert(name == "Annemarie");
    std::cout << "short again: " << name << '\n';

    // UTF-16 字符串存储代码单元；不据此断言任何 SSO 布局。
    // u16string 是 basic_string<char16_t>，延续原书按字符类型扩展字符串的思路。
    const std::u16string japanese = u"日本";
    // 这两个字符各占一个 UTF-16 代码单元；其他字符可能占两个，因此不能一概把 size 当作字符数。
    assert(japanese.size() == 2);
    std::cout << "UTF-16 code units: " << japanese.size() << '\n';
}
