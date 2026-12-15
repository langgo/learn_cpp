# 第 10 章 字符串与正则表达式（Strings and Regular Expressions）

> 原书题辞：Prefer the standard to the offbeat. — Strunk & White

依据《A Tour of C++》第三版（2022 年出版，2023 年版权）。
来源：书中第 125—136 页；PDF 第 138—149 页。

原书以 C++20 为背景，也提到当时计划加入 C++23 的一些功能。
本教程保留原书的章节编号和全部建议；后来加入标准的内容会单独注明。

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

原书片段保留原来的类型、任务和数据；原例没有给出的应用接口会在旁边说明。
没有写出头文件的短片段，默认已经有 `import std;` 和 `using namespace std;`。使用字面量后缀前，还要引入对应的子命名空间；完整程序按自身列出的入口构建。
下面的完整示例补上输入、资源释放和错误处理，帮助实际运行检查；新增部分不算原书代码。

## 10.1 简介（Introduction）

来源：书中第 125—125 页；PDF 第 138—138 页。

文本处理是多数程序的主要工作之一。
用 `string` 保存文本后，它负责管理和释放字符存储，通常不用再自己分配字符数组。
只想读取已经存在的连续字符时，可以传 `string_view`；它不复制字符，也不负责释放原存储。

用 `regex` 写出文本应符合的形式，再检查或搜索输入；模式写法与其他常见语言相近。
字符串和正则表达式模板可以选用不同的字符类型，
但换一种字符类型，不会自动得到 Unicode 码点识别、字素分组或规范化处理；这些工作仍需另行处理。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_01_own_view_and_match_text.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §10.1；原书第 125—125 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    const std::string owner{"TX 77845"};

    // view 直接读取 owner 的字符，不复制；匹配和输出时 owner 都必须还在。
    const std::string_view view{owner};
    const std::regex pattern{R"([A-Z]{2}\s*\d{5})"};

    // 传入 view 的首尾位置；只有这整段字符都符合模式，regex_match 才返回 true。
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
// 把 name 和 domain 拼成新字符串，返回结果自己保存字符。
string compose(const string& name, const string& domain) { return name+'@'+domain; }
auto addr = compose("dmr","bell-labs.com");
// 两种写法都给原字符串追加换行；+= 直接修改已有字符串。
void m2(string& s1, string& s2) { s1=s1+'\n'; s2+='\n'; }
string name = "Niels Stroustrup";
void m3()
{
    string s = name.substr(6,10);
    name.replace(0,5,"nicholas");
    name[0] = toupper(name[0]); // 原书这个输入在 ASCII 范围内；处理其他 char 时，先转为 unsigned char 再调用。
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

原书 m3 得到 Nicholas Stroustrup；完整例另加 !、内部零和 at 越界测试。
PDF 第140页把字符串字面量写成 const char*。字面量本身是数组；在相应使用位置才会得到首字符指针，下面会区分这两种情况。


`string` 保存自己的字符，支持复制、赋值、比较和移动，适合直接作为变量或成员使用。
string 可以像普通值一样默认创建、复制、赋值和比较，符合 regular type（常规类型）的要求；它不适合用作多态基类。

`+` 可以把 string 与另一个 string、字符串字面量、C 字符串或字符拼接起来；这些重载要求至少一侧是 string。
往已有字符串后面加内容时，优先写 `+=`，直接说明修改原字符串，也可能减少临时对象。
函数可以按值返回字符串；编译器可能省掉一次复制，或把已有存储移动给结果。

`substr(pos, count)` 把指定位置的一段字符复制成新字符串，之后改原字符串不会改变它。
`replace(pos, count, replacement)` 改写原字符串的一段内容，新旧内容长度可以不同。
`[]` 可用于修改字符；`at()` 会检查范围，越界时抛出 out_of_range。

string 可以与其他字符串、C 字符串及字面量比较。
比较按字符的先后顺序进行，称为字典序；它不等同于按某种自然语言规则排序。
迭代、输入与字符串流分别见第 13 章及第 11 章。

要把字符串交给 C 接口时，`c_str()` 给出一个只读字符指针，序列末尾有零字符。
C++17 起，非 const string 的 `data()` 还能返回可写指针。
使用 `data()` 的可写指针时，只能修改已有的有效字符，不能越界或破坏最后的零字符。

string 可以保存中间含零的文本，长度也会计算这个零；C 字符串接口通常读到第一个零就停。
字符串换了存储位置或被销毁后，旧指针和旧视图可能不再指向有效字符，不能继续使用。
调用大小写转换函数前，先把 char 转成 unsigned char，避免负值超出允许范围。哪些字符算大写或小写，还受 C locale 的设置影响。

普通字符串字面量本身是一个 const char 数组，不是指针。
把这个数组传给接收指针的接口等用法时，会得到指向首字符的 const char*，这叫数组到指针的退化。

后缀 `s` 用于创建 `std::string`，使用前需引入 `string_literals`。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_02_string_concatenation_mutation_and_c_access.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §10.2；原书第 125—127 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>

import std;

// 把 name、@、domain 拼成新字符串；结果自己保存字符，不依赖参数之后是否还在。
// 按值返回时可以省掉一次复制，或移动已有存储；对应复制消除和移动。
std::string compose(const std::string& name, const std::string& domain)
{
    return name + '@' + domain;
}

int main()
{
    using namespace std::literals::string_literals;
    const auto address = compose("dmr", "bell-labs.com");
    std::string name{"Niels Stroustrup"};

    // substr 把姓氏复制到 family；之后修改 name，family 仍是 Stroustrup。
    const auto family = name.substr(6, 10);
    name.replace(0, 5, "nicholas");

    // toupper 的输入只能是 EOF 或 unsigned char 范围内的值；先转换可避免负 char 越界。
    name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    name += '!';

    assert(family == "Stroustrup" && name == "Nicholas Stroustrup!");

    const auto cat = "Cat"s;
    const char* dog = "Dog";

    std::cout << address << '\n' << family << '\n' << name << '\n';

    // %s 从指针读到第一个零；c_str() 指向 cat 的存储，cat 销毁或重分配后不能继续用旧指针。
    std::printf("C access: %s; literal: %s\n", cat.c_str(), dog);

    assert(cat.data()[cat.size()] == '\0');

    // at 检查到下标越界后抛出 out_of_range；这里用它测试错误，不执行越界 []。
    try { (void)cat.at(cat.size()); }
    catch (const std::out_of_range&) { std::cout << "checked access: out_of_range\n"; }

    // 给出长度 3，零字符也会存进去；只按零结尾读取时，在 a 后面的零处就停了。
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
// Jchar 由应用定义，还要提供适用的 char_traits。
using Jstring = basic_string<Jchar>;
```

两个字符串和自定义字符类型的任务都保留。
原图的 10 和 21 把末尾零算在内，size() 则是 9 和 20。
图只展示常见存储方式，不能据此规定短字符串最多多长；下面容量是本机的观察结果。


自行实现 string 可以帮助学习，但要达到标准库的通用性与性能并不容易。
常见实现会把较短的字符串直接放在 string 对象内部，省去一次单独分配，这叫短字符串优化（SSO）。

| 中文术语 | 英文术语 |
|---|---|
| 短字符串优化 | short-string optimization |

短字符串的内容放在对象内，长字符串则使用动态存储。

| 表示 | 长度记录 | 字符存储 |
|---|---|---|
| 短字符串 | 对象中的长度信息 | 对象内字符及末尾零 |
| 长字符串 | 长度、容量等信息 | 对象持有动态字符存储的地址 |

字符串变长或变短时，实现可以在对象内存储和动态存储之间切换。
标准没有规定对象内怎样安排字符，也没有规定多长才算短字符串；原书约 14 字符的说法只是经验估计。
本例容量是当前实现的观察结果。

多线程中分配内存需要付出成本；长短字符串交替分配还可能让空闲内存分散，影响性能。
SSO 可以减少部分小块内存分配，但是否更快、节省多少内存，要在实际程序中测量。

`string` 是 `basic_string<char>` 的别名。
其他标准别名如下。

| 标准别名 |
|---|
| `wstring` |
| `u8string` |
| `u16string` |
| `u32string` |

自定义字符类型还要提供适用的 char_traits，并支持 basic_string 需要的操作。

原书用 Jchar、Jstring 说明字符类型可扩展。
字符类型决定存储单元的类型，编码决定字符怎样写成这些单元，locale 决定部分分类和显示规则；它们不能互相代替。
size 计算存储单元的数量，也叫代码单元数量；一个 Unicode 码点或一个看到的字符可能占多个单元。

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

    // 容量是当前标准库的运行结果，不能据此规定短字符串最多多长或怎样存储。
    std::cout << "short size/capacity: " << short_text.size() << '/' << short_text.capacity() << '\n';
    std::cout << "long size/capacity: " << long_text.size() << '/' << long_text.capacity() << '\n';

    // 本例两个汉字各占三个 UTF-8 代码单元；其他字符可能占不同数量。
    const std::u8string utf8{u8"中文"};
    const std::u16string utf16{u"中文"};
    const std::u32string utf32{U"中文"};

    assert(utf8.size() == 6 && utf16.size() == 2 && utf32.size() == 2);

    // size 数的是代码单元；同一段中文在 UTF-8 中占的字节数比看到的汉字数多。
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
// 读取两段已有字符并返回新的 string；调用期间原字符必须有效。
string cat(string_view sv1, string_view sv2)
{
    string res{sv1};
    return res += sv2;
}
// 读取已有字符，调用期间原存储必须还在；原例直接输出 tolower 返回的 int。
void print_lower(string_view sv1)
{
    for (char ch : sv1) cout << tolower(ch);
}
```

原书 print_lower 直接输出 tolower 返回的 int，因此显示字符编码数值。要显示小写字符，应先转 unsigned char 后调用，再把结果转回 char。
完整例另用 span<char> 修改原字符，展示可写视图。
原书 cat 最后返回 `res += sv2`，这个表达式是左值引用，因此会复制 res；完整例先追加，再写 return res，让编译器有机会移动或省掉复制。


`string_view` 记录一段连续字符的起始位置和长度，用它可以读取这段已有字符。
它不分配或释放字符，可以读取 string、字符数组或其他连续存储；这类使用已有存储的方式称为借用。
传递视图通常按值传递即可，复制的只是位置和长度，不是字符内容。

接收 string_view 的函数既能读取 string，也能读取字符数组和一段字符范围，比只接收 const string& 更灵活。
只传一段子串时，可以给出起始指针和长度，不必先把字符复制成临时 string。
只给字符指针时，构造视图要查找末尾零才能确定长度；使用 `sv` 字面量时，长度在编译时就已确定。

视图是范围，可用于 range-for。
不能通过 string_view 改字符；如果要直接修改已有字符，可以用 `std::span<char>`。
原书的 string_span 属于 GSL，不是标准库类型。

读取视图时，原字符存储必须还在，也不能已经被替换到其他位置；视图不会让原对象多活一会儿。
例如 string 为增长内容重新分配存储后，旧视图可能仍指向旧位置，不能继续读取。
函数结束时局部 string 会销毁；返回的视图只留下旧位置，再读字符就是使用失效存储，称为悬空。一次运行看起来正常，也不能证明这种代码有效。

原书的悬空视图片段保留如下；不执行其结果的字符访问。

```cpp
// 未定义行为：函数返回后局部 string 已销毁，再读视图字符就是读取已经失效的存储。
string_view bad()
{
    string s = "Once upon a time";
    return {&s[5],4};
}
```


`[]` 越界是未定义行为；`at()` 越界时抛出 out_of_range。
视图不保证末尾有零；不能任意当作 C 字符串传递。
如果结果要在原存储销毁后继续使用，就把字符复制成 string，由结果自己管理存储。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_03_borrowed_substrings_and_mutable_span.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §10.3；原书第 128—130 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

// 读取 left 和 right 指向的现有字符，调用期间这些字符必须有效；返回的新 string 自己保存结果。
// 结果的字符不会随着函数内局部变量的销毁而失效。
std::string cat(std::string_view left, std::string_view right)
{
    std::string result{left};
    result += right;
    return result;
}

// 直接把 text 指向的字符改成小写；span 不负责释放，调用期间原来的可写存储必须还在。
void lower(std::span<char> text)
{
    // tolower 只接受 EOF 或 unsigned char 范围内的值；先转换，再把结果转回 char。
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

    // prefix 后面不一定是零字符；同时传入指针和长度，只输出它包含的两个字符。
    std::cout.write(prefix.data(), static_cast<std::streamsize>(prefix.size()));
    std::cout << '\n';

    try { (void)prefix.at(2); }
    catch (const std::out_of_range&) { std::cout << "view at: out_of_range\n"; }

    // 只改 king 里现有的字符，没有换存储；prefix 仍能读取同一位置，也会看到修改。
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

两种字面量得到相同模式。原书说的“两字母”实际会接受两个单词字符，包括数字和下划线。
完整例保留原模式；§10.1 的补充例把开头改成 [A-Z]{2}，才要求两个大写字母。


正则表达式描述文本模式，如邮政编码或 ISO 日期。
原书为学习正则表达式引用 [Stroustrup,2009]、[Maddock,2009] 和 [Friedl,1997]；状态机实现讨论引用 [Cox,2007]。这些引用用于继续查阅，不表示标准保证某个具体实现。
构造 regex 时会在运行期解析模式，准备后面的匹配；模式写错时可能抛出 regex_error。
复杂模式的匹配时间不一定只随输入长度成比例增长；标准也没有规定必须使用哪一种状态机实现。

原书模式中 `\w{2}` 接受两个单词字符，包括数字与下划线。
`\s*` 匹配任意数量的空白，`\d{5}` 匹配五位数字。
`(-\d{4})?` 是可选的四位扩展码，包含连字符。

这个模式只检查字符写法，不会确认地区是否真实、邮编是否存在。
若要求两个大写字母，应改为 `[A-Z]{2}`。
raw string 可以直接写模式里的反斜杠；普通字符串要用两个反斜杠才能保留一个。

| 设施 | 作用 |
|---|---|
| regex_match | 检查整个字符范围是否匹配 |
| regex_search | 在字符范围内寻找匹配子串 |
| regex_replace | 找到符合模式的片段，替换后返回新字符串 |
| regex_iterator | 逐次搜索，读取每次找到的内容和括号保存的部分 |
| regex_token_iterator | 读取指定括号组，或用 -1 读取没有被模式匹配的部分 |

这里的“流”指文本序列，并不表示这些接口直接接受任意 istream。
匹配函数需要能在输入中前进和后退的双向迭代器；只能向前读一次的输入迭代器不能直接使用。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_04_regex_match_search_replace_interfaces.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §10.4；原书第 130—130 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    // \w 也接受数字和下划线；这个模式只检查写法，不查真实州代码或邮编。
    const std::regex pattern{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    const std::string address{"Visit TX 77845 or DC 20500-0001"};
    const bool complete = std::regex_match(address, pattern);
    std::smatch match;
    const bool found = std::regex_search(address, match, pattern);

    assert(!complete && found && match[0] == "TX 77845");

    std::cout << "complete: " << std::boolalpha << complete << "; first: " << match[0] << '\n';

    // 把句子中的两个邮编都替换掉，返回新字符串，address 本身没有改动。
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
// in 已成功打开 file.txt，类型是 ifstream；pat 使用上一节的模式。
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

原书在文件打开失败时输出 no file 并返回；完整例用 istringstream 提供固定文本，仍逐行查找。
完整例还检查了复制保存和对象销毁后的结果。匹配结果直接读取原输入；只有复制出的 string 才自己保存字符。


逐行读取文本后，可用 regex_search 查找该行中的首个匹配。
从实际文件读取时，需先检查 ifstream 是否打开；见 §11.7.2。
同一模式用于多行时，在循环前构造 regex，避免每读一行都重新解析模式。

`smatch` 是使用 string 迭代器的 match_results。
第 0 项保存整段找到的内容，后面的项保存括号内的部分，这些部分称为捕获组。
smatch 没有把字符复制成一个个 string；sub_match 只记住原输入中的首尾迭代器。

可选括号组可能没有参与这次匹配；先检查 `matched` 是否为 true，再读取它的内容。
下一次 getline 会改写 line；要留下本行匹配内容，就先用 `.str()` 把字符复制成 string。
复制得到的字符串不再依赖原输入或 regex 的寿命。

只要输入字符仍有效，已经得到的 smatch 仍能读取结果，即使搜索用的 regex 已销毁。
regex_iterator 还要继续搜索，所以输入字符和模式 regex 都必须存在，见 §10.4.3。

模式可以包含换行；要跨行匹配，就把多行字符一起交给搜索，而不是分别处理每行。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_04_01_line_search_and_capture_lifetime.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §10.4.1；原书第 130—131 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    std::istringstream input{"Address TX77845\nAddress DC 20500-0001\nno code\n"};

    // 括号保存可选的 -四位数字；没有这个后缀时，组还在，但 matched 是 false。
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

            // 匹配结果指向当前 line 的字符；str() 复制这段字符，下一次改写 line 后副本仍能用。
            saved.push_back(matches[0].str());
        }
    }

    assert(saved.size() == 2 && saved[1] == "DC 20500-0001");

    // 逐行读取不会把两行一起交给搜索；这里保留中间换行，才能搜索跨行文本。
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

    // 模式已经销毁，但 multiline 的字符还在，所以还能读取匹配结果。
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

    // 原输入和模式都已销毁；independent_copy 保存了自己的字符，仍能读取。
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

默认按修改过的 ECMAScript 规则解析模式；不能假定 JavaScript 支持的所有正则写法都能在这里使用。

原书把标识符模式放进函数，并列展示普通字面量与 raw string；为并列编译，第二个函数加后缀。

```cpp
// 检查 s 的全部字符是否符合示例标识符规则，不只搜索其中一段。
bool is_identifier(const string& s)
{
    regex pat{"[_[:alpha:]]\\w*"};
    return regex_match(s,pat);
}
// 使用 raw string 写同一模式，仍检查整段输入。
bool is_identifier_raw(const string& s)
{
    regex pat{R"([_[:alpha:]]\w*)"};
    return regex_match(s,pat);
}
```


还可选择 basic、extended、awk、grep、egrep 等语法标志。
正则可以写得很短，但把太多条件挤在一个模式里，会让人难以检查和修改。

| 特殊字符 | 含义 |
|---|---|
| . | 单个字符；默认 ECMAScript 有换行等例外 |
| \ | 转义或引入特殊含义 |
| [、] | 字符类起止 |
| {、} | 重复次数起止 |
| (、) | 分组起止 |
| * | 重复零次或更多 |
| + | 重复一次或更多 |
| ? | 单独使用表示零次或一次；跟在重复符后让它先尝试少取 |
| \| | 备选分支 |
| ^ | 匹配起点；放在字符类开头时，表示排除列出的字符 |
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

重复量词默认先尝试多取字符，这叫贪婪匹配；在量词后加 `?`，会先尝试少取，叫惰性匹配。
搜索 `(ab)+` 得到 ababab，`(ab)+?` 先得到 ab。
匹配还要遵守备选分支的顺序等规则；贪婪不表示在所有可能结果中一定选最长的一段。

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
哪些字符算字母、数字或空白，还可能受 regex_traits 使用的 locale 设置影响。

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
标准正则不会自动查 Unicode 属性，也不能靠这个模式识别所有语言的标识符。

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
第 0 项是完整命中，捕获组数量只计算括号保存的部分。
用反向引用重复第 1 组的内容，可以要求结束标签的名字与开始标签一致。

对这里的标签文本先少取字符，可以在第一个合适的结束标签处停下，避免把两组同名标签之间的内容都合成一次匹配。
这只适用于示例中的简单配对标签，不能用来解析任意 XML。
原书的分组数量与迭代器类别修正，另见本章开头的说明。

完整补充示例：[实现文件](../examples/10_strings_and_regex/10_04_02_regex_notation_classes_groups_and_backreferences.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §10.4.2；原书第 131—135 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    // 验证标识符要检查全部字符；句子里只找到一个合格片段还不够。
    const std::regex identifier{R"([_[:alpha:]]\w*)"};

    for (const std::string text : {"alpha", "_x2", "2bad", "has-space"})
        std::cout << text << ": " << std::boolalpha << std::regex_match(text, identifier) << '\n';

    const std::regex shape{R"(^A*B+C?$)"};
    const std::regex counted{R"(A{3}B{2,4}C*)"};

    assert(std::regex_match("BC", shape) && !std::regex_match("AABBCC", shape));
    assert(std::regex_match("AAABBC", counted) && !std::regex_match("AABBC", counted));

    const std::string repeated{"ababab"};
    std::smatch greedy, lazy;

    // 在 ababab 中搜索时，+ 先多取而得到 ababab，+? 先少取而得到 ab。
    const std::regex greedy_pattern{R"((ab)+)"};
    const std::regex lazy_pattern{R"((ab)+?)"};
    const bool greedy_found = std::regex_search(repeated, greedy, greedy_pattern);
    const bool lazy_found = std::regex_search(repeated, lazy, lazy_pattern);

    assert(greedy_found && lazy_found);

    std::cout << "greedy: " << greedy[0] << "; lazy: " << lazy[0] << '\n';

    // (?:...) 把几个分隔符写成一组但不保存结果；这里只把数字保存为第 1 个捕获组。
    const std::regex separators{R"((?:\s|:|,)*(\d*))"};
    const std::string separated{": ,123"};
    std::smatch number;
    const bool number_found = std::regex_match(separated, number, separators);

    assert(number_found && number.size() == 2 && number[1] == "123");

    const std::regex nested{R"((\d*)(\s(\w+))+)"};

    assert(nested.mark_count() == 3);

    // 结束标签必须重复第 1 组的标签名；这里只演示简单配对，不能解析任意 HTML。
    const std::regex tags{R"(<(.*?)>(.*?)</\1>)"};
    const std::string html{"Always look on the <b>bright</b> side of <b>life</b>."};

    for (std::sregex_iterator it{html.begin(), html.end(), tags}; it != std::sregex_iterator{}; ++it)
        std::cout << "tag: " << (*it)[1] << "; text: " << (*it)[2] << '\n';

    assert(tags.mark_count() == 2);

    std::cout << "capture counts nested/tags: " << nested.mark_count() << '/' << tags.mark_count() << '\n';

    // 构造 [ 这个不完整模式会抛出 regex_error；前面的搜索使用期间，输入和模式都还在。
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

递增 regex_iterator 会在后面的字符中继续搜索；解引用后得到这次找到的 match_results。
底层字符迭代器必须是双向迭代器。

旧的 iterator_category 和 C++20 的迭代器概念检查不是同一套要求；名字相近也不一定得到同样结论。

| 本机检查 | 结果 |
|---|---|
| 传统 `iterator_category` | `forward_iterator_tag` |
| C++20 `input_iterator` 概念 | 满足 |
| C++20 `forward_iterator` 概念 | 不满足 |

正则迭代器是只读的，不能递减或写入。

用默认构造的迭代器作结束标记；搜索结束后，当前迭代器会与它相等。
只要迭代器还要读取或搜索，输入字符和 regex 对象就都不能销毁。
因此不能直接使用 istream 的单遍输入迭代器进行匹配。

要求前导空白的模式 `\s+(\w+)` 会漏掉 aa、e、asdf。
去掉前导空白要求后，`(\w+)` 能取得全部六个词。
用 regex_token_iterator 的 -1，可以直接读取分隔符没有匹配的文本，例如逗号之间的单词。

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

    // 迭代器继续搜索时需要 input 和模式都还在；已经找到的字符结果直接读取 input。
    for (std::sregex_iterator it{input.begin(), input.end(), preceded}; it != std::sregex_iterator{}; ++it)
        std::cout << "preceded: " << (*it)[1] << '\n';

    // word 不要求前面有空白，所以开头的 aa 和标点旁的单词也能找到。
    for (std::sregex_iterator it{input.begin(), input.end(), word}; it != std::sregex_iterator{}; ++it) {
        // str() 把单词字符复制到 vector，保存的字符串之后可独立使用。
        all_words.push_back((*it)[1].str());
        std::cout << "word: " << all_words.back() << '\n';
    }

    assert(all_words.size() == 6 && all_words.front() == "aa");

    const std::string csv{"one,two,three"};
    const std::regex delimiter{","};

    // -1 读取逗号没有匹配的部分，也就是逗号之间的文本。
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
| 1 | 用 std::string 保存文本，由它管理和释放字符存储；§10.2。 [CG: SL.str.1] |
| 2 | 需要拼接、查找或修改文本时，优先用 string 的操作；§10.1。 |
| 3 | 直接把 string 放在变量或成员中，不把它当作基类；§10.2。 |
| 4 | 按值返回保存字符的 string，让编译器有机会移动存储或省掉复制；§10.2。 [CG: F.15] |
| 5 | 用 substr 复制一段子串，用 replace 改写原字符串的一段；§10.2。 |
| 6 | 添加或删除字符时，string 会按需要改变大小；§10.2。 |
| 7 | 需要检查下标是否越界时用 at，出错会抛出异常；§10.2、§10.3。 |
| 8 | 已经保证不会越界，且重视访问开销时，可以用迭代器或下标；§10.2、§10.3。 |
| 9 | 要逐个访问范围里的字符时，用 range-for 减少手写边界判断；§10.2、§10.3。 |
| 10 | 读取到 string 时它会增长，不受预设字符数组大小限制；分配仍可能失败；§11.3。 |
| 11 | C 接口需要字符指针时，再用 c_str 或 data，并确认长度和零结尾要求；§10.2。 |
| 12 | 在数值与文本间转换时，可以用 stringstream 或基于流读取的转换函数；§11.7.3。 |
| 13 | 需要其他字符类型时，可以使用 basic_string，但字符类型要支持它要求的操作；§10.2.1。 |
| 14 | 字面量后加 s 可直接创建 std::string，使用前引入对应后缀；§10.2。 [CG: SL.str.12] |
| 15 | 函数只读取已有连续字符时，可用 string_view 接收，不必先复制成 string；§10.3。 [CG: SL.str.2] |
| 16 | 要改写已有字符时，原书建议用 GSL string_span，使用时原存储必须有效；§10.3。 [CG: SL.str.2] [CG: SL.str.11] |
| 17 | 视图只记录字符位置和长度，不负责释放字符；使用时原数据必须还在；§10.3。 |
| 18 | 字面量后加 sv 可创建 std::string_view，不复制字面量字符；§10.3。 |
| 19 | 需要按模式检查或搜索文本时，可以使用 regex；§10.4。 |
| 20 | 模式包含反斜杠等字符时，优先用 raw string，减少多一层转义；§10.4。 |
| 21 | 整段输入都要符合模式时，用 regex_match；§10.4。 |
| 22 | 只需在文本中找到一段符合模式的内容时，用 regex_search；§10.4.1。 |
| 23 | 构造 regex 时，可以选择 basic、extended 等不同正则语法；§10.4.2。 |
| 24 | 没有另选语法时，regex 使用修改过的 ECMAScript 规则；§10.4.2。 |
| 25 | 控制模式复杂度，避免写出难以阅读和维护的正则表达式；§10.4.2。 |
| 26 | \i 中的数字 i 指定前面的捕获组，要求再匹配同一段字符；§10.4.2。 |
| 27 | 重复量词后再加 ?，会先尝试少取字符，也就是惰性匹配；§10.4.2。 |
| 28 | 用 regex_iterator 逐次搜索，再读取每次找到的内容；§10.4.3。 |

第 16 条说的是 GSL 提供的类型，它不属于标准库。
现代标准库示例用 std::span<char> 直接修改已有字符；使用时原存储必须还在，span 不负责释放它。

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

    // view.substr 直接读取前五个字符，没有复制新字符串；这里比较它是否为 first。
    assert(accepted && view.substr(0, 5) == "first"sv);

    // writable 直接改写 owner 的字符；如果增长字符串使存储换了位置，旧视图就不能再用。
    std::span<char> writable{owner.data(), owner.size()};

    // owner 里有字符，只改首字符不会换存储，所以 view 也会读到 F。
    writable.front() = 'F';

    std::cout << "owned: " << owner << "; borrowed: " << view << '\n';
}
```

实际输出：

```text
owned: First_value; borrowed: First_value
```
