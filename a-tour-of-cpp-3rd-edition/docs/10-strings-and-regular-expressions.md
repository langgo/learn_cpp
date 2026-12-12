# 第 10 章 字符串与正则表达式（Strings and Regular Expressions）

> 原书题辞：Prefer the standard to the offbeat. — Strunk & White

依据《A Tour of C++》第三版（2022 年出版，2023 年版权）。
来源：书中第 125—136 页；PDF 第 138—149 页。

原书以 C++20 为背景，也讨论了部分当时计划中的 C++23 设施。
本教程保留全部编号与建议，并另行标明后续标准的补充。

完整示例保留 `import std;`，由 CMake 准备标准库模块接口。
本章模块程序使用 LLVM 20 的官方 libc++ 模块，
按 C++23 及所列最低标准编译运行，启用常见警告、将警告视为错误，并开启断言。

对照书中第 135 页、PDF 第 148 页，可修正两处说明：
分组表中的嵌套模式有三个捕获组，标签模式有两个；
regex_iterator 的传统类别为前向，底层范围则要求双向迭代器。

示例分别用 mark_count 与 iterator_category 验证这些说明。

返回局部 string 的视图、越界 [] 等危险示例均未执行。
这些情况的语言规则不能由一次运行结果证明。

从本教程目录执行，可选择各节链接中的源码：

```bash
cmake -B build
cmake --build build --target 10_01_own_view_and_match_text
ctest --test-dir build --output-on-failure -R "^(10_01_own_view_and_match_text)$"
```

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 10.1 简介（Introduction）

来源：书中第 125—125 页；PDF 第 138—138 页。

文本处理是多数程序的主要工作之一。
`string` 拥有并管理字符，减少手动操作数组与指针的需要。
`string_view` 则用于读取以不同方式存储的连续字符序列。

`regex` 描述并匹配文本模式，其记法接近其他常见语言。
字符串和正则表达式模板可以选用不同的字符类型，
但选择字符类型并不会自动提供 Unicode 码点、字素或规范化处理。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_01_own_view_and_match_text.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §10.1；原书第 125—125 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    const std::string owner{"TX 77845"};
    // 所有者在匹配期间保持存活，视图借用的字符才有效。
    const std::string_view view{owner};
    const std::regex pattern{R"([A-Z]{2}\s*\d{5})"};
    const bool matched = std::regex_match(view.begin(), view.end(), pattern);
    assert(matched);
    std::cout << "owner: " << owner << "; view size: " << view.size()
              << "; matched: " << std::boolalpha << matched << '\n';
}
```

实际输出：

```text
owner: TX 77845; view size: 8; matched: true
```

## 10.2 字符串（Strings）

来源：书中第 125—127 页；PDF 第 138—140 页。

**原书片段与必要补全**（书第125—127页）。

```cpp
string compose(const string& name, const string& domain) { return name+'@'+domain; }
auto addr = compose("dmr","bell-labs.com");
void m2(string& s1, string& s2) { s1=s1+'\n'; s2+='\n'; }
string name = "Niels Stroustrup";
void m3()
{
    string s = name.substr(6,10);
    name.replace(0,5,"nicholas");
    name[0] = toupper(name[0]); // 原书输入为ASCII范围；通用版本需先转unsigned char。
    (void)s;
}
string incantation;
void respond(const string& answer)
{
    if (answer == incantation) { /* 原书省略具体动作 */ }
    else if (answer == "yes") { /* 原书省略具体动作 */ }
}
void print(const string& s)
{
    printf("For people who like printf: %s\n",s.c_str());
    cout << "For people who like streams: " << s << '\n';
}
```

原书 m3 的结果为 Nicholas Stroustrup。完整例多加的 !、内部零和 at 越界测试是补充。PDF 第140页声称字符串字面量本身为 const char*，应区分数组类型与指针退化。


`string` 是拥有字符序列的 regular type。
它支持复制、赋值、比较与移动，适合用作变量和数据成员。
不要把它当作多态基类使用。

`+` 可以拼接 string、字面量、C 字符串或字符。
追加内容时优先用 `+=`，意图更明确，也可能减少临时对象。
按值返回字符串可利用复制消除或移动。

`substr(pos, count)` 返回子串副本。
`replace(pos, count, replacement)` 可改变长度。
`[]` 可用于修改字符；`at()` 会检查范围，越界时抛出 out_of_range。

string 可以与其他字符串、C 字符串及字面量比较。
比较采用字符序列的字典序，并非自然语言排序。
迭代、输入与字符串流分别见第 13 章及第 11 章。

`c_str()` 返回以零结束的只读字符指针。
C++17 起，非 const string 的 `data()` 还能返回可写指针。
不能通过这个指针写入有效字符区之外，也不能擅自破坏末尾零。

string 可含内部零；C 字符串接口通常在首个零处停止。
存储重分配或对象销毁后，保存的指针与视图可能失效。
调用字符大小写转换函数前，需先把字符转为 unsigned char；转换受 C locale 影响。

普通字符串字面量的类型是 const char 数组。
传递或推导为指针时会退化为 const char*。

后缀 `s` 用于创建 `std::string`，使用前需引入 `string_literals`。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_02_string_concatenation_mutation_and_c_access.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §10.2；原书第 125—127 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>
import std;

std::string compose(const std::string& name, const std::string& domain)
{
    // 按值返回拥有字符的字符串，可以利用复制消除或移动。
    return name + '@' + domain;
}
int main()
{
    using namespace std::literals::string_literals;
    const auto address = compose("dmr", "bell-labs.com");
    std::string name{"Niels Stroustrup"};
    const auto family = name.substr(6, 10);
    name.replace(0, 5, "nicholas");
    // cctype 接口只接受 EOF 或 unsigned char 可表示的值。
    name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    name += '!';
    assert(family == "Stroustrup" && name == "Nicholas Stroustrup!");
    const auto cat = "Cat"s;
    const char* dog = "Dog";
    std::cout << address << '\n' << family << '\n' << name << '\n';
    std::printf("C access: %s; literal: %s\n", cat.c_str(), dog);
    assert(cat.data()[cat.size()] == '\0');
    // at 在越界时抛出异常；本例不执行越界下标访问。
    try { (void)cat.at(cat.size()); }
    catch (const std::out_of_range&) { std::cout << "checked access: out_of_range\n"; }
    const std::string bytes{"a\0b", 3};
    assert(bytes.size() == 3);
    std::cout << "embedded zero size: " << bytes.size() << '\n';
}
```

