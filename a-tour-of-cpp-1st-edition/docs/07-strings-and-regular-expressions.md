# 第 7 章 字符串与正则表达式（Strings and Regular Expressions）

> 优先采用规范写法，少用偏门写法。—— Strunk & White

依据《A Tour of C++》（2014）第 7 章。
原书采用 C++11。
来源：书中第 75—84 页，PDF 第 86—95 页。

下文保留原编号与全部建议；与原书不同的修正、后续标准补充分别说明。

本章完整代码均已使用 Clang 的 C++23 模式编译运行。
编译时启用 `-Wall -Wextra -Wpedantic -Wshadow -Werror -pthread`。
所有示例也已按最低标准 C++11 编译运行。

从 `a-tour-of-cpp-1st-edition/` 目录执行，任选对应文件：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/07_strings_and_regex/07_01_regex_search_and_full_match.cpp -o /tmp/cpp-tour-07-01
/tmp/cpp-tour-07-01
```

## 7.1 简介（Introduction）

来源：书中第 75—75 页；PDF 第 86—86 页。

文本处理是多数程序的主要工作之一。
标准库的 `std::string` 管理字符序列，减少通过指针操作 C 风格字符数组的需要。
`std::regex` 用正则表达式（regular expression）描述和查找文本模式。

`std::regex` 的记法与其他现代语言中的正则表达式接近。

字符串和正则表达式都建立在字符类型模板之上，可以选用不同字符类型。
因此可以存储 Unicode 代码单元，但这不意味着 `std::regex` 自动支持全部 Unicode 属性匹配。
**补充示例：** 原书 §7.1 没有日期程序；它在 §7.3 提到日期格式。下面从一段文本中提取日期；模式只检查文本格式，不验证月份和日期是否真实存在。

匹配操作先执行，再用 `assert` 检查结果。
定义 `NDEBUG` 时，断言不求值；必要操作不能只放在断言中。

完整示例：[实现文件](../examples/07_strings_and_regex/07_01_regex_search_and_full_match.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§7.1；原书第 75 页。
// 来源说明：补充示例：原书引言没有日期程序，日期格式来自稍后的正则节。
// 教学重点：文本处理简介：字符串拥有内容，正则区分局部搜索与完整匹配。

#include <cassert>
#include <iostream>
#include <regex>
#include <string>

int main()
{
    // string 管理存储，regex 识别文本模式。
    // text 按值拥有字符存储，离开作用域时由 string 自动释放。
    const std::string text = "release: 2009-06-07";
    // C++11 原始字符串保留反斜杠；模式只检查四位年、两位月和日，不验证日历日期。
    const std::regex date{R"(\d{4}-\d{2}-\d{2})"};
    // smatch 保存指向输入的迭代器；这里 text 存活且未修改，匹配结果才能继续使用。
    std::smatch match;
    // search 允许前后存在其他文本；索引 0 表示找到的完整片段。
    // 匹配必须执行；assert 在定义 NDEBUG 时不会求值。
    const bool found = std::regex_search(text, match, date);
    assert(found);
    if (!found) return 1;
    std::cout << match[0] << '\n';
    // match 要求整个输入匹配，前缀 release: 使本次完整匹配失败。
    const bool whole = std::regex_match(text, date);
    assert(!whole);
    std::cout << "whole input: " << std::boolalpha << whole << '\n';
}
```

实际输出：

```text
2009-06-07
whole input: false
```

## 7.2 字符串（Strings）

来源：书中第 75—77 页；PDF 第 86—88 页。

使用 `std::string` 声明需要拥有字符内容的变量。
`+` 表示拼接，支持字符串、字符串字面量、C 风格字符串和单个字符。
两个操作数不能都是普通字符串字面量；至少一方须能使用 `string` 的拼接运算符。

原书的 `compose()` 按值返回 `dmr@bell-labs.com`。
借助 C++11 的移动构造和复制消除，按值返回长字符串时不一定要复制全部字符。

末尾追加优先用 `+=`。
`s = s + '\n'` 与 `s += '\n'` 产生相同内容。
后者直接表达追加，写法较短，也可能少构造一次临时对象。

字符串内容可修改，支持赋值、下标访问、子串提取、替换、比较、遍历和流输入输出。

| 操作 | 行为与限制 |
|---|---|
| `substr(pos, count)` | 返回子串的独立副本；索引从 0 开始，`count` 是长度 |
| `replace(pos, count, value)` | 替换指定区间；新旧内容长度可以不同 |
| `operator[]` | 访问字符，不保证越界时抛出异常；有效字符下标小于 `size()` |
| `at(pos)` | 越界抛出 `std::out_of_range` |
| `==`、`!=`、关系比较 | 比较内容，可与 `string` 或字符串字面量比较 |
| 迭代器 | 与容器一样遍历字符 |
| `c_str()` | 提供以 `\0` 结尾的只读字符序列，供需要 C 接口的代码使用 |

原例从 `Niels Stroustrup` 的位置 6 开始取子串。
该位置之后恰好还有 10 个字符，复制后得到 `Stroustrup`。
请求长度不超过剩余长度时，`substr()` 返回所请求的字符数；超过时，只复制到字符串末尾。

再将前 5 个字符换成 `nicholas`，最后把首字母转成大写。
`std::toupper()` 的参数须为 `unsigned char` 可表示的值或 `EOF`。
示例先转为 `unsigned char`，避免带符号 `char` 的负值触发未定义行为。

`c_str()` 不转移所有权。
指针只借用字符串的内部存储，禁止通过它修改字符。
字符串销毁后指针失效。

可能重分配或改变存储的操作，如 `append()`、`replace()`、赋值等，也可能使原指针失效。
修改后需要重新调用 `c_str()`。
不能保存临时字符串的 `c_str()` 指针供完整表达式结束后使用。

字符串内部可以含有 `\0`。
C 字符串接口在第一个 `\0` 处结束，而 `string::size()` 仍计入全部内容。

原书比较字符串对象与字面量的 `respond()` 如下；`incantation` 由应用设置，具体处理在原书中省略。

```cpp
// 接口片段：需要 <string>，原书以注释省略实际响应。
std::string incantation;
void respond(const std::string& answer)
{
    if (answer == incantation) {
        // 执行 incantation 对应操作。
    } else if (answer == "yes") {
        // 执行 yes 对应操作。
    }
}
```