实际输出：

```text
dmr@bell-labs.com
Stroustrup
Nicholas Stroustrup!
C access: Cat; literal: Dog
checked access: out_of_range
embedded zero size: 3
```

### 10.2.1 string 的实现（string Implementation）

来源：书中第 127—128 页；PDF 第 140—141 页。

**原书片段与必要补全**（书第127—128页）。

```cpp
string s1{"Annemarie"};
string s2{"Annemarie Stroustrup"};
// Jchar是应用提供的字符类型，还须有适用的char_traits。
using Jstring = basic_string<Jchar>;
```

保留两个字符串及自定义字符类型任务。原图分别标记 10 与 21，包含结尾零；size() 实际为 9 与 20。图是典型表示，不能据此固定 SSO 阈值；当前容量只表示本机观察。


自行实现 string 可以帮助学习，但要达到标准库的通用性与性能并不容易。
常见实现采用短字符串优化，缩写为 SSO。

| 中文术语 | 英文术语 |
|---|---|
| 短字符串优化 | short-string optimization |

短字符串的内容放在对象内，长字符串则使用动态存储。

| 表示 | 长度记录 | 字符存储 |
|---|---|---|
| 短字符串 | 对象中的长度信息 | 对象内字符及末尾零 |
| 长字符串 | 长度、容量等信息 | 对象持有动态字符存储的地址 |

内容改变时，实现可在两种表示之间切换。
标准不保证 SSO 的布局及阈值；原书所说的约 14 字符只是经验估计。
本例容量是当前实现的观察结果。

多线程环境中的分配成本，以及长短字符串混用产生的内存碎片，都会影响性能。
SSO 常用于降低这些成本，但具体效果仍需在实际环境中测量。

`string` 是 `basic_string<char>` 的别名。
其他标准别名如下。

| 标准别名 |
|---|
| `wstring` |
| `u8string` |
| `u16string` |
| `u32string` |

自定义字符类型还须满足 char_traits 与相关操作的要求。

原书用 Jchar、Jstring 说明字符类型可扩展。
字符类型、编码、locale 是不同概念。
size 统计代码单元的数量，不保证等于 Unicode 码点数或用户感知的字符数。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_02_01_basic_string_and_storage_observations.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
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
```

实际输出：

```text
short size/capacity: 9/22
long size/capacity: 20/22
code units UTF-8/16/32: 6/2/2
```

## 10.3 字符串视图（String Views）

来源：书中第 128—130 页；PDF 第 141—143 页。

**原书片段与必要补全**（书第128—130页）。

```cpp
string cat(string_view sv1, string_view sv2)
{
    string res{sv1};
    return res += sv2;
}
void print_lower(string_view sv1)
{
    for (char ch : sv1) cout << tolower(ch);
}
```

原书 print_lower 将 tolower 返回的 int 直接插入流，会输出字符编码数值；若要输出小写字符，需先转 unsigned char 调用，再转回 char。完整例另以 span<char> 修改字符，是可写视图对照。原书 cat 的返回表达式是左值引用，会复制 res；完整例改成先追加、再 return res，以保留移动／复制消除机会。


`string_view` 是类似 `(指针, 长度)` 的连续字符只读视图。
它不拥有字符，可指向 string、数组或其他连续存储。
视图通常按值传递即可，无需复制字符。

相比 const string& 参数，视图能接受更多形式的字符存储。
传递子串时可提供指针与长度，不必创建临时 string。
从常量指针构造视图需要查找末尾零；`sv` 后缀则在编译期记录长度。

视图是范围，可用于 range-for。
它不能通过自身修改字符；可写连续序列可用 `std::span<char>`。
原书的 string_span 属于 GSL，不是标准库类型。

每次使用视图时，字符的所有者及其存储都必须仍然有效。
所有者重新分配存储，也可能使视图失效。
返回指向局部 string 的视图会悬空；运行这种代码不能验证语言规则。

原书的悬空视图片段保留如下；不执行其结果的字符访问。

```cpp
// 未定义行为：返回后局部string已销毁，再访问视图的字符会使用失效存储。
string_view bad()
{
    string s = "Once upon a time";
    return {&s[5],4};
}
```


`[]` 越界是未定义行为；`at()` 越界时抛出 out_of_range。
视图不保证末尾有零；不能任意当作 C 字符串传递。
需要所有权时，显式构造 string。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_03_borrowed_substrings_and_mutable_span.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §10.3；原书第 128—130 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

std::string cat(std::string_view left, std::string_view right)
{
    // 结果必须拥有拼接内容；不能返回指向局部字符串的视图。
    std::string result{left};
    result += right;
    return result;
}
void lower(std::span<char> text)
{
    for (char& ch : text)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
}
int main()
{
    using namespace std::literals::string_view_literals;
    std::string king{"Harold"};
    std::cout << cat(king, "William") << '\n' << cat(king, king) << '\n';
    std::cout << cat("Edward", "Stephen"sv) << '\n' << cat("Canute"sv, king) << '\n';
    std::cout << cat({king.data(), 2}, "Henry"sv) << '\n';
    std::cout << cat({king.data(), 2}, {king.data() + 2, 4}) << '\n';
    const std::string_view prefix{king.data(), 2};
    assert(prefix == "Ha");
    // 视图末尾不保证有零，输出时必须使用其长度。
    std::cout.write(prefix.data(), static_cast<std::streamsize>(prefix.size()));
    std::cout << '\n';
    try { (void)prefix.at(2); }
    catch (const std::out_of_range&) { std::cout << "view at: out_of_range\n"; }
    lower(std::span<char>{king.data(), king.size()});
    std::cout << king << '\n';
}
```

实际输出：

```text
HaroldWilliam
HaroldHarold
EdwardStephen
CanuteHarold
HaHenry
Harold
Ha
view at: out_of_range
harold
```

## 10.4 正则表达式（Regular Expressions）

来源：书中第 130—130 页；PDF 第 143—143 页。

**原书片段与必要补全**（书第130页）。

```cpp
regex pat{R"(\w{2}\s*\d{5}(-\d{4})?)"};
regex pat2{"\\w{2}\\s*\\d{5}(-\\d{4})?"};
```