原书的 `print()` 保留 C 接口与流接口的两条提示语；需要 `<cstdio>`、`<iostream>`、`<string>`。

```cpp
void print(const std::string& s)
{
    std::printf("For people who like printf: %s\n", s.c_str());
    std::cout << "For people who like streams: " << s << '\n';
}
```

下方程序保留拼接、姓名替换及两类输出操作，提示语缩短为 `C interface`／`stream`；新增 `at()` 边界验证。

完整示例：[实现文件](../examples/07_strings_and_regex/07_02_string_editing_and_c_str_borrowing.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§7.2；原书第 75—77 页。
// 来源说明：原例补全：保留邮箱、姓名与追加意图，增加 at 验证，printf/流提示语作了缩短。
// 教学重点：字符串操作：按值拼接、子串副本、范围检查与 c_str 的借用边界。

#include <cassert>
#include <cctype>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

// 参数引用只借用调用方字符串；返回值则拥有拼接后的独立内容。
std::string compose(const std::string& name, const std::string& domain)
{
    // string 的 + 执行拼接；按值返回可受益于复制消除或 C++11 移动语义。
    return name + '@' + domain;
}

int main()
{
    const auto address = compose("dmr", "bell-labs.com");
    assert(address == "dmr@bell-labs.com");
    std::cout << address << '\n';

    std::string name = "Niels Stroustrup";
    // 索引从 0 开始，位置 6 后恰有 10 个字符；substr 返回副本，不借用 name。
    const auto surname = name.substr(6, 10);
    // 把 5 个字符替换为 8 个字符，长度可以改变；独立的 surname 副本不受影响。
    name.replace(0, 5, "nicholas");
    // cctype 接受 unsigned char 可表示的值或 EOF。
    // 先转 unsigned char，避免负 char 值违反 toupper 的参数要求；name 非空才能访问首字符。
    name[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
    assert(surname == "Stroustrup" && name == "Nicholas Stroustrup");
    std::cout << surname << '\n' << name << '\n';

    std::string first = "yes";
    // 复制产生独立字符串；后面的 == 比较内容，而不是内部存储地址。
    std::string second = first;
    // 先拼接再赋值与使用 += 追加，得到的内容相同；+= 更直接地表达对原字符串的修改。
    first = first + '\n';
    second += '\n';
    assert(first == second);
    std::cout << "append equal: " << std::boolalpha << (first == second) << '\n';
    std::cout << "answer yes: " << (second.substr(0, 3) == "yes") << '\n';
    std::size_t count = 0;
    // 范围遍历复制每个字符，不修改源串；这里的计数验证姓氏中没有空格。
    for (char ch : surname) {
        if (ch != ' ') ++count;
    }
    assert(count == surname.size());
    if (count != surname.size()) return 1;
    // at 做范围检查，size() 已越过最后一个有效字符，必须抛出 out_of_range。
    try {
        static_cast<void>(name.at(name.size()));
        return 1;
    } catch (const std::out_of_range&) {
        std::cout << "at: out_of_range\n";
    }
    // 此调用期间 name 存活且未被修改，c_str() 指针有效。
    // c_str() 返回借用的零终止数组，不能通过它写入或释放内存。
    // 字符串销毁或某些修改可能使旧指针失效；此处直接调用 C 接口，不保存指针。
    std::printf("C interface: %s\n", name.c_str());
    // 流直接处理 string 的完整长度；C 的 %s 则在首个零字符处停止。
    std::cout << "stream: " << name << '\n';
}
```

实际输出：

```text
dmr@bell-labs.com
Stroustrup
Nicholas Stroustrup
append equal: true
answer yes: true
at: out_of_range
C interface: Nicholas Stroustrup
stream: Nicholas Stroustrup
```

### 7.2.1 string 的实现（string Implementation）

来源：书中第 77—78 页；PDF 第 88—89 页。

实现字符串类适合作为练习；通用程序通常直接使用标准库 `string`。
自行实现的首个版本，往往难以同时达到标准实现的接口便利性和性能。

原书介绍短字符串优化（short-string optimization，SSO）。
实现可把较短内容保存在字符串对象内部，把较长内容放在动态分配的存储中。
`Annemarie` 和 `Annemarie Stroustrup` 用来说明两种布局。

内容变长或缩短时，实现会按需要调整存储方式。

| 典型表示 | 存储方式 | 原书说明的动机 |
|---|---|---|
| 短字符串 | 对象内部保存字符及终止符 | 避免单独分配内存 |
| 长字符串 | 对象保存指向动态存储的指针等信息 | 支持较长内容 |

SSO、短字符串阈值、对象布局以及缩短后是否释放原有容量，都属于实现选择，标准不保证。
原书图中的 10、21 对应字符序列连同终止符的空间示意；`size()` 分别为 9、20。
不应根据这两个字符串断言当前实现必然使用哪一种表示。

实际性能取决于运行环境。
多线程程序中的分配开销，以及大量不同长度字符串造成的内存碎片，是广泛采用 SSO 的原因。
本例只验证内容和长度，不从地址或容量推导标准结论。

`std::string` 是 `std::basic_string<char>` 的别名。
`basic_string` 还具有字符特征和分配器参数，通常使用默认值。
原书以假设的日文字符类型 `Jchar`、别名 `Jstring` 说明字符类型可扩展。

原书用如下简化声明说明字符类型参数；完整标准库模板还有字符特征和分配器参数。原页 `using string = basic_string<char>` 末尾缺少分号，下面补齐。

```cpp
// 接口草图片段：这里的 basic_string 不是重新定义 std::basic_string。
template<typename Char> class basic_string;
using string = basic_string<char>;
using Jstring = basic_string<Jchar>; // Jchar 是假设的日文字符类型，需应用先定义。
```

下方 UTF-16 程序是基于该主题的标准字符类型补充，不是原书的 `Jchar` 实现。

自定义字符类型还须提供符合要求的字符特征等支持，不能任意替换类型后便假定所有接口可用。
C++11 已提供 `u16string`、`u32string`。
`wstring` 使用 `wchar_t`；这些类型均位于 `std`。

这些字符串按代码单元计算长度，长度不一定等于用户看到的字符数。

完整示例：[实现文件](../examples/07_strings_and_regex/07_02_01_basic_string_growth_and_code_units.cpp)。最低标准：C++11。

```cpp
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
```

实际输出：

```text
Annemarie: 9
Annemarie Stroustrup: 20
short again: Annemarie
UTF-16 code units: 2
```

## 7.3 正则表达式（Regular Expressions）

来源：书中第 78—78 页；PDF 第 89—89 页。

`<regex>` 提供正则表达式类和匹配操作。
可以用模式描述美国邮政编码、ISO 风格日期等文本格式，再到输入中查找。
正则表达式对象在运行时根据模式构造；语法错误可以抛出 `std::regex_error`。

原书邮编模式是 `\w{2}\s*\d{5}(-\d{4})?`。
它要求两个单词字符，随后可有空白，再接五位数字；末尾可有连字符和四位数字组成的后缀。
原书把 `\w{2}` 解释成两个字母；准确含义还包括数字和下划线。

因此示例也接受 `22 12345`。
要求两个大写 ASCII 字母时可改用 `[A-Z]{2}`。
即使如此，模式仍只检查格式，不确认州缩写与邮编的实际对应关系。

原始字符串字面量（raw string literal，C++11）从 `R"(` 开始，到 `)"` 结束。
反斜杠直接保留，适合正则表达式。
普通字符串中的 `\d` 须写成 `\\d`，因为 C++ 字符串解析先于正则表达式解析。

示例用两种写法匹配同一组数据。

| 接口 | 用途 |
|---|---|
| `regex_match()` | 整个字符范围必须匹配模式 |
| `regex_search()` | 在字符范围中查找一个匹配片段 |
| `regex_replace()` | 查找匹配片段并替换，生成结果字符串或写到输出迭代器 |
| `regex_iterator` | 逐个访问匹配结果，也能访问其中捕获组 |
| `regex_token_iterator` | 访问选定的捕获组；索引 `-1` 访问未匹配片段 |

原书把输入称作数据流。
这些接口实际处理字符串或迭代器范围，不能直接把 `istream` 传给 `regex_search()`。
可先逐行读入字符串，再搜索每行；任意长输入仍受存储和实现性能限制。

原书参考：[Stroustrup,2009]、[Maddock,2009]。
另见 [Friedl,1997]；完整书目见第 14 章。

完整示例：[实现文件](../examples/07_strings_and_regex/07_03_raw_patterns_and_postal_matching.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§7.3；原书第 78 页。
// 来源说明：原例补全：保留邮编模式，固定匹配数据、替换和字母限制为补充。
// 教学重点：正则表达式：原始字符串、邮编模式及匹配和替换的区别。

#include <cassert>
#include <iostream>
#include <regex>
#include <string>

int main()
{
    // 保留原书模式：\w 也包括数字和下划线，并非仅字母。
    // 两个单词字符、零个以上空白、五位数字，以及可选的连字符和四位数字后缀。
    // regex 构造在运行时处理模式；这里复用同一对象，默认记法是 ECMAScript。
    const std::regex postal{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    // 普通字符串先经过 C++ 转义解析，所以反斜杠需写两次；原始字符串不需要这一层转义。
    const std::regex escaped{"\\w{2}\\s*\\d{5}(-\\d{4})?"};
    // 每项构造为独立字符串；两个模式都检查完整输入，验证两种字面量写法语义相同。
    for (const std::string code : {"TX77845", "DC 20500-0001", "22 12345"}) {
        const bool raw_matched = std::regex_match(code, postal);
        const bool escaped_matched = std::regex_match(code, escaped);
        assert(raw_matched && escaped_matched);
        if (!raw_matched || !escaped_matched) return 1;
        std::cout << code << ": true\n";
    }
    // replace 生成新字符串，保留未匹配的前后文本，不改写这个 const 输入。
    const std::string text = "ship to TX77845 today";
    std::cout << std::regex_replace(text, postal, "[postal]") << '\n';
    // 将前缀限制为两个大写 ASCII 字母；这仍只是格式检查，不验证真实州名与邮编的关系。
    const std::regex letters{R"([A-Z]{2}\s*\d{5}(-\d{4})?)"};
    const bool rejected = !std::regex_match(std::string{"22 12345"}, letters);
    assert(rejected);
    std::cout << "letters only rejects 22: " << std::boolalpha << rejected << '\n';
}
```

实际输出：

```text
TX77845: true
DC 20500-0001: true
22 12345: true
ship to [postal] today
letters only rejects 22: true
```

### 7.3.1 搜索（Searching）

来源：书中第 78—79 页；PDF 第 89—90 页。

寻找输入中的局部片段时，使用 `regex_search()`。
下面逐行读取文本，记录行号，输出邮编以及可选后缀。
内存流提供可重复的输入；换成成功打开的 `ifstream` 后，读取与匹配循环无需改变。

文件流的打开和清理见 [8.7](08-io-streams.md#87-文件流file-streams)。
原书文件例在打开失败时报告 `no file`；实际程序还应停止这条读取路径。

`regex_search(line, matches, pattern)` 找到匹配时返回 `true`，并填充结果。
未找到时返回 `false`。
每次调用只返回当前搜索起点之后的首个匹配，遍历全部匹配应使用迭代器，见 7.3.3。

`std::smatch` 是针对字符串常量迭代器的 `match_results` 别名。
它提供容器式接口，但并不是 `vector<string>`。
`matches[0]` 是完整匹配；后续元素依括号顺序对应捕获组。

邮编模式有一个可选组，`matches[1]` 包括连字符和四位数字。
通过 `matched` 判断可选组是否参与匹配，不能只根据捕获组存在来判定。

结果中的 `sub_match` 保存输入范围的迭代器。
源字符串销毁或修改并使迭代器失效后，不能继续通过结果访问原字符。
需要独立保存结果时调用 `.str()` 复制字符串。

原书说明正则记法可编译成状态机，并引用 [Cox,2007]。
`regex` 构造负责运行时处理模式；标准并不保证所有模式采用同一种状态机算法，也不保证所有匹配具有线性时间复杂度。
复用已构造的模式，可以避免每处理一行都重新构造。

原书文件搜索保留 `file.txt`、`no file`、完整匹配与可选后缀。下面只在打开失败后补上 `return`；需要 `<fstream>`、`<iostream>`、`<regex>`、`<string>`。

```cpp
void use()
{
    std::ifstream in("file.txt");
    if (!in) {
        std::cerr << "no file\n";
        return; // 安全补全：原书只报告错误，随后仍进入读取循环。
    }
    std::regex pat{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    int lineno = 0;
    for (std::string line; std::getline(in, line);) {
        ++lineno;
        std::smatch matches;
        if (std::regex_search(line, matches, pat)) {
            std::cout << lineno << ": " << matches[0] << '\n';
            if (1 < matches.size() && matches[1].matched)
                std::cout << "\t: " << matches[1] << '\n';
        }
    }
}
```

原书另先展示用 `getline(cin,line)` 搜索标准输入的循环，处理步骤相同。下方换成内存流提供三行固定输入，并将后缀提示写为 `suffix:`，属于可重复的输入补全。

完整示例：[实现文件](../examples/07_strings_and_regex/07_03_01_line_search_and_optional_captures.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§7.3.1；原书第 78—79 页。
// 来源说明：输入对照：内存流代替原书 file.txt，保留完整匹配和可选后缀，提示语改为 suffix。
// 教学重点：逐行搜索：匹配结果、可选捕获与结果的输入生命周期。

#include <cassert>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>

int main()
{
    // 用内存流提供确定输入；相同循环也适用于已打开的 ifstream。
    std::istringstream input{"office TX77845\nno address\nDC 20500-0001\n"};
    // 将模式放在行循环之外构造，避免每行重复处理正则记法。
    const std::regex postal{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    int line_number = 0;
    int found = 0;
    // getline 消费换行但不把换行存进 line；读取失败时条件终止循环。
    for (std::string line; std::getline(input, line);) {
        ++line_number;
        // 结果保存指向本次 line 的迭代器；下次 getline 改写 line 后，不能继续使用旧结果。
        std::smatch matches;
        // 一次 search 返回本行起点之后的首个匹配；查找本行全部匹配应使用 regex_iterator。
        if (std::regex_search(line, matches, postal)) {
            ++found;
            // 完整匹配位于索引 0，唯一捕获组位于索引 1；可选组没参与时仍有结果槽。
            assert(matches.size() == 2);
            std::cout << line_number << ": " << matches[0] << '\n';
            // matched 区分捕获是否参与；后缀捕获包含连字符，不只是四个数字。
            if (matches[1].matched) {
                std::cout << "suffix: " << matches[1] << '\n';
            }
            // str() 复制结果，可在 line 下次修改后继续使用。
            const std::string copy = matches[0].str();
            assert(!copy.empty());
        }
    }
    // 验证没有漏掉两条地址，并确认 getline 循环最终观察到输入终点。
    assert(found == 2 && input.eof());
    if (found != 2 || !input.eof()) return 1;
}
```

实际输出：

```text
1: TX77845
3: DC 20500-0001
suffix: -0001
```

### 7.3.2 正则表达式记法（Regular Expression Notation）

来源：书中第 79—83 页；PDF 第 90—94 页。

标准库支持多种正则记法。
默认采用修改后的 ECMAScript 语法，与 JavaScript 的基础正则记法接近。
但不能假定它支持现代 JavaScript 的全部扩展。

本节使用默认语法；构造选项可选择其他标准。

**特殊字符。** 字符在不同上下文中可能具有不同含义。
要匹配元字符本身，通常用反斜杠转义。

| 记号 | 含义 |
|---|---|
| `.` | 任意单字符；默认 ECMAScript 下不包含行终止符 |
| `[`、`]` | 字符集合的开始和结束 |
| `{`、`}` | 重复次数的开始和结束 |
| `(`、`)` | 分组的开始和结束 |
| `\` | 转义下一个字符，或引入字符类别、反向引用等 |
| `*` | 前一项重复零次或多次 |
| `+` | 前一项重复一次或多次 |
| `?` | 前一项可选，重复零次或一次 |
| `\|` | 多个候选分支 |
| `^` | 匹配输入起点；在字符集合开头表示取反 |
| `$` | 匹配输入终点 |

原书以“行首、行尾”描述 `^`、`$`；逐行输入时它们对应这一行的范围边界。
C++17 的 `multiline` 是后续扩展，不应无条件套用于原书的 C++11 示例。

`^A*B+C?$` 表示零个以上 A、至少一个 B、可选的 C，覆盖整个输入。
它匹配 `AAAAAAAAAAAABBBBBBBBBC`、`BC`、`B`。
不匹配 `AAAAA`（没有 B）、` AAAABC`（前导空格）、`AABBCC`（C 太多）。

括号定义可单独提取的子模式：

| 模式 | 捕获组数 |
|---|---|
| `\d+-\d+` | 0 |
| `\d+(-\d+)` | 1 |
| `(\d+)(-\d+)` | 2 |

**重复次数。** 没有后缀时，前一项出现一次。

| 后缀 | 重复次数 |
|---|---|
| `{n}` | 恰好 n 次 |
| `{n,}` | 至少 n 次 |
| `{n,m}` | 至少 n 次，至多 m 次 |
| `*` | 零次以上，等价于 `{0,}` |
| `+` | 一次以上，等价于 `{1,}` |
| `?` | 零次或一次，等价于 `{0,1}` |

`A{3}B{2,4}C*` 匹配 `AAABBC`、`AAABBB`。
不匹配 `AABBC`（A 不足）、`AAABC`（B 不足）、`AAABBBBBCCC`（B 太多）。

在量词后追加 `?`，使其非贪婪（lazy/non-greedy），如 `*?`、`+?`、`??`、`{n,m}?`。
贪婪量词优先尝试更多重复；非贪婪量词优先尝试更少重复，两者都必须使后续模式最终匹配。

原书把贪婪称为 Max Munch；这不是 ECMAScript 全部匹配都选择全局最长结果的保证。
分支顺序和后续约束也会影响结果。

原书第 81 页说 `(ab)*?` 在 `ababab` 中只匹配首个 `ab`。
PDF 原页也采用这一说法。更正：使用 `regex_search()` 时，`*?` 允许重复零次，首个匹配为空串。

要匹配首个 `ab`，应使用 `(ab)+?`。
`regex_match()` 要求整个输入匹配，不能据此断言也只匹配首个 `ab`。

**字符类别。** 类别名称放在 `[:` 与 `:]` 之间，且须位于外层字符集合 `[]` 内。
例如匹配一个数字须用 `[[:digit:]]`；`[:digit:]` 自身只是一个普通字符集合。

以下保留原书全部类别名称：

| 名称 | 含义 |
|---|---|
| `alnum` | 字母或数字 |
| `alpha` | 字母 |
| `blank` | 不属于行分隔符的空白，如空格和制表符 |
| `cntrl` | 控制字符 |
| `d` | 十进制数字，`digit` 的别名 |
| `digit` | 十进制数字 |
| `graph` | 图形字符，包括可见标点，不含空格 |
| `lower` | 小写字符 |
| `print` | 可打印字符，包括空格 |
| `punct` | 标点字符 |
| `s` | 空白字符，`space` 的别名 |
| `space` | 空白字符 |
| `upper` | 大写字符 |
| `w` | 单词字符，字母、数字或下划线 |
| `xdigit` | 十六进制数字字符 |

字符类别的解释可能受字符特征和 locale 影响。
表中的说明不保证能识别所有 Unicode 字符属性。
常用简写如下：

| 简写 | 含义 | 类别形式 |
|---|---|---|
| `\d` | 十进制数字 | `[[:digit:]]` |
| `\s` | 空格、制表符等空白 | `[[:space:]]` |
| `\w` | 字母、数字、下划线 | `[_[:alnum:]]` |
| `\D` | 非数字 | `[^[:digit:]]` |
| `\S` | 非空白 | `[^[:space:]]` |
| `\W` | 非单词字符 | `[^_[:alnum:]]` |

原书还列出其他工具常见的非标准简写。
可移植的 C++ 正则表达式使用右列类别，不使用左列简写：

| 非标准简写 | 含义 | 可移植形式 |
|---|---|---|
| `\l` | 小写字符 | `[[:lower:]]` |
| `\u` | 大写字符 | `[[:upper:]]` |
| `\L` | 非小写字符 | `[^[:lower:]]` |
| `\U` | 非大写字符 | `[^[:upper:]]` |

尤其不能把 `\u` 当作 C++ ECMAScript 的“大写”类别；其后跟四位十六进制数字时用于字符转义。

**标识符。** 原书描述的规则是：首字符为字母或下划线，后续字符为字母、数字或下划线。
以下是模式写法的逐步修正，不是编译错误示例。

这些模式仅检查上述词法形式，不能排除 C++ 关键字和保留名称，也不覆盖完整的 Unicode 标识符规则。

| 模式 | 结果与原因 |
|---|---|
| `[:alpha:][:alnum:]*` | 错误：缺少类别外层括号，匹配集合中的普通字符 |
| `[[:alpha:]][[:alnum:]]*` | 错误：首字符和后续字符都不接受下划线 |
| `([[:alpha:]]\|_)[[:alnum:]]*` | 错误：首字符可为下划线，后续字符仍不接受下划线 |
| `([[:alpha:]]\|_)([[:alnum:]]\|_)*` | 正确，但捕获分组增加复杂度 |
| `[[:alpha:]_][[:alnum:]_]*` | 正确：在集合内加入下划线 |
| `[_[:alpha:]][_[:alnum:]]*` | 同样正确，只改变了集合内部的次序 |
| `[_[:alpha:]]\w*` | 同样正确，用 `\w` 简写后续类别 |

判断完整字符串是否符合规则时，使用 `regex_match()`。
普通字符串模式写成 `"[_[:alpha:]]\\w*"`。
原始字符串写成 `R"([_[:alpha:]]\w*)"`。

原书的其他模式如下；后面的完整程序逐项核对这些正反例。

| 模式 | 匹配举例 | 不匹配或说明 |
|---|---|---|
| `Ax*` | A、Ax、Axxxx | x 可不存在 |
| `Ax+` | Ax、Axxx | A 不匹配 |
| `\d-?\d` | 1-2、12 | 1--2 不匹配 |
| `\w{2}-\d{4,5}` | Ab-1234、XX-54321、22-5432 | `\w` 包含数字 |
| `(\d*:)?(\d+)` | 12:3、1:23、123、:123 | 123: 不匹配；冒号前可无数字 |
| `(bs\|BS)` | bs、BS | bS 不匹配 |
| `[aeiouy]` | a、o、u | x 不匹配；这是例中的元音集合 |
| `[^aeiouy]` | x、k | e 不匹配 |
| `[a^eiouy]` | a、^、o、u | `^` 不在集合开头，此处表示字符本身 |

**分组与反向引用。** 捕获组由 `(...)` 定义。
不需要保存某组内容时用非捕获组 `(?:...)`。

原书第 82 页写作 `(?...)`，PDF 原页缺少冒号；本例使用正确的 `(?:...)`。
模式 `(\s|:|,)*(\d*)` 保存分隔符和数字两个组。
改成 `(?:\s|:|,)*(\d*)` 只保存数字，避免无用捕获。

数字部分用 `*` 也接受空串；要求数字至少一位时改用 `+`。

| 原书分组示例 | 原表说明 | 正确的捕获组数与行为 |
|---|---|---|
| `\d*\s\w+` | 无组 | 0 |
| `(\d*)\s(\w+)` | 两组 | 2 |
| `(\d*)(\s(\w+))+` | 两组；组不嵌套 | 3，组可嵌套；重复不增加捕获槽数量 |
| `(\s*\w*)+` | 一组，但有一个或多个子匹配；仅保存最后一次 | 1；重复捕获只保留最后一次参与匹配的内容 |
| `<(.*?)>(.*?)</\1>` | 三组；`\1` 表示与第 1 组相同 | 2；`\1` 是对第 1 个组的反向引用，不是第 3 个组 |

第 83 页原表把嵌套项、标签项的捕获组数分别写成 2、3，并称“groups do not nest”。
已核对 PDF 原页。
本表按真实捕获组规则更正。

捕获组按左括号的出现顺序编号，`mark_count()` 返回捕获组数。
`smatch::size()` 在成功匹配时还包含索引 0 的完整匹配。

`\1` 要求后续文本与第 1 个捕获组内容相同。
`<(.*?)>(.*?)</\1>` 在下面输入中取出首个 `<b>bright</b>`：

> `Always look for the <b>bright</b> side of <b>life</b>.`

标签名和正文中的 `.*?` 可避免贪婪量词跨过后面的标签。
若标签名使用贪婪 `.*`，匹配内容可能包含后续的 `>`。
正文使用贪婪 `.*`，可能把两个 `<b>...</b>` 合成一个匹配。

这个模式只演示匹配简单标签，不是通用 XML 解析器，不能处理任意嵌套 XML。
更详尽的正则说明见原书引文 [Friedl,1997]。

**构造选项补充（C++11）。** 原书只指出可以调整记法；这里列出标准选项，便于使用。
语法选项最多选择一种，其余修饰选项可按位组合。

| 语法选项 | 记法 |
|---|---|
| `ECMAScript` | 默认的修改版 ECMAScript |
| `basic` | POSIX 基本正则表达式 |
| `extended` | POSIX 扩展正则表达式 |
| `awk` | awk 记法 |
| `grep` | 基本正则记法，并允许换行分隔分支 |
| `egrep` | 扩展正则记法，并允许换行分隔分支 |

| 修饰选项 | 用途与限制 |
|---|---|
| `icase` | 忽略大小写，解释受字符特征影响 |
| `nosubs` | 不保存带标记的子表达式，匹配结果仍有完整匹配 |
| `optimize` | 优先考虑重复匹配速度的提示；不保证具体性能 |
| `collate` | 范围等解释使用 locale 的排序规则 |

选项位于 `std::regex_constants`，也可通过 `std::regex` 使用。
程序最后验证 `ECMAScript | icase` 接受 `bS`。

完整示例：[实现文件](../examples/07_strings_and_regex/07_03_02_regex_quantifiers_groups_and_backreferences.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§7.3.2；原书第 79—83 页。
// 来源说明：勘误验证：原模式库存逐项保留，非捕获组与捕获数按规则修正，补充真实匹配检查。
// 教学重点：正则记法：字符类、量词、捕获、反向引用与贪婪策略。

#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

struct Case {
    std::string text;
    bool expected;
};

// 集中对比原书模式的正反例；引用参数借用测试数据，不修改它们。
void check(const std::string& pattern, const std::vector<Case>& cases)
{
    // 每组测试只构造一次模式；regex_match 检查完整内容，不只是其中的一个片段。
    const std::regex expression{pattern};
    for (const auto& item : cases) {
        const bool matched = std::regex_match(item.text, expression);
        assert(matched == item.expected);
        if (matched != item.expected) throw std::runtime_error{"unexpected match"};
    }
    std::cout << pattern << ": " << cases.size() << " cases passed\n";
}

int main()
{
    // ^ 和 $ 约束范围边界；A 可不存在，B 至少一个，C 至多一个。
    check(R"(^A*B+C?$)", {{"AAAAAAAAAAAABBBBBBBBBC", true}, {"BC", true},
          {"B", true}, {"AAAAA", false}, {" AAAABC", false}, {"AABBCC", false}});
    // 花括号量词约束 A 恰好三个、B 两至四个；不符合次数的完整输入必须拒绝。
    check(R"(A{3}B{2,4}C*)", {{"AAABBC", true}, {"AAABBB", true},
          {"AABBC", false}, {"AAABC", false}, {"AAABBBBBCCC", false}});
    // 命名类别须放在外层 [] 内，且 alpha 不含下划线；这里单独将下划线加入集合。
    // 这个模式只检查标识符外形，不排除关键字或保留名称。
    check(R"([_[:alpha:]]\w*)", {{"name", true}, {"_value_2", true},
          {"2name", false}, {"a-b", false}});
    // * 允许零次，+ 要求至少一次；下一组的 A 因缺少 x 而失败。
    check(R"(Ax*)", {{"A", true}, {"Ax", true}, {"Axxxx", true}});
    check(R"(Ax+)", {{"Ax", true}, {"Axxx", true}, {"A", false}});
    // ? 仅修饰前面的连字符；两位数字仍不可缺少，连续两个连字符不符合格式。
    check(R"(\d-?\d)", {{"1-2", true}, {"12", true}, {"1--2", false}});
    // 单词字符包含数字，因此 22 是合法模式前缀；后部数字只能有四或五位。
    check(R"(\w{2}-\d{4,5})", {{"Ab-1234", true}, {"XX-54321", true},
          {"22-5432", true}});
    // 整个冒号前缀可选，且冒号前的数字允许为空，所以 :123 也匹配。
    check(R"((\d*:)?(\d+))", {{"12:3", true}, {"1:23", true},
          {"123", true}, {":123", true}, {"123:", false}});
    // 候选分支只列出 bs 和 BS，默认大小写敏感，bS 不能命中任一分支。
    check(R"((bs|BS))", {{"bs", true}, {"BS", true}, {"bS", false}});
    // [] 选择一个集合成员；^ 只有在集合开头才取反，放在 a 后面就表示字符本身。
    check(R"([aeiouy])", {{"a", true}, {"o", true}, {"u", true}, {"x", false}});
    check(R"([^aeiouy])", {{"x", true}, {"k", true}, {"e", false}});
    check(R"([a^eiouy])", {{"a", true}, {"^", true}, {"o", true}, {"u", true}});

    // 对同一输入比较量词策略：贪婪量词优先尝试更多重复，非贪婪量词优先尝试更少重复，仍须满足后续模式。
    const std::string repeated = "ababab";
    // 先执行匹配，再断言结果；定义 NDEBUG 也不跳过匹配。
    // match 借用当前输入，输入在使用结果期间保持有效。
    std::smatch match;
    const bool greedy_found = std::regex_search(repeated, match, std::regex{R"((ab)*)"});
    assert(greedy_found);
    if (!greedy_found) return 1;
    std::cout << "greedy: " << match[0] << '\n';
    // *? 允许零次，因此局部搜索的首个成功匹配为空串；不能把它解释成首个 ab。
    const bool lazy_star_found = std::regex_search(repeated, match, std::regex{R"((ab)*?)"});
    assert(lazy_star_found);
    if (!lazy_star_found) return 1;
    assert(match.length() == 0);
    std::cout << "lazy star length: " << match.length() << '\n';
    // +? 至少重复一次，在没有后续约束的本例中先匹配一个 ab。
    const bool lazy_plus_found = std::regex_search(repeated, match, std::regex{R"((ab)+?)"});
    assert(lazy_plus_found);
    if (!lazy_plus_found) return 1;
    assert(match[0] == "ab");
    std::cout << "lazy plus: " << match[0] << '\n';

    // 捕获按左括号顺序编号，允许嵌套；重复组不会增加槽数，反向引用也不是新组。
    const std::regex nested{R"((\d*)(\s(\w+))+)"};
    const std::regex tag{R"(<(.*?)>(.*?)</\1>)"};
    assert(nested.mark_count() == 3 && tag.mark_count() == 2);
    std::cout << "nested groups: " << nested.mark_count()
              << ", tag groups: " << tag.mark_count() << '\n';
    const std::string separators = " :,,42";
    // (?:...) 只分组不捕获，跳过不关心的分隔符；仅数字 (...) 占一个捕获槽。
    const std::regex number{R"((?:\s|:|,)*(\d*))"};
    const bool number_matched = std::regex_match(separators, match, number);
    assert(number_matched);
    if (!number_matched) return 1;
    // size 包含完整匹配，比 mark_count 多一；match[1] 只保留所需数字。
    assert(match.size() == 2 && match[1] == "42");
    std::cout << "noncapturing separators, number: " << match[1] << '\n';

    // 两个 .*? 避免跨越后面的同名标签；反向引用要求结束标签与第一个捕获组相同。
    // 这只演示平坦标签片段，不能据此解析任意嵌套 XML。
    const std::string xml = "Always look for the <b>bright</b> side of <b>life</b>.";
    const bool tag_found = std::regex_search(xml, match, tag);
    assert(tag_found);
    if (!tag_found) return 1;
    assert(match[0] == "<b>bright</b>");
    std::cout << "first tag: " << match[0] << '\n';
    // 反复匹配同一捕获组，只保存最后一次参与的内容，不保存完整重复历史。
    const std::string words = "one two";
    const bool words_matched = std::regex_match(words, match, std::regex{R"((\s*\w*)+)"});
    assert(words_matched);
    if (!words_matched) return 1;
    // 捕获记录最后一次参与匹配的内容；此模式最终重复可匹配空串。
    std::cout << "repeated group final length: " << match[1].length() << '\n';
    // 语法选项与 icase 按位组合；后者改变大小写比较，使前面失败的 bS 在此匹配。
    const std::regex insensitive{"bs", std::regex::ECMAScript | std::regex::icase};
    const bool case_matched = std::regex_match(std::string{"bS"}, insensitive);
    assert(case_matched);
    std::cout << "icase: " << std::boolalpha << case_matched << '\n';
}
```

实际输出：

```text
^A*B+C?$: 6 cases passed
A{3}B{2,4}C*: 5 cases passed
[_[:alpha:]]\w*: 4 cases passed
Ax*: 3 cases passed
Ax+: 3 cases passed
\d-?\d: 3 cases passed
\w{2}-\d{4,5}: 3 cases passed
(\d*:)?(\d+): 5 cases passed
(bs|BS): 3 cases passed
[aeiouy]: 4 cases passed
[^aeiouy]: 3 cases passed
[a^eiouy]: 4 cases passed
greedy: ababab
lazy star length: 0
lazy plus: ab
nested groups: 3, tag groups: 2
noncapturing separators, number: 42
first tag: <b>bright</b>
repeated group final length: 0
icase: true
```

最后一次重复捕获的长度为 0，是本例在当前标准库上的运行结果；不要把它泛化成所有重复模式的捕获内容。

### 7.3.3 迭代器（Iterators）

来源：书中第 83—84 页；PDF 第 94—95 页。

需要逐个查找输入中的匹配时，使用 `regex_iterator`。
`std::sregex_iterator` 针对 `std::string` 的常量迭代器范围。
解引用可得到当前的 `match_results`，递增则继续查找下一个匹配。

默认构造的迭代器 `sregex_iterator{}` 表示序列结束。

原书输入为 `aa as; asd ++e^asdf asdfg`。
模式 `\s+(\w+)` 先要求空白，再捕获单词，所以得到 as、asd、asdfg。
aa 前面没有空白，因此不会匹配；`++e^asdf` 前的空白之后直接是 `+`，也不满足模式。

改用 `(\w+)`，则得到 aa、as、asd、e、asdf、asdfg。
`\w` 识别单词字符序列，并非按空白分词，标点会分隔片段。
原书第 83 页将简化模式印成 `R"((\ew+))"`。

PDF 原页也如此，这里按其预期输出改为 `R"((\w+))"`。

原书同页称 `regex_iterator` 是双向迭代器。
更正：正则迭代器自身提供前向遍历，而底层搜索范围需要双向迭代器。
因此仍不能直接对只有输入迭代器语义的 `istream` 做这种遍历。

先把文本读入字符串，再构造范围。

不能通过正则迭代器改写被匹配字符。迭代期间，输入字符序列和正则对象必须保持有效。如果修改源字符串导致底层迭代器失效，匹配结果也无法继续使用。
`regex_token_iterator` 的 `-1` 索引遍历未匹配内容，示例另以逗号分隔的颜色列表展示这一点。

完整示例：[实现文件](../examples/07_strings_and_regex/07_03_03_regex_iterators_and_token_splitting.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§7.3.3；原书第 83—84 页。
// 来源说明：原例补全：保留原输入与两种词模式，修正 ew 拼写；token 分割是补充。
// 教学重点：正则迭代：遍历匹配、未匹配区间和借用对象的有效期。

#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>

// input 和 pattern 均借用调用方对象；函数中的迭代必须在二者仍有效时完成。
void print_matches(const std::string& input, const std::regex& pattern, int expected)
{
    int count = 0;
    // 正则迭代器向前寻找匹配，底层范围需要双向迭代器，不能直接用 istream 输入迭代器。
    // 默认构造对象表示结束；递增可能执行下一次搜索，不能用它写入源字符。
    for (std::sregex_iterator position{input.begin(), input.end(), pattern};
         position != std::sregex_iterator{}; ++position) {
        // 解引用得到匹配结果，索引 1 取单词捕获组，索引 0 则还可能包括前导空白。
        std::cout << (*position)[1] << '\n';
        ++count;
    }
    // 计数验证两种模式的匹配差异，不依赖地址或实现内部布局。
    assert(count == expected);
    if (count != expected) throw std::runtime_error{"unexpected match count"};
}

int main()
{
    const std::string input = "aa as; asd ++e^asdf asdfg";
    // 必须先出现空白，所以首词 aa 被漏掉，++e 也不能满足空白后的单词字符要求。
    const std::regex after_space{R"(\s+(\w+))"};
    // 移除空白要求后，按单词字符片段匹配；标点会把 e 和 asdf 分成两项。
    const std::regex words{R"((\w+))"};
    std::cout << "after whitespace:\n";
    print_matches(input, after_space, 3);
    std::cout << "all words:\n";
    print_matches(input, words, 6);

    const std::string csv = "red,green,blue";
    const std::regex comma{","};
    std::cout << "nonmatches:\n";
    // token 迭代器的 -1 选择未匹配区间，逗号因此充当分隔符而不出现在结果中。
    // csv 和 comma 都在循环外定义，保证源文本、字符迭代器及正则对象在整个遍历期间有效。
    for (std::sregex_token_iterator position{csv.begin(), csv.end(), comma, -1};
         position != std::sregex_token_iterator{}; ++position) {
        std::cout << *position << '\n';
    }
}
```

实际输出：

```text
after whitespace:
as
asd
asdfg
all words:
aa
as
asd
e
asdf
asdfg
nonmatches:
red
green
blue
```

## 7.4 建议（Advice）

来源：书中第 84—84 页；PDF 第 95—95 页。

以下逐条保留原书 22 条建议，引用中的小节号沿用原书。
详细资料为 [Stroustrup,2013] 第 36—37 章。

1. 本章内容大致对应 [Stroustrup,2013] 第 36—37 章，该书讲解更详细。
2. 优先使用 `string` 操作，而不是 C 风格字符串函数；§7.1。
3. 用 `string` 声明变量和成员，不把它用作基类；§7.2。
4. 字符串按值返回，依赖移动语义；§7.2、§7.2.1。复制消除也可避免实际移动。
5. 直接或间接用 `substr()` 读取子串、用 `replace()` 改写子串；§7.2。
6. `string` 能按需增长和缩短；§7.2。
7. 需要范围检查时用 `at()`，不要依赖迭代器或 `[]` 提供该检查；§7.2。
8. 追求速度且已保证下标有效时，可用迭代器或 `[]`；§7.2。实际收益需测量。
9. 向 `string` 输入不会造成固定字符数组的缓冲区溢出；§7.2、§8.3。内存仍可能耗尽。
10. 只有必须连接 C 接口时，才用 `c_str()` 提供 C 风格表示；§7.2。
11. 数字与字符串的转换可用字符串流或泛型提取函数，如 `to<X>`；§8.8。
12. 可通过 `basic_string` 为不同字符类型定义字符串；§7.2.1。字符类型及特征须满足接口要求。
13. 常规正则表达式需求可使用 `regex`；§7.3。
14. 除最短模式外，优先用原始字符串字面量表达模式；§7.3。
15. 用 `regex_match()` 检查完整输入；§7.3、§7.3.2。
16. 用 `regex_search()` 在输入字符范围中寻找模式；§7.3.1。
17. 可以选择符合不同标准的正则记法；§7.3.2。
18. 默认正则记法是 ECMAScript；§7.3.2。
19. 控制模式复杂度，避免写出难以维护的正则表达式；§7.3.2。
20. 反向引用用前面捕获组的内容约束后续部分；§7.3.2。
    原书 `\i` 中的 i 是编号占位符，如 `\1`。
21. 在量词后追加 `?` 形成非贪婪匹配；§7.3.2。单独的 `?` 本身表示可选。
22. 用正则迭代器逐次寻找输入范围中的模式；§7.3.3。

**补充示例：** 原书 Advice 没有姓名／数字／标签组合程序。
下面的短程序应用了这些建议：使用 `string` 成员、按值返回子串、通过流转换数字，并使用原始字符串模式和反向引用。
这个姓名函数只处理已知含有空格的示例输入。

完整示例：[实现文件](../examples/07_strings_and_regex/07_04_substring_values_and_tag_matching.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§7.4；原书第 84 页。
// 来源说明：补充示例：原书 Advice 没有姓名、数字与标签组合程序，本代码应用其建议。
// 教学重点：应用本章建议：组合 string、按值返回、数字解析与原始模式。

#include <cassert>
#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>

// 采用组合：让 string 成员管理姓名，而不是从 string 继承以添加业务含义。
struct Person {
    std::string name;
};

std::string surname(const Person& person)
{
    // 本例已知姓名含空格；find 给出分隔位置，substr 按值返回独立姓氏。
    return person.name.substr(person.name.find(' ') + 1);
}

int main()
{
    // string 作为成员，按值返回子串，不从 string 派生。
    const Person person{"Niels Stroustrup"};
    // 结果拥有自己的字符，后续不需要保留指向 Person 内部字符的借用指针。
    const auto result = surname(person);
    assert(result == "Stroustrup");
    std::cout << result << '\n';
    // 用字符串流将数字文本转成 int；提取失败必须处理，不能直接使用结果。
    std::istringstream input{"42"};
    int number = 0;
    if (!(input >> number)) throw std::runtime_error{"number conversion failed"};
    assert(number == 42);
    std::cout << "number: " << number << '\n';
    const std::string text = "<b>bright</b>";
    // 原始字符串保留反向引用记法；两个非贪婪捕获组分别保存标签名和正文。
    const std::regex tag{R"(<(.*?)>(.*?)</\1>)"};
    std::smatch match;
    // 完整输入必须形成成对标签，结束标签由第一个捕获组约束；结果仍借用 text 的字符。
    const bool matched = std::regex_match(text, match, tag);
    assert(matched);
    if (!matched) return 1;
    std::cout << "tag: " << match[1] << ", body: " << match[2] << '\n';
}
```

实际输出：

```text
Stroustrup
number: 42
tag: b, body: bright
```