两种字面量形成相同模式，原书说的“两字母”其实为两个单词字符。完整例保留原模式；将开头改成 [A-Z]{2} 是 §10.1 的补充约束。


正则表达式描述文本模式，如邮政编码或 ISO 日期。
原书为学习正则表达式引用 [Stroustrup,2009]、[Maddock,2009] 和 [Friedl,1997]；状态机实现讨论引用 [Cox,2007]。这些引用用于继续查阅，不表示标准保证某个具体实现。
`regex` 在运行期构建用于匹配的内部表示，非法模式可能抛出 regex_error。
标准不保证所有模式都能在线性时间内完成匹配，也不要求特定的状态机实现。

原书模式中 `\w{2}` 接受两个单词字符，包括数字与下划线。
`\s*` 匹配任意数量的空白，`\d{5}` 匹配五位数字。
`(-\d{4})?` 是可选的四位扩展码，包含连字符。

这个模式只验证文本形式，不核验真实地区或邮编数据库。
若要求两个大写字母，应改为 `[A-Z]{2}`。
raw string 保留反斜杠；普通字符串需要再转义一层。

| 设施 | 作用 |
|---|---|
| regex_match | 检查整个字符范围是否匹配 |
| regex_search | 在字符范围内寻找匹配子串 |
| regex_replace | 搜索匹配并替换 |
| regex_iterator | 依次访问完整匹配及其捕获组 |
| regex_token_iterator | 访问选定捕获组，或用 -1 访问未匹配部分 |

这里的“流”指文本序列，并不表示这些接口直接接受任意 istream。
正则匹配要求底层范围使用双向迭代器，不能直接使用单遍输入迭代器。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_04_regex_match_search_replace_interfaces.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §10.4；原书第 130—130 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // \w 包含数字与下划线；此模式只检查形式，不核验真实州代码。
    const std::regex pattern{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    const std::string address{"Visit TX 77845 or DC 20500-0001"};
    const bool complete = std::regex_match(address, pattern);
    std::smatch match;
    const bool found = std::regex_search(address, match, pattern);
    assert(!complete && found && match[0] == "TX 77845");
    std::cout << "complete: " << std::boolalpha << complete << "; first: " << match[0] << '\n';
    std::cout << std::regex_replace(address, pattern, "[postal code]") << '\n';
}
```

实际输出：

```text
complete: false; first: TX 77845
Visit [postal code] or [postal code]
```

### 10.4.1 搜索（Searching）

来源：书中第 130—131 页；PDF 第 143—144 页。

**原书片段与必要补全**（书第130—131页）。

```cpp
// in是成功打开的ifstream("file.txt")，pat是上一节模式。
int lineno = 0;
for (string line; getline(in,line);) {
    ++lineno;
    smatch matches;
    if (regex_search(line,matches,pat)) {
        cout << lineno << ": " << matches[0] << '\n';
        if (1 < matches.size() && matches[1].matched)
            cout << "\t: " << matches[1] << '\n';
    }
}
```

原书文件打开失败时输出 no file 并返回；完整例用 istringstream 固定输入补齐相同逐行任务。保存捕获副本和生命周期检查是补充，不将输入范围借用写成拥有字符的容器。


逐行读取文本后，可用 regex_search 查找该行中的首个匹配。
从实际文件读取时，需先检查 ifstream 是否打开；见 §11.7.2。
正则对象可在循环前构造，避免每行重复解析模式。

`smatch` 是使用 string 迭代器的 match_results。
第 0 项是完整匹配，其后是括号捕获组。
smatch 并非拥有字符串的 vector；其中的 sub_match 保存输入范围的迭代器。

可选组可能未匹配，应先检查 `matched` 再使用捕获内容。
需要在读取下一行后保留结果时，可用 `.str()` 复制为拥有字符的 string。
复制得到的字符串不再依赖原输入或 regex 的寿命。

smatch 本身借用输入字符，但不依赖搜索用 regex 的寿命。
`regex_iterator` 则同时借用输入范围与作为模式的 `regex` 对象，见 §10.4.3。

换行可包含在模式中；跨行匹配需要保留完整多行文本。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_04_01_line_search_and_capture_lifetime.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §10.4.1；原书第 130—131 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::istringstream input{"Address TX77845\nAddress DC 20500-0001\nno code\n"};
    const std::regex pattern{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    int line_number = 0;
    std::vector<std::string> saved;
    for (std::string line; std::getline(input, line);) {
        ++line_number;
        std::smatch matches;
        if (std::regex_search(line, matches, pattern)) {
            std::cout << line_number << ": " << matches[0] << '\n';
            if (matches.size() > 1 && matches[1].matched)
                std::cout << "capture: " << matches[1] << '\n';
            // sub_match 保存指向输入的迭代器；用 str() 复制后，才能在读取下一行后保留内容。
            saved.push_back(matches[0].str());
        }
    }
    assert(saved.size() == 2 && saved[1] == "DC 20500-0001");
    const std::string multiline{"first\nsecond"};
    const bool across_lines = std::regex_search(multiline, std::regex{R"(first\nsecond)"});
    assert(across_lines);
    std::cout << "multiline: " << std::boolalpha << across_lines << '\n';
    std::smatch surviving_match;
    {
        const std::regex scoped_pattern{"first"};
        const bool found = std::regex_search(multiline, surviving_match, scoped_pattern);
        if (!found) return 1;
    }
    // smatch 只借用 multiline 的字符；搜索用的 regex 已经销毁。
    assert(surviving_match[0] == "first");
    std::cout << "match after regex destruction: " << surviving_match[0] << '\n';
    std::string independent_copy;
    {
        const std::string transient{"TX77845"};
        const std::regex scoped_pattern{R"(\w{2}\d{5})"};
        std::smatch borrowed_match;
        const bool found = std::regex_search(transient, borrowed_match, scoped_pattern);
        if (!found) return 2;
        independent_copy = borrowed_match[0].str();
    }
    // 输入和模式均已销毁，复制出的 string 仍独立拥有字符。
    assert(independent_copy == "TX77845");
    std::cout << "copy after input destruction: " << independent_copy << '\n';
}
```

实际输出：

```text
1: TX77845
2: DC 20500-0001
capture: -0001
multiline: true
match after regex destruction: first
copy after input destruction: TX77845
```

### 10.4.2 正则表达式记法（Regular Expression Notation）

来源：书中第 131—135 页；PDF 第 144—148 页。

默认语法采用修改过的 ECMAScript 规则，并不等同于完整的 JavaScript 正则。

原书把标识符模式放进函数，并列展示普通字面量与 raw string；为并列编译，第二个函数加后缀。

```cpp
bool is_identifier(const string& s)
{
    regex pat{"[_[:alpha:]]\\w*"};
    return regex_match(s,pat);
}
bool is_identifier_raw(const string& s)
{
    regex pat{R"([_[:alpha:]]\w*)"};
    return regex_match(s,pat);
}
```


还可选择 basic、extended、awk、grep、egrep 等语法标志。
正则记法紧凑，但过度堆叠模式会使代码难以维护。

| 特殊字符 | 含义 |
|---|---|
| . | 单个字符；默认 ECMAScript 有换行等例外 |
| \ | 转义或引入特殊含义 |
| [、] | 字符类起止 |
| {、} | 重复次数起止 |
| (、) | 分组起止 |
| * | 重复零次或更多 |
| + | 重复一次或更多 |
| ? | 可选；跟在重复符后表示惰性 |
| \| | 备选分支 |
| ^ | 起点；字符类开头表示否定 |
| $ | 终点；多行模式影响锚点含义 |

| 重复后缀 | 次数 |
|---|---|
| {n} | 恰好 n |
| {n,} | 至少 n |
| {n,m} | n 到 m |
| * | {0,} |
| + | {1,} |
| ? | {0,1} |

`^A*B+C?$` 接受 A…B…C、BC、B。
它拒绝 AAAAA、带前导空格的 AAAABC、AABBCC。

`A{3}B{2,4}C*` 接受 AAABBC、AAABBB。
它拒绝 AABBC、AAABC、AAABBBBBCCC。

重复匹配默认采用贪婪方式；在重复符后加 `?`，可改为惰性方式。
搜索 `(ab)+` 得到 ababab，`(ab)+?` 先得到 ab。
ECMAScript 按备选顺序等规则匹配，并非所有情况都取全局最长结果。

| 字符类名 | 含义 |
|---|---|
| alnum | 字母或数字 |
| alpha | 字母 |
| blank | 空白但通常不含行分隔符 |
| cntrl | 控制字符 |
| d、digit | 十进制数字 |
| graph | 可见字符 |
| lower | 小写字符 |
| print | 可打印字符 |
| punct | 标点 |
| s、space | 空白 |
| upper | 大写字符 |
| w | 字母、数字或下划线 |
| xdigit | 十六进制数字 |

字符类名需写在 `[:name:]` 中，再加上字符类的外层方括号，例如 `[[:digit:]]`。
字符分类可能受 regex_traits 的 locale 影响。

| 缩写 | 等价形式 |
|---|---|
| \d | [[:digit:]] |
| \s | [[:space:]] |
| \w | [_[:alnum:]] |
| \D | [^[:digit:]] |
| \S | [^[:space:]] |
| \W | [^_[:alnum:]] |

| 常见但非标准缩写 | 可移植写法 |
|---|---|
| \l | [[:lower:]] |
| \u | [[:upper:]] |
| \L | [^[:lower:]] |
| \U | [^[:upper:]] |

不要依赖上述非标准含义；ECMAScript 的 `\u` 可用于 Unicode 转义。
标准正则不会自动按 Unicode 属性匹配全部语言的标识符。

| 标识符尝试 | 结果 |
|---|---|
| [:alpha:][:alnum:]* | 错误：缺外层方括号，按普通字符集合解释 |
| [[:alpha:]][[:alnum:]]* | 不接受开头下划线 |
| ([[:alpha:]]\|_)[[:alnum:]]* | 不接受后续下划线 |
| ([[:alpha:]]\|_)([[:alnum:]]\|_)* | 满足示例规则，但冗长 |
| [[:alpha:]_][[:alnum:]_]* | 满足示例规则 |
| [_[:alpha:]][_[:alnum:]]* | 同上 |
| [_[:alpha:]]\w* | 同上，较短 |

| 模式 | 接受示例 | 拒绝或边界 |
|---|---|---|
| Ax* | A、Ax、Axxxx | 可没有 x |
| Ax+ | Ax、Axxx | A |
| \d-?\d | 1-2、12 | 1--2 |
| \w{2}-\d{4,5} | Ab-1234、XX-54321、22-5432 | \w 包含数字 |
| (\d*:)?(\d+) | 12:3、1:23、123、:123 | 123: |
| (bs\|BS) | bs、BS | bS |
| [aeiouy] | a、o、u | x |
| [^aeiouy] | x、k | e |
| [a^eiouy] | a、^、o、u | ^ 非首位时是普通字符 |

| 分组模式 | 捕获数量与行为 |
|---|---|
| \d+-\d+ | 无捕获组 |
| \d+(-\d+) | 一个捕获组 |
| (\d+)(-\d+) | 两个捕获组 |
| (\s\|:\|,)*(\d*) | 两个捕获组 |
| (?:\s\|:\|,)*(\d*) | 只捕获数字，不捕获分隔符 |
| \d*\s\w+ | 无捕获组 |
| (\d*)\s(\w+) | 两个捕获组 |
| (\d*)(\s(\w+))+ | 三个捕获组，括号可以嵌套 |
| (\s*\w*)+ | 一个捕获组，只保存最后一次重复的匹配 |
| <(.*?)>(.*?)</\1> | 两个捕获组；\1 引用第一组内容 |

捕获组按左括号出现的顺序编号，从 1 开始。
第 0 项是整个匹配，不能把它算作捕获组。
反向引用可以要求闭合标签名与开始标签名一致。

内容采用惰性匹配，可以避免一次匹配跨越两个同名标签之间的全部内容。
本例只展示配对标签，不能作为通用 XML 解析器。
原书的分组数量与迭代器类别修正，另见本章开头的说明。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_04_02_regex_notation_classes_groups_and_backreferences.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §10.4.2；原书第 131—135 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // regex_match 检查全部输入，不能用局部命中代替标识符验证。
    const std::regex identifier{R"([_[:alpha:]]\w*)"};
    for (const std::string text : {"alpha", "_x2", "2bad", "has-space"})
        std::cout << text << ": " << std::boolalpha << std::regex_match(text, identifier) << '\n';
    const std::regex shape{R"(^A*B+C?$)"};
    const std::regex counted{R"(A{3}B{2,4}C*)"};
    assert(std::regex_match("BC", shape) && !std::regex_match("AABBCC", shape));
    assert(std::regex_match("AAABBC", counted) && !std::regex_match("AABBC", counted));
    const std::string repeated{"ababab"};
    std::smatch greedy, lazy;
    const std::regex greedy_pattern{R"((ab)+)"};
    const std::regex lazy_pattern{R"((ab)+?)"};
    const bool greedy_found = std::regex_search(repeated, greedy, greedy_pattern);
    const bool lazy_found = std::regex_search(repeated, lazy, lazy_pattern);
    assert(greedy_found && lazy_found);
    std::cout << "greedy: " << greedy[0] << "; lazy: " << lazy[0] << '\n';
    const std::regex separators{R"((?:\s|:|,)*(\d*))"};
    const std::string separated{": ,123"};
    std::smatch number;
    const bool number_found = std::regex_match(separated, number, separators);
    assert(number_found && number.size() == 2 && number[1] == "123");
    const std::regex nested{R"((\d*)(\s(\w+))+)"};
    assert(nested.mark_count() == 3);
    const std::regex tags{R"(<(.*?)>(.*?)</\1>)"};
    const std::string html{"Always look on the <b>bright</b> side of <b>life</b>."};
    for (std::sregex_iterator it{html.begin(), html.end(), tags}; it != std::sregex_iterator{}; ++it)
        std::cout << "tag: " << (*it)[1] << "; text: " << (*it)[2] << '\n';
    assert(tags.mark_count() == 2);
    std::cout << "capture counts nested/tags: " << nested.mark_count() << '/' << tags.mark_count() << '\n';
    // 非法模式会引发运行期异常；输入和正则对象保留到结果使用完毕。
    try { const std::regex invalid{"["}; (void)invalid; }
    catch (const std::regex_error&) { std::cout << "invalid pattern: regex_error\n"; }
}
```

实际输出：

```text
alpha: true
_x2: true
2bad: false
has-space: false
greedy: ababab; lazy: ab
tag: b; text: bright
tag: b; text: life
capture counts nested/tags: 3/2
invalid pattern: regex_error
```

### 10.4.3 迭代器（Iterators）

来源：书中第 135—136 页；PDF 第 148—149 页。

`regex_iterator` 在字符范围内反复搜索，解引用可得到一组 `match_results`。
底层字符迭代器必须是双向迭代器。

传统迭代器类别不等于 C++20 概念。

| 本机检查 | 结果 |
|---|---|
| 传统 `iterator_category` | `forward_iterator_tag` |
| C++20 `input_iterator` 概念 | 满足 |
| C++20 `forward_iterator` 概念 | 不满足 |

正则迭代器是只读的，不能递减或写入。

默认构造的迭代器表示结束。
输入字符及 regex 必须在迭代器使用期间保持有效。
因此不能直接使用 istream 的单遍输入迭代器进行匹配。

要求前导空白的模式 `\s+(\w+)` 会漏掉 aa、e、asdf。
去掉前导空白要求后，`(\w+)` 能取得全部六个词。
regex_token_iterator 的 -1 选择分隔符之间的非匹配内容。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_04_03_match_and_token_forward_iteration.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §10.4.3；原书第 135—136 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    const std::string input{"aa as; asd ++e^asdf asdfg"};
    const std::regex preceded{R"(\s+(\w+))"};
    const std::regex word{R"((\w+))"};
    std::vector<std::string> all_words;
    // 正则迭代器及其结果借用 input 和 regex；两者保持存活。
    for (std::sregex_iterator it{input.begin(), input.end(), preceded}; it != std::sregex_iterator{}; ++it)
        std::cout << "preceded: " << (*it)[1] << '\n';
    for (std::sregex_iterator it{input.begin(), input.end(), word}; it != std::sregex_iterator{}; ++it) {
        all_words.push_back((*it)[1].str());
        std::cout << "word: " << all_words.back() << '\n';
    }
    assert(all_words.size() == 6 && all_words.front() == "aa");
    const std::string csv{"one,two,three"};
    const std::regex delimiter{","};
    // -1 选择未匹配片段，而非正则捕获组。
    for (std::sregex_token_iterator it{csv.begin(), csv.end(), delimiter, -1}; it != std::sregex_token_iterator{}; ++it)
        std::cout << "token: " << *it << '\n';
    using Category = std::iterator_traits<std::sregex_iterator>::iterator_category;
    static_assert(std::is_same<Category, std::forward_iterator_tag>::value, "regex iterator is forward");
}
```

实际输出：

```text
preceded: as
preceded: asd
preceded: asdfg
word: aa
word: as
word: asd
word: e
word: asdf
word: asdfg
token: one
token: two
token: three
```

## 10.5 建议（Advice）

来源：书中第 136—136 页；PDF 第 149—149 页。

| 序号 | 原书建议 |
|---|---|
| 1 | 用 std::string 拥有字符序列；§10.2。 [CG: SL.str.1] |
| 2 | 优先字符串操作，而非 C 风格字符串函数；§10.1。 |
| 3 | string 用作变量和成员，不作基类；§10.2。 |
| 4 | 按值返回 string，利用移动与复制消除；§10.2。 [CG: F.15] |
| 5 | 用 substr 读取子串，replace 修改子串；§10.2。 |
| 6 | string 可按需要增长和缩短；§10.2。 |
| 7 | 需要范围检查时用 at；§10.2、§10.3。 |
| 8 | 已确保边界并重视速度时，可用迭代器或下标；§10.2、§10.3。 |
| 9 | 用 range-for 减少手动范围检查；§10.2、§10.3。 |
| 10 | string 输入会扩展容量，不发生固定数组溢出；§11.3。 |
| 11 | 仅在必要时用 c_str 或 data 提供 C 字符串表示；§10.2。 |
| 12 | 数值转换可用 stringstream 或泛型值提取函数；§11.7.3。 |
| 13 | basic_string 支持满足要求的其他字符类型；§10.2.1。 |
| 14 | std::string 字面量使用 s 后缀；§10.2。 [CG: SL.str.12] |
| 15 | 读取不同存储的字符序列时，参数可用 string_view；§10.3。 [CG: SL.str.2] |
| 16 | 写入字符序列时，可用 GSL string_span；§10.3。 [CG: SL.str.2] [CG: SL.str.11] |
| 17 | 视图类似附带大小的指针，不拥有字符；§10.3。 |
| 18 | std::string_view 字面量使用 sv 后缀；§10.3。 |
| 19 | 常规正则用途可使用 regex；§10.4。 |
| 20 | 除最简单的模式外，优先 raw string；§10.4。 |
| 21 | 完整输入匹配使用 regex_match；§10.4。 |
| 22 | 从输入字符序列搜索模式使用 regex_search；§10.4.1。 |
| 23 | 可选择符合不同标准的正则记法；§10.4.2。 |
| 24 | 默认记法是修改过的 ECMAScript；§10.4.2。 |
| 25 | 控制模式复杂度，避免写出难以阅读和维护的正则表达式；§10.4.2。 |
| 26 | \i 中的数字 i 反向引用前面的捕获组；§10.4.2。 |
| 27 | 重复后缀再加 ? 可使用惰性匹配；§10.4.2。 |
| 28 | 用 regex_iterator 依次搜索输入中的匹配；§10.4.3。 |

第 16 条中的 GSL 类型不是标准库设施。
现代标准库示例使用 std::span<char>，使用时同样需要满足生命周期限制。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_05_own_text_borrow_view_validate_identifier.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §10.5；原书第 136—136 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    auto owner = "first_value"s;
    const std::string_view view{owner};
    const std::regex identifier{R"([_[:alpha:]]\w*)"};
    const bool accepted = std::regex_match(view.begin(), view.end(), identifier);
    assert(accepted && view.substr(0, 5) == "first"sv);
    // 可写 span 借用同一段字符；避免增长 owner，以免使视图失效。
    std::span<char> writable{owner.data(), owner.size()};
    writable.front() = 'F';
    std::cout << "owned: " << owner << "; borrowed: " << view << '\n';
}
```

实际输出：

```text
owned: First_value; borrowed: First_value
```
