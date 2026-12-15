# 第 11 章 输入输出与文件系统（Input and Output）

> 原书题辞：What you see is all you get. — Brian W. Kernighan

依据《A Tour of C++》第三版（2022 年出版，2023 年版权）。
来源：书中第 137—156 页；PDF 第 150—169 页。

原书以 C++20 为背景，也提到当时计划加入 C++23 的一些功能。
本教程保留原书的章节编号和全部建议；后来加入标准的内容会单独注明。

完整示例保留 `import std;`，由 CMake 准备标准库模块接口。
本章模块程序使用 LLVM 20 的官方 libc++ 模块，
按 C++23 及所列最低标准编译运行，启用常见警告、将警告视为错误，并开启断言。

支持条件：同步流示例使用官方 `-fexperimental-library` 开关。
format、print、日历、文件系统及同步流均实际执行。

`spanstream` 标准分支未执行；本地 `streambuf` 分支见 §11.7.4。
zoned_time 需要可用的时区数据库，本章未执行此接口。

对照原书需要说明：默认 formatter 不会自动调用用户定义的 operator<<。
原书把 int 传给 printf 的 `%g`，类型不匹配，会产生未定义行为，因此不能执行。
默认浮点格式、宽度状态和流移动限制的修正，见对应小节。

从本教程目录执行，可选择各节链接中的源码：

```bash
cmake -B build
cmake --build build --target 11_01_stream_typed_value_roundtrip
ctest --test-dir build --output-on-failure -R "^(11_01_stream_typed_value_roundtrip)$"
```

同步流示例在编译命令中另加 `-fexperimental-library`。

原书片段保留原来的类型、任务和数据；原例没有给出的应用接口会在旁边说明。
没有写出头文件的短片段，默认已经有 `import std;` 和 `using namespace std;`。使用字面量后缀前，还要引入对应的子命名空间；完整程序按自身列出的入口构建。
下面的完整示例补上输入、资源释放和错误处理，帮助实际运行检查；新增部分不算原书代码。

## 11.1 简介（Introduction）

来源：书中第 137—138 页；PDF 第 150—151 页。

把值交给输出流，可以写成文本；把文本交给输入流，可以按目标类型读出值。
流通过缓冲区连接数据，也支持直接读写字符的非格式化操作。
流会按值的类型选择读写操作，检查支持的类型，也允许为自定义类型添加操作，
所以自己定义的类型也能使用与 int、string 相似的 << 和 >> 接口。

| 方向 | 转换关系 | 连接介质 |
|---|---|---|
| ostream | 有类型的值 → 字符序列 | stream buffer → 输出介质 |
| istream | 字符序列 → 有类型的值 | 输入介质 → stream buffer |

流可连接标准 I/O、文件、字符串或指定内存区。
文件系统库另提供文件、目录的基本操作。
GUI 等交互方式不属于本书的 ISO 标准库范围。

流也可以按二进制模式读写，使用其他字符类型，通过 locale 调整显示与解析规则，或采用不同的缓冲方式。
原书没有展开这些主题；宽字符流也不保证采用某个 Unicode 编码。

流对象销毁时，会释放自己管理的字符缓冲或关闭文件；把释放工作交给对象销毁处理，称为 RAII。
文件关闭了，不代表所有字符都写成功；重要输出仍要检查流有没有记录失败。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_01_stream_typed_value_roundtrip.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §11.1；原书第 137—138 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    std::ostringstream output;

    // 整数 123 写成字符 1、2、3，不是直接复制 int 在内存中的字节。
    output << 'c' << ' ' << 123;

    // str() 复制出文本，input 用这份文本建立自己的缓冲，再按 char 和 int 读取。
    std::istringstream input{output.str()};
    char letter = '\0';
    int number = 0;
    if (!(input >> letter >> number)) return 1;

    assert(letter == 'c' && number == 123);

    std::cout << "characters: " << output.str() << '\n';
    std::cout << "values: " << letter << ", " << number << '\n';

    // 这里比较内存中的宽字符串，不把它交给窄字符 cout，因此不依赖终端如何显示。
    std::wostringstream wide;

    wide << L'c' << ' ' << 123;

    assert(wide.str() == L"c 123");

    std::cout << "wide character roundtrip: true\n";
}
```

实际输出：

```text
characters: c 123
values: c, 123
wide character roundtrip: true
```

## 11.2 输出（Output）

来源：书中第 138—139 页；PDF 第 151—152 页。

`<ostream>` 定义内置类型的输出操作。
`<iostream>` 声明标准输出 cout 与错误输出 cerr。
`os << value` 先看 value 的类型，再按该类型的规则输出字符。

输出整数 10 会生成字符 1、0，不是整数对象的二进制布局。
分开执行多次插入，与连续插入的效果相同。
每次插入都返回原流的引用，所以可以接着写下一个 <<。

单引号用于表示字符常量；char 按字符输出，int 按数值输出。
原书示例在 ASCII 兼容实现中输出 a98c。
98 是这个实现中 b 的字符编码值；其他 C++ 实现不一定使用这个数值。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_02_chained_output_and_character_encoding.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §11.2；原书第 138—139 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    int number{10};
    std::ostringstream output;

    // 每次 << 都返回 output 本身，所以还能接着写下一个值。
    auto& same_stream = (output << "the value of i is " << number << '\n');

    assert(&same_stream == &output);

    std::cout << output.str();

    const int code = 'b';
    const char letter = 'c';

    // code 是 int，输出编码数值；letter 是 char，输出字符 c。
    std::cout << 'a' << code << letter << '\n';

    // b 的编码数值由实现决定；这里只检查它转成 int 后与 code 相同。
    assert(code == static_cast<int>('b'));

    std::cout << "decimal text: " << 10 << '\n';
}
```

实际输出：

```text
the value of i is 10
a98c
decimal text: 10
```

## 11.3 输入（Input）

来源：书中第 139—141 页；PDF 第 152—154 页。

`<istream>` 提供输入流，cin 是标准输入。
`is >> target` 按 target 的类型读取文本，返回原流，因此可以接着读下一个值。
使用读取的值之前，始终先检查操作结果。

默认用 >> 读取值时，会先跳过开头的空格、换行等空白。
读取数字时，遇到不能继续组成该数字的字符就停止，这些后续字符可能仍留在流中。

用 >> 读取 string 时，一次读取一个由空白分隔的词。
因此输入 Eric Bloodaxe 时，只读取 Eric。
原书先输出 `Please enter your name`，再读取并输出 `Hello, Eric!`；
换用 getline 后，同样输入得到 `Hello, Eric Bloodaxe!`。
完整例固定内存输入，以便无需交互即可核对同一行为。

getline 读取一整行，保留行内空格，取走行尾换行但不把它放进结果。
先用 >> 读数字，再用 getline 读下一行时，要先处理数字后面还没读走的换行。
ignore 可以跳过当前行剩下的内容；`std::ws` 会继续跳过所有前导空白，包括更多空行，两者效果不同。

string 随输入增长，不需要预设固定缓冲区大小。
输入太大仍可能耗尽内存或导致分配失败；应用可以另外限制允许读取的长度。
格式化操作通常比逐字符处理更简洁且不易出错。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_03_formatted_tokens_and_whole_lines.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §11.3；原书第 139—141 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    std::istringstream numbers{" 1234\n12.34e5"};
    int integer = 0;
    double real = 0;
    if (!(numbers >> integer >> real)) return 1;

    assert(integer == 1234 && real > 1000000 && real < 2000000);

    std::cout << "numbers: " << integer << ' ' << real << '\n';

    std::istringstream token_input{"Eric Bloodaxe\n"};
    std::string token;

    // >> 读取 string 时遇到空格就停，只得到 Eric，后面的姓名还留在流里。
    if (!(token_input >> token)) return 1;

    std::cout << "Hello, " << token << "!\n";

    std::istringstream line_input{"Eric Bloodaxe\n"};
    std::string line;

    // getline 读到整行 Eric Bloodaxe，保留中间空格，并取走末尾换行。
    if (!std::getline(line_input, line)) return 1;

    std::cout << "Hello, " << line << "!\n";

    std::istringstream mixed{"7\nnext line\n"};
    int count = 0;
    if (!(mixed >> count)) return 1;

    // 数字 7 后面的换行还没读走；ignore 先跳过这一行剩下的字符和换行。
    mixed.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(mixed, line)) return 1;

    assert(count == 7 && line == "next line");

    std::cout << "after number: " << line << '\n';

    // 这些分号中间没有空白，>> 会把全部 4096 个字符读进同一个 string。
    std::istringstream large{std::string(4096, ';')};
    if (!(large >> token)) return 1;

    assert(token.size() == 4096);

    std::cout << "grown string length: " << token.size() << '\n';
}
```

实际输出：

```text
numbers: 1234 1.234e+06
Hello, Eric!
Hello, Eric Bloodaxe!
after number: next line
grown string length: 4096
```

## 11.4 I/O 状态（I/O State）

来源：书中第 141—141 页；PDF 第 154—154 页。

**原书片段与必要补全**（书第141页）。

```cpp
// 返回成功读到的整数；提取失败或到了末尾就停止，不清除流状态。
vector<int> read_ints(istream& is)
{
    vector<int> res;
    for (int i; is >> i;) res.push_back(i);
    return res;
}
```

原书还给出 `read_ints(is,terminator)`：读整数失败后，先检查是否到末尾。
没有到末尾则 clear，再尝试读停止词，不匹配就 setstate(failbit)。
完整例先检查 badbit，避免把设备等底层错误当成读错一个词。


流会记住读写中的错误，后面的代码可以检查这些状态。
把 `input >> value` 放进 if 时，会把返回的流转成 bool；只要 failbit 或 badbit 被设置，结果就是 false。
只有 eofbit 时，转成 bool 仍为 true，因为最后一个值可能已成功读出；这不表示还能读到下一个值。

| 状态或操作 | 含义 |
|---|---|
| goodbit | 所有错误标志都未设置 |
| eofbit / eof() | 读取时遇到了输入末尾 |
| failbit / fail() | failbit 记录提取等操作失败；fail() 也会检查 badbit |
| badbit / bad() | 底层严重读写错误 |
| clear() | 重新设置状态，默认清除错误标志，不删输入字符 |
| setstate(bits) | 保留已有状态，再加上指定错误标志 |

循环读取整数时，遇到非整数或输入结束就停止。
如果没到末尾却读不出整数，可能读到了停止词；先 clear 允许流继续操作，再尝试把这个词读成 string。
读到了指定停止词就返回，并保留这次读词后的状态；没有读到或词不匹配，则设置 failbit。

clear 不会删掉错误字符，也不会修好设备；有 badbit 时，不能简单清除状态后继续当作成功。
原书在遇到 EOF 时就返回已有结果；严格检查输入时，还要另外区分正常结束和只读到半个数字。
本例仅展示约定的完整整数与终止词。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_04_stream_fail_recovery_and_eof.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §11.4；原书第 141—141 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

// 返回已经读到的整数；如果到了输入末尾或遇到底层严重错误，不清除流的状态。
// 读整数失败，但还没到输入末尾时，尝试读取停止词。
// 词与 terminator 相同就返回，保留读词后的流状态；读词失败或不匹配时设置 failbit。
std::vector<int> read_ints(std::istream& input, const std::string& terminator)
{
    std::vector<int> result;
    for (int value = 0; input >> value;) result.push_back(value);

    // badbit 说明底层读写出了严重错误；不能只清掉状态，把它当成输入了错误的词。
    if (input.bad() || input.eof()) return result;
    if (input.fail()) {
        // clear 先允许流再次读取；它不删字符，刚才没读出的词还留在输入中。
        input.clear();
        std::string token;
        if (input >> token && token == terminator) return result;

        // 没有读到指定的 terminator，或读词失败；设置 failbit，让调用者知道输入不符合要求。
        input.setstate(std::ios_base::failbit);
    }

    return result;
}

int main()
{
    std::istringstream stopped{"1 2 stop 9"};
    const auto values = read_ints(stopped, "stop");

    assert(values.size() == 2 && !stopped.fail());

    int next = 0;
    if (!(stopped >> next)) return 1;

    assert(next == 9);

    std::cout << "terminator recovered; next: " << next << '\n';

    std::istringstream invalid{"1 wrong"};
    const auto partial = read_ints(invalid, "stop");

    assert(partial.size() == 1 && invalid.fail());

    std::cout << "unexpected token fail: " << std::boolalpha << invalid.fail() << '\n';

    std::istringstream final_value{"42"};
    int last = 0;
    final_value >> last;

    // 42 已经读入，但也到了末尾；只有 eofbit 时，流转成 bool 仍是 true。
    assert(last == 42 && final_value.eof() && !final_value.fail());

    std::cout << "last value eof/bool: " << final_value.eof() << '/' << static_cast<bool>(final_value) << '\n';
}
```

实际输出：

```text
terminator recovered; next: 9
unexpected token fail: true
last value eof/bool: true/true
```

## 11.5 用户类型的输入输出（I/O of User-Defined Types）

来源：书中第 141—143 页；PDF 第 154—156 页。

**原书片段与必要补全**（书第141—143页）。

```cpp
struct Entry { string name; int number; };
// 按原书格式输出记录；姓名中的引号和反斜杠不会额外转义。
ostream& operator<<(ostream& os, const Entry& e)
{
    return os << "{\"" << e.name << "\", " << e.number << "}";
}
// 全部字段和标点读对后才更新 e；格式错误设置 failbit，保留原记录。
istream& operator>>(istream& is, Entry& e)
{
    char c, c2;
    if (is >> c && c == '{' && is >> c2 && c2 == '"') {
        string name;
        while (is.get(c) && c != '"') name += c;
        if (is >> c && c == ',') {
            int number = 0;
            if (is >> number >> c && c == '}') {
                e = {name,number};
                return is;
            }
        }
    }
    is.setstate(ios_base::failbit);
    return is;
}
```

原书逐字符读取姓名，保留姓名中的空白；姓名以外用格式化提取，默认跳过空白。整条记录读对前不改 Entry。
下面的现代对照用 quoted 处理引号和反斜杠，再用 swap 更新姓名。它增加了转义规则，所以与原格式不完全相同。
原书的姓名、号码、循环和输出仍保留。


为自己定义的类型编写 `operator<<` 和 `operator>>` 普通函数，就能用流读写它。
这两个函数的第一个参数是流引用，也返回同一引用，无需修改流类。
Entry 用 `{"name", number}` 表示电话簿记录。

输出操作通常直接插入各字段。
读取记录时，要检查开始和结束标点、姓名以及数字；有一项不对，就设置 failbit。
姓名里的空格要保留；读取姓名以外的标点和数字时，默认格式化输入会跳过前面的空白。

原书示例用 get 逐字符读取姓名，在闭合引号处停止。
只有整条记录都读对后才赋值，避免读到一半就把调用者原来的记录改掉。
本例改用 quoted 支持转义，仍要求姓名以引号开头。

quoted 在 C++14 中加入，也能读取原书不含转义的格式。
先把姓名和号码放到局部变量，全部检查通过后，再交换姓名并更新号码；本例的 string::swap 不抛出异常。
所以格式错误或读取姓名时分配失败，都不会把目标记录只改掉一部分。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_05_entry_text_roundtrip_and_commit.cpp)。完整模块补充：C++23；不含模块导入：C++14。

```cpp
// 对应《A Tour of C++》第三版 §11.5；原书第 141—143 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；宏所需头文件与模块共存。

#include <cassert>

import std;

// name 自己保存姓名字符；记录的文本写成带引号的姓名加整数号码。
struct Entry {
    std::string name;
    int number;
};

// 把记录写成 {"姓名", 号码}；quoted 处理姓名里的引号和反斜杠，函数返回原输出流。
std::ostream& operator<<(std::ostream& output, const Entry& entry)
{
    return output << '{' << std::quoted(entry.name) << ", " << entry.number << '}';
}

// 按相同格式读记录，全部读对后才改写 entry；格式错误会设置 failbit，entry 保持原值。
// 返回原输入流，调用者可以检查它的状态，判断记录有没有读成功。
std::istream& operator>>(std::istream& input, Entry& entry)
{
    // 先把读到的姓名和号码放在局部变量里，不边读边改 entry。
    char open = '\0', comma = '\0', close = '\0';
    std::string name;
    int number = 0;

    // quoted 也能读无引号的词，所以先用 peek 检查这里是否有引号；peek 不取走字符。
    if (!(input >> open) || open != '{' || !(input >> std::ws) || input.peek() != '"') {
        input.setstate(std::ios_base::failbit);
        return input;
    }

    if (input >> std::quoted(name) >> comma && comma == ',' && input >> number >> close && close == '}') {
        // 本例 string 使用标准分配器，swap 不抛出异常；全部读对后才交换姓名并更新号码。
        entry.name.swap(name);
        entry.number = number;
    } else {
        input.setstate(std::ios_base::failbit);
    }

    return input;
}

int main()
{
    std::istringstream input{R"({ "John Marwood Cleese", 123456 } {"Michael Edward Palin", 987654})"};
    int count = 0;
    for (Entry entry{"", 0}; input >> entry;) {
        ++count;
        std::cout << entry << '\n';
    }

    assert(count == 2);

    Entry preserved{"kept", 7};
    std::istringstream bad{R"({"bad", 3])"};

    // 末尾是 ] 而不是 }，读取失败；还没改写 preserved，所以它仍是 kept、7。
    bad >> preserved;

    assert(bad.fail() && preserved.name == "kept" && preserved.number == 7);

    std::cout << "failed input preserves: " << preserved << '\n';

    const Entry escaped{"quote \" and \\", 9};
    std::ostringstream encoded;

    encoded << escaped;

    std::istringstream decoded{encoded.str()};
    Entry restored{"", 0};
    if (!(decoded >> restored)) return 1;

    assert(restored.name == escaped.name && restored.number == 9);

    std::cout << "escaped roundtrip: true\n";
}
```

实际输出：

```text
{"John Marwood Cleese", 123456}
{"Michael Edward Palin", 987654}
failed input preserves: {"kept", 7}
escaped roundtrip: true
```

## 11.6 输出格式化（Output Formatting）

来源：书中第 143—143 页；PDF 第 156—156 页。

iostream 和 format 都能决定一个值输出成什么样的文本。
流使用保存下来的格式设置，控制后面数值怎样输出。
C++20 的 format 用格式字符串组合多个值。

流里设置的多数格式会继续影响后面的值；format 的说明符只控制它所在的字段。
输出能否正确显示 Unicode 文字，还要看字符类型、编码和终端。流与 format 对字符串宽度的计算也不完全一样；这里不展开这些细节。
这不代表任意字符串已经做过 Unicode 规范化，也不代表总按用户看到的完整字符（字素）处理。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_06_stream_and_format_local_controls.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §11.6；原书第 143—143 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    std::ostringstream stream;

    // 流里设置两位小数后，两个值都按这个设置；format 只限制写有 .2f 的字段。
    stream << std::fixed << std::setprecision(2) << 12.345 << ' ' << 12.345;

    // 第一个字段输出两位小数，第二个字段没有这个限制，仍输出 12.345。
    const auto formatted = std::format("{:.2f} {}", 12.345, 12.345);

    assert(stream.str() == "12.35 12.35" && formatted == "12.35 12.345");

    std::cout << "stream: " << stream.str() << '\n' << "format: " << formatted << '\n';
}
```

实际输出：

```text
stream: 12.35 12.35
format: 12.35 12.345
```

### 11.6.1 流格式化（Stream Formatting）

来源：书中第 143—144 页；PDF 第 156—157 页。

**原书片段与必要补全**（书第143—144页）。

```cpp
// 原书从 oct 切到 dec 时少写了一个空格，下面补上这个输出分隔符。
cout << 1234 << ' ' << hex << 1234 << ' ' << oct << 1234 << ' ' << dec << 1234 << '\n';
cout << "birthday: " << chrono::November/28/2021 << '\n';
cout << "zt: " << chrono::zoned_time{chrono::current_zone(),chrono::system_clock::now()} << '\n';
```

PDF 第156页原整数行直接 `<< oct << 1234 << dec << 1234`，会把两个结果连成 23221234；上面补一个空格，才得到原书列出的分隔效果。
PDF 第157页 zoned_time 行多一个 <<，这里删除。时区输出还需要库和数据库支持；原书的日期时刻只是运行示意，不固定为当前输出。


hex、fixed 等操纵符（manipulator）可以插到流表达式中，改变输出设置；基础操纵符来自 ios、istream、ostream。
带参数的操纵符如 setw、setprecision 来自 iomanip。

| 控制 | 行为 |
|---|---|
| dec、oct、hex | 把后续整数输出成十、八、十六进制 |
| defaultfloat | 自动选择浮点显示方式；precision 控制有效数字位数 |
| scientific | 科学计数法；precision 指小数点后的位数 |
| fixed | 定点表示；precision 指小数点后的位数 |
| hexfloat | 十六进制浮点；流 precision 不控制其精度 |
| precision、setprecision | 设置后续浮点精度，不改变整数输出 |
| setw、width | 给下一个适用字段设置最小宽度，之后不继续使用 |
| left、right、internal | 控制字段内容靠左、靠右，或在符号之后填充 |
| setfill | 内容短于设定宽度时，用指定字符补齐；这个设置继续生效 |
| endl | 换行并刷新；普通换行优先用 '\n' |

减少显示位数时会舍入，不能只把末尾数字直接删掉。
precision 和浮点格式会影响后续输出；只想临时改变时，应保存原设置，用完后恢复。
默认格式会根据值和精度等条件选择显示方式，实际文本也可能因实现而不同。

流还支持输出以下时间类型。

| 时间类型 |
|---|
| `duration` |
| `time_point` |
| `year_month_day` |
| `weekday` |
| `month` |

库支持时区并能访问时区数据库时，还能输出 zoned_time。
本节实际运行日历与时长，没有执行 zoned_time。

完整时区调用保留在显式开关内。

| 支持开关 |
|---|
| `CPP_TOUR_ENABLE_TIME_ZONES` |

complex、bitset、error_code 及对象指针也有输出支持。
用户类型可按 §11.5 扩展输出。
下面的浮点文本与填充效果，是当前实现的实际输出。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_06_01_sticky_precision_bases_and_chrono_output.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §11.6.1；原书第 143—144 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    std::ostringstream output;

    // hex、oct 会影响后面的整数；最后用 dec 切回十进制。
    output << 1234 << ' ' << std::hex << 1234 << ' ' << std::oct << 1234 << ' ' << std::dec << 1234;

    assert(output.str() == "1234 4d2 2322 1234");

    std::cout << output.str() << '\n';

    constexpr double value = 123.456;

    std::cout << value << "; " << std::scientific << value << "; " << std::hexfloat << value
              << "; " << std::fixed << value << "; " << std::defaultfloat << value << '\n';

    // 已切回 defaultfloat，precision 控制有效数字位数；整数 123456 不受它影响。
    std::cout.precision(8);
    std::cout << "precision(8): " << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::cout.precision(4);
    std::cout << "precision(4): " << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::cout << "sticky: " << 1234.56789 << '\n';

    // setw 的宽度只用于下一个字段；填充字符和对齐方式会继续用于后面的输出。
    std::cout << std::setfill('_') << std::setw(6) << std::right << 42 << ' ' << 42 << '\n';
    std::cout << std::setfill(' ') << std::left << std::setw(6) << 42 << '|' << std::right << '\n';

    using namespace std::chrono_literals;

    // 组合年月日不代表日期一定有效，先用 ok() 检查 2021 年 11 月 28 日是否合法。
    const auto birthday = std::chrono::November / 28 / 2021;

    assert(birthday.ok());

    std::cout << "birthday: " << birthday << "; duration: " << 500ms << '\n';
#if defined(CPP_TOUR_ENABLE_TIME_ZONES)
    // 只有库支持时区并且能找到时区数据库，才能开启这个分支；本次未执行。
    std::cout << "zt: " << std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()} << '\n';
#endif

    std::cout << "complex: " << std::complex<double>{2, 3} << "; bits: " << std::bitset<4>{5} << '\n';
}
```

实际输出：

```text
1234 4d2 2322 1234
123.456; 1.234560e+02; 0x1.edd2f1a9fbe77p+6; 123.456000; 123.456
precision(8): 1234.5679 1234.5679 123456
precision(4): 1235 1235 123456
sticky: 1235
____42 42
42    |
birthday: 2021-11-28; duration: 500ms
complex: (2,3); bits: 0101
```

### 11.6.2 printf 风格格式化（printf()-style Formatting）

来源：书中第 144—146 页；PDF 第 157—159 页。

**原书片段与必要补全**（书第144—146页）。

```cpp
// 原书用这个格式输出 val；val 可以是 "World" 或整数 127。
string s = format("Hello, {}\n",val);
cout << format("{} {:x} {:o} {:d} {:b}\n",1234,1234,1234,1234,1234);
cout << format("{3:} {1:x} {2:o} {0:b}\n",000,111,222,333);
cout << format("{0:} {0:x} {0:o} {0:d} {0:b}\n",1234);
string buf;
format_to(back_inserter(buf),"iterator: {} {}\n","Hi! ",2022);
cout << buf;
```

原书 format_to 的 Hi! 后自带空格，再加字段之间的空格，实际会输出两个空格；完整例去掉字面量末尾空格，明确区分这项展示调整。
本机使用的现行 make_format_args 接口要求传入左值。原书直接传入 2，这里先把 2 存到变量 value，再传入 value。
非法 `format("{%F}",2)` 和 `format("{:%F}",2)` 都应被编译器拒绝；%g/int 的 printf 错误片段不执行。


C 的 printf 采用源自 BCPL 的“格式字符串及参数”形式。
printf 不会替调用者检查可变参数的类型是否匹配，也不容易直接支持用户类型。
`std::format` 也使用格式串加参数，但能检查类型；要支持用户类型，可以为它提供 formatter。

format 返回一份 string：普通字符照写，遇到 `{}` 就把下一个参数按对应格式放进去。
每个参数怎样显示由 `std::formatter` 决定；只写了用户类型的 operator<<，format 不会自动调用它。
常量格式串通常在编译时检查；说明符与参数类型不匹配时，编译器会拒绝。

| 格式字段或设施 | 作用 |
|---|---|
| {}、{:} | 自动选择下一个参数的默认格式 |
| {0}、{3:} | 从零编号，选择或重复使用指定参数 |
| :x、:X | 十六进制整数 |
| :o、:d、:b、:B | 八、十、二进制整数 |
| :e、:E | 以科学计数法表示浮点数 |
| :a、:A | 以十六进制表示浮点数，通常无 0x 前缀 |
| :f、:F | 以定点格式表示浮点数 |
| :g、:G | 以通用格式表示浮点数 |
| .precision | 控制本字段精度，不影响后续字段 |
| <、>、^ 与 width | 左、右、居中对齐与字段宽度 |
| fill、sign、#、0 | 填充、符号、替代形式、补零 |
| L | 启用相关 locale 格式行为 |
| :%F、:%A、:%B | 日期、星期名称、月份名称等 chrono 格式 |
| vformat(fmt, make_format_args(...)) | 运行期格式串，可抛出 format_error |
| format_to(iterator, fmt, ...) | 直接写入输出迭代器 |
| print、println | C++23 直接格式化输出；println 再写换行 |

参数编号可以改变显示顺序，也能把同一个参数显示多次，适合组织不同语言的消息。
不能在同一格式字符串中混用自动与手动编号。

格式说明符构成固定语法，原书概括约有 60 种说明符。
为一个类型编写 formatter，可以规定它接受哪些格式以及怎样生成文本。

日期与时间格式的 chrono 说明符以 % 开始。
本例使用默认经典 locale 输出日历，已实际运行。
zoned_time 还需要时区数据库，因此本例未执行该接口。

完整调用保留在 CPP_TOUR_ENABLE_TIME_ZONES 开关中。

format 的精度只用于写了该说明符的字段，不会继续影响后面的字段。
默认浮点表示也不必与流的默认六位精度完全相同。
这里展示的浮点文本是当前库的实际输出。

调用 make_format_args 时，要传入变量等左值。它按参数类型保存格式参数：int、double 等数值会复制，字符串通常保存字符视图，其他自定义类型通过句柄使用原对象。
保存视图或引用时，格式化结束前原字符或对象必须仍然存在；本例的 int 参数则按值保存。

把字符追加到容器时，可以给 format_to 传 back_inserter，让容器逐步增长；不能写到尚未创建的元素位置。

下面补齐原书错误示例的上下文；编译器已确认拒绝该程序：

```cpp
// 编译错误：整数不接受 chrono 的 %F 日期说明符。
#include <format>
int main()
{
    const auto text = std::format("{:%F}", 2);
    (void)text;
}
```

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_06_02_cpp20_format_and_cpp23_print.cpp)。完整模块补充：C++23；不含模块导入：C++23。

```cpp
// 对应《A Tour of C++》第三版 §11.6.2；原书第 144—146 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    const auto greeting = std::format("Hello, {}", "World");

    assert(greeting == "Hello, World");

    std::cout << greeting << '\n';

    // 每个字段都读取第 0 个参数 1234，但各自选择不同进制。
    std::cout << std::format("{0} {0:x} {0:o} {0:d} {0:b}\n", 1234);
    std::cout << std::format("{3} {1:x} {2:o} {0:b}\n", 0, 111, 222, 333);
    std::cout << std::format("{0}; {0:e}; {0:a}; {0:f}; {0:g}\n", 123.456);
    std::cout << std::format("precision(8): {:.8} {} {}\n", 1234.56789, 1234.56789, 123456);
    std::cout << std::format("precision(4): {:.4} {} {}\n", 1234.56789, 1234.56789, 123456);
    std::cout << std::format("next: {}\n", 1234.56789);
    std::cout << std::format("alignment: |{:*>6}| |{:_<6}|\n", 42, 42);

    using namespace std::chrono_literals;
    const auto date = 2021y / std::chrono::March / 30;

    std::cout << std::format("birthday: {}\n", std::chrono::November / 28 / 2021);

    // 星期和月份名称由 locale 决定；这里用默认经典 locale，所以得到英文名称。
    std::cout << std::format("ymd: {3:%A}, {2:%B} {1}, {0}\n", date.year(), date.day(), date.month(), std::chrono::weekday{date});
#if defined(CPP_TOUR_ENABLE_TIME_ZONES)
    // 输出带时区的时间还需要标准库支持和时区数据库；本次没有执行。
    std::cout << std::format("zt: {}\n", std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()});
#endif

    // 接口要求传入左值，所以先把 2 放进 value；本例的 int 会按值保存。
    int value = 2;

    std::string runtime_format{"{}"};

    std::cout << "runtime: " << std::vformat(runtime_format, std::make_format_args(value)) << '\n';

    // %F 要求日期，传入的却是 int；vformat 在运行时检查到不匹配并抛出 format_error。
    runtime_format = "{:%F}";
    try { (void)std::vformat(runtime_format, std::make_format_args(value)); }
    catch (const std::format_error&) { std::cout << "runtime mismatch: format_error\n"; }
    std::string buffer;

    // back_inserter 把字符逐个追加到 buffer，string 会按需要增长。
    std::format_to(std::back_inserter(buffer), "iterator: {} {}\n", "Hi!", 2022);

    std::cout << buffer;

    // println 用标准格式字符串直接输出并换行；这是 C++23 接口，已实际运行。
    std::println("C++23 print: {}", 23);
}
```

实际输出：

```text
Hello, World
1234 4d2 2322 1234 10011010010
333 6f 336 0
123.456; 1.234560e+02; 1.edd2f1a9fbe77p+6; 123.456000; 123.456
precision(8): 1234.5679 1234.56789 123456
precision(4): 1235 1234.56789 123456
next: 1234.56789
alignment: |****42| |42____|
birthday: 2021-11-28
ymd: Tuesday, March 30, 2021
runtime: 2
runtime mismatch: format_error
iterator: Hi! 2022
C++23 print: 23
```

## 11.7 流（Streams）

来源：书中第 146—147 页；PDF 第 159—160 页。

标准库提供下面五类流；需要处理通信等其他数据源时，也可以编写自己的流缓冲。

| 流族 | 连接对象 | 章节 |
|---|---|---|
| 标准流 | 系统标准 I/O | 11.7.1 |
| 文件流 | 文件 | 11.7.2 |
| 字符串流 | 拥有的字符串缓冲 | 11.7.3 |
| 内存流 | 调用者提供的固定内存 | 11.7.4 |
| 同步流 | 多线程共享输出的协调缓冲 | 11.7.5 |

流不能复制，函数通常接收流的引用，直接操作调用者的流。
很多具体流可以移动，但基础流的移动操作是 protected，外部代码不能直接调用。
因此即使文档说流是“move only”，也不能把标准 cout 按值移动给另一个对象。

这些流类用模板参数决定字符类型；常用别名帮程序省去完整模板写法。
`ostream` 是 `basic_ostream<char>`。

`wostream` 使用 `wchar_t`。
宽字符流保存 wchar_t 字符；wchar_t 多宽、采用什么编码，由实现决定。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_07_stream_families_and_concrete_move.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §11.7；原书第 146—147 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

// 把整数写入调用者提供的流，可以是字符串流或文件流；调用时这个流必须还在。
void write_value(std::ostream& output, int value)
{
    output << value;
}

int main()
{
    static_assert(!std::is_copy_constructible<std::ostringstream>::value, "streams cannot be copied");
    static_assert(std::is_move_constructible<std::ostringstream>::value, "concrete string streams can move");

    std::ostringstream original;
    write_value(original, 42);

    // 可以把这个字符串流移动给另一个对象；不能用同样方式把标准 cout 按值移走。
    std::ostringstream moved{std::move(original)};

    // 只检查 moved 取得了 42，不假定 original 移动后还保存哪些字符。
    assert(moved.str() == "42");

    std::cout << "moved concrete stream: " << moved.str() << '\n';

    std::wostringstream wide;

    wide << L"wide";

    assert(wide.str() == L"wide");

    std::cout << "wide family: true\n";
}
```

实际输出：

```text
moved concrete stream: 42
wide family: true
```

### 11.7.1 标准流（Standard Streams）

来源：书中第 147—147 页；PDF 第 160—160 页。

| 标准流 | 用途与默认行为 |
|---|---|
| cout | 普通输出 |
| cerr | 错误输出，默认 unitbuf，每次操作后刷新 |
| clog | 日志输出，未设置 unitbuf |
| cin | 标准输入，默认绑定 cout |

读取 cin 前，通常会先把它绑定的 cout 缓冲内容送出，让输入提示先显示。
原书用“cerr 无缓冲”概括这点；标准保证的是设置 unitbuf 后请求刷新，不能因此断定没有缓冲区。
具体缓冲与终端行为还取决于实现和设备。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_07_01_standard_stream_roles_and_flags.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §11.7.1；原书第 147—147 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    // unitbuf 要求正常输出操作后送出缓冲内容；不能因此断定 cerr 没有缓冲区。
    const bool errors_flush = (std::cerr.flags() & std::ios_base::unitbuf) != 0;

    // cin 绑定 cout，读取前先刷新 cout，让已经写出的输入提示先送出。
    const bool input_tied = std::cin.tie() == &std::cout;

    assert(errors_flush && input_tied);

    std::cout << std::boolalpha << "cerr unitbuf: " << errors_flush << '\n';
    std::cout << "cin tied to cout: " << input_tied << '\n';
    std::cout << "roles: cout=output cerr=errors clog=logs cin=input\n";
}
```

实际输出：

```text
cerr unitbuf: true
cin tied to cout: true
roles: cout=output cerr=errors clog=logs cin=input
```

### 11.7.2 文件流（File Streams）

来源：书中第 147—147 页；PDF 第 160—160 页。

**原书片段与必要补全**（书第147页）。

```cpp
ofstream ofs{"target"};
if (!ofs) throw runtime_error{"couldn't open 'target' for writing"};
ifstream ifs{"source"};
if (!ifs) throw runtime_error{"couldn't open 'source' for reading"};
```

原书用未定义的 error(...) 报错；此处明确补成异常。完整例为避免覆盖用户文件，在独立临时目录里生成输入输出，并另演示二进制与定位。


`<fstream>` 提供用于读取的 ifstream、用于写入的 ofstream，以及双向访问的 fstream。
构造文件流时尝试打开文件；先检查打开是否成功，再读写数据。
路径可以来自 filesystem::path。

文件位置及打开模式有更细的控制，原书未展开。
本例补充二进制模式及 seekp、seekg 的基本用法。
双向文件流要从写入切到读取时，需要正确处理刷新或定位；本例先 flush，再用 seekg 移回开头。

文件流销毁时会关闭文件；重要写入最好主动 close，再检查最后写入和关闭有没有失败。
本例把临时目录交给 TaskDirectory 管理，它不能复制或移动，避免多个对象都负责删除同一目录。
只有新建目录成功后，它才负责清理；销毁时尝试删除自己的目录，清理失败也不会抛出异常。

程序在系统临时根目录下创建自己的运行目录，结束时尝试清理，
因此不会在源目录中留下生成的文件。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_07_02_file_stream_raii_and_open_checks.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §11.7.2；原书第 147—147 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>

import std;

// 负责清理自己创建的临时目录；不能复制或移动，避免多个对象负责删除同一目录。
class TaskDirectory {
    std::filesystem::path path_;
    // 只有创建目录成功后才设为 true；销毁时只有 true 才尝试清理这个目录。
    bool owned_ = false;

public:
    // 构造成功就已经创建了目录；系统出错或所有候选名字都用完时抛出异常。
    explicit TaskDirectory(const std::string& task)
    {
        // 先准备好路径再创建目录；创建成功后只改 bool 标记，这一步不会抛出异常。
        const auto root = std::filesystem::temp_directory_path();
        for (int attempt = 0; attempt != 1000; ++attempt) {
            path_ = root / (task + "_" + std::to_string(attempt));
            std::error_code error;
            if (std::filesystem::create_directory(path_, error)) {
                owned_ = true;
                return;
            }

            if (error) throw std::filesystem::filesystem_error("create task directory", path_, error);
        }

        throw std::runtime_error("no task directory available");
    }

    TaskDirectory(const TaskDirectory&) = delete;
    TaskDirectory& operator=(const TaskDirectory&) = delete;

    TaskDirectory(TaskDirectory&&) = delete;
    TaskDirectory& operator=(TaskDirectory&&) = delete;

    // 尝试删除自己创建的目录；清理出错也不抛出异常，目录可能仍留在磁盘上。
    ~TaskDirectory() noexcept
    {
        if (owned_) {
            try { std::error_code error; std::filesystem::remove_all(path_, error); }
            catch (...) {}
        }
    }

    // 返回 path_ 的引用，不复制路径；使用这个引用时，TaskDirectory 对象必须还在。
    const std::filesystem::path& path() const noexcept { return path_; }
};

int main()
{
    const TaskDirectory directory{"tour3_11_07_02"};
    const auto file = directory.path() / "record.bin";
    {
        // binary 不做平台文本换行转换；这里仍把 Hello, file! 当字符文本写入。
        std::ofstream output{file, std::ios::binary};
        if (!output) return 1;
        output << "Hello, file!\n";

        // 主动 close 后检查流状态，才能知道最后一次缓冲写入或关闭有没有失败。
        output.close();
        if (!output) return 2;
    }

    std::ifstream input{file, std::ios::binary};
    if (!input) return 3;
    std::string line;
    if (!std::getline(input, line)) return 4;

    assert(line == "Hello, file!");

    input.close();
    std::fstream both{file, std::ios::in | std::ios::out | std::ios::binary};
    if (!both) return 5;
    both.seekp(0);

    both << 'h';

    // 先把 h 的写入刷新，再移回文件开头读取，检查首字符已经改成 h。
    both.flush();
    both.seekg(0);
    char first = '\0';
    if (!both.get(first)) return 6;

    assert(first == 'h');

    both.close();
    if (!both) return 7;

    std::cout << "read: " << line << '\n' << "read/write first: " << first << '\n';

    // 这里没有要求流在出错时抛异常；打开失败会记在状态中，可以用 !missing 检查。
    std::ifstream missing{directory.path() / "missing"};

    assert(!missing);

    std::cout << "missing file detected: true\n";
}
```

实际输出：

```text
read: Hello, file!
read/write first: h
missing file detected: true
```

### 11.7.3 字符串流（String Streams）

来源：书中第 147—148 页；PDF 第 160—161 页。

**原书片段与必要补全**（书第147—148页）。

```cpp
// 先把 arg 写成文本，再按 Target 读取；允许尾部空白，有其他残留或转换失败则抛异常。
template<typename Target = string, typename Source = string>
Target to(Source arg)
{
    stringstream buf;
    Target result;
    if (!(buf << arg) || !(buf >> result) || !(buf >> ws).eof())
        throw runtime_error{"to<>() failed"};
    return result;
}
```

原书的 Source 按值传入，三次流状态检查也保留。完整例改为 const 引用，并用 {} 初始化结果；这些是补充接口的变化。
四种 to 调用和温度格式仍完成原书任务。


`<sstream>` 提供以下类型。

| 字符串流 |
|---|
| `istringstream` |
| `ostringstream` |
| `stringstream` |

它们分别用于读取、写入和双向访问内部字符串，
适合先在内存里拼出文本，或把值写成文本后再按目标类型读回。

ostringstream 的 str 把缓冲内容复制成 string，副本自己保存字符。
C++20 的 view 返回 string_view，直接读取流内字符，不复制也不负责释放。
原书以 scientific 格式输出温度，再读取内存缓冲内容。

读取 view 时，流对象和它的字符存储必须还在；视图不会让流对象延后销毁。
重设缓冲、写入太多而换了存储，或销毁流之后，旧视图可能不能再用。
str 已把字符复制出来，之后修改或销毁流，都不会改变这份副本。

可先用 ostringstream 为 GUI 格式化文本。
来自 GUI 的文本也可放入 istringstream，用格式化输入读取。
转换函数先把 Source 写成文本，再按 Target 的规则读取，最后检查后面有没有没读完的内容。

用 `std::ws` 跳过尾部空白后检查 EOF，允许尾部空白，拒绝剩余的非空白字符。
提取失败或仍有非空白内容时抛出 runtime_error。
这个检查不能保证任意两个类型都能互相转换，更不能保证转换后完全相同；精度和 locale 设置仍会影响结果。

| 调用 | 模板参数来源 |
|---|---|
| to<string,double>(1.2) | 两者显式指定 |
| to<string>(1.2) | Target 指定，Source 推导 |
| to<>(1.2) | Target 默认，Source 推导 |
| to(1.2) | 参数均可默认或推导，省略空尖括号 |

string 的格式化提取只读取一个词，不保留内部空白。
要保留中间空格和整段字符时，直接复制字符串或用 getline，不用 string 的 >> 读取。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_07_03_stringstream_conversion_and_full_consumption.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §11.7.3；原书第 147—148 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

// 先把 argument 写成文本，再按 Target 读取；Source 要支持 <<，Target 要支持 {} 初始化和 >>。
// 返回读出的值，末尾可以有空白；转换检查失败或还有其他字符时，抛出 runtime_error。
template<typename Target = std::string, typename Source = std::string>
Target to(const Source& argument)
{
    std::stringstream buffer;
    Target result{};

    // 只读出前面的值还不够；ws 跳过空白后检查末尾，才能排除 42x 这类仍有残留的输入。
    if (!(buffer << argument) || !(buffer >> result) || !(buffer >> std::ws).eof())
        throw std::runtime_error{"to conversion failed"};
    return result;
}

int main()
{
    std::ostringstream output;

    // 先把温度按科学计数法写进内存里的字符串流，与原书的用途相同。
    output << "{temperature," << std::scientific << 123.4567890 << '}';

    if (!output) return 1;
    const std::string copy = output.str();

    // borrowed 直接读取 output 内的字符，不复制，也不负责释放；下面只在重设缓冲前使用它。
    const std::string_view borrowed = output.view();

    assert(borrowed == copy);

    std::cout << "borrowed view: " << borrowed << '\n';

    // 重设缓冲后不再使用旧视图；copy 已经复制了字符，仍可独立读取。
    output.str("replacement");

    assert(copy.starts_with("{temperature,") && output.view() == "replacement");

    std::cout << "owned copy after reset: " << copy << '\n';
    std::cout << "current view: " << output.view() << '\n';

    const auto explicit_result = to<std::string, double>(1.2);
    const auto deduced_result = to<std::string>(1.2);
    const auto defaulted_result = to<>(1.2);
    const auto no_brackets = to(1.2);

    assert(explicit_result == deduced_result && deduced_result == defaulted_result && defaulted_result == no_brackets);

    std::cout << "template forms: " << no_brackets << '\n';

    const int integer = to<int>(std::string{"42  "});

    assert(integer == 42);

    std::cout << "integer: " << integer << '\n';

    try { (void)to<int>(std::string{"42x"}); }
    catch (const std::runtime_error&) { std::cout << "trailing characters rejected\n"; }

    // >> 只读出 two，后面还有 words，所以转换失败；这个函数不能原样转换任意字符串。
    try { (void)to<std::string>(std::string{"two words"}); }
    catch (const std::runtime_error&) { std::cout << "string extraction reads one token\n"; }
}
```

实际输出：

```text
borrowed view: {temperature,1.234568e+02}
owned copy after reset: {temperature,1.234568e+02}
current view: replacement
template forms: 1.2
integer: 42
trailing characters rejected
string extraction reads one token
```

### 11.7.4 内存流（Memory Streams）

来源：书中第 148—149 页；PDF 第 161—162 页。

**原书片段与必要补全**（书第148—149页）。

```cpp
// 将 arg 写进固定的 buf；流使用期间 buf 必须还在，写不下时不会自动扩容。
void user(int arg)
{
    array<char,128> buf;
    ospanstream ss(buf);
    ss << "write " << arg << " to memory\n";
}
```

原书固定 128 字符的缓冲和 ospanstream 写法保留，工具链支持 C++23 接口时才能编译。
下面用本地 MemorySpanBuffer 展示 streambuf 如何连接内存；运行这个本地类不代表标准 spanstream 已经运行。


内存流直接在调用者给出的字符数组等存储中读写，不必再建一个可增长的字符串。
旧的 strstream 已长期弃用；替代它的 spanstream 在 C++23 正式加入。
流不负责释放外部内存；读写期间，调用者提供的存储必须还在，这叫借用存储。

| C++23 类型 | 用途 |
|---|---|
| ospanstream | 写入可写 span<char> |
| ispanstream | 从 span<const char> 或可写 span 读取 |
| spanstream | 在可写 span 上双向读写 |
| basic_spanbuf | 连接固定内存与流的缓冲区 |

ospanstream 也能把值写成文本，但写入的是固定外部存储，写不下时不能自动增长。
输出流的 span() 返回已经写入的字符范围，后面不会自动补上零字符。
写入超过容量时，流会设置失败状态，而不会越过缓冲区边界。

标准 API 分支要求 `<spanstream>` 及相应的功能测试宏。
本机验证的 Apple Clang 21 和 LLVM 20 标准库均缺少该头文件。
因此本次只运行了本地 MemorySpanBuffer 教学分支。

这个本地类型仅展示如何连接 streambuf 与固定 span，以及超出容量时的失败行为。
这个本地类没有实现标准 spanstream 的全部定位和打开模式行为。
文档保留标准 API 的代码，但下面的输出仅来自本地分支，不能证明标准分支已运行。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_07_04_cpp23_spanstream_and_local_streambuf.cpp)。完整模块补充：C++23；不含模块导入：C++23。

```cpp
// 对应《A Tour of C++》第三版 §11.7.4；原书第 148—149 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>
#include <version>

import std;

#if __has_include(<spanstream>)
#endif

#if !defined(__cpp_lib_spanstream) || __cpp_lib_spanstream < 202106L
// 这个本地类型只演示流怎样连接固定内存，不是 std::spanstream 的实现。
// 直接使用调用者的可写存储，不复制、不释放、不扩容；流使用期间，原存储必须还在。
class MemorySpanBuffer : public std::streambuf {
    std::span<char> storage_;

public:
    // storage 不能为空，否则初始化首尾指针时可能对空指针做算术运算。
    explicit MemorySpanBuffer(std::span<char> storage) : storage_{storage}
    {
        assert(!storage_.empty());
        setp(storage_.data(), storage_.data() + storage_.size());
        setg(storage_.data(), storage_.data(), storage_.data() + storage_.size());
    }

    MemorySpanBuffer(const MemorySpanBuffer&) = delete;
    MemorySpanBuffer& operator=(const MemorySpanBuffer&) = delete;

    // 返回从开头到当前写位置的字符视图，直接使用原存储，不复制，也不补零结尾。
    std::span<char> written() const
    {
        return storage_.first(static_cast<std::size_t>(pptr() - pbase()));
    }
};
#endif

int main()
{
    // 先创建数组，后创建流；流会先销毁，因此使用数组字符时数组仍在。
    std::array<char, 128> buffer{};
#if defined(__cpp_lib_spanstream) && __cpp_lib_spanstream >= 202106L
    // C++23 接口的 span() 只给出已写入的字符，不会自动在后面加零。
    std::ospanstream output{std::span<char>{buffer}};

    output << "write " << 42 << " to memory\n";

    if (!output) return 1;

    const auto written = output.span();
    std::ispanstream input{std::span<const char>{written}};

    std::array<char, 16> bidirectional_buffer{};
    std::spanstream both{std::span<char>{bidirectional_buffer}};

    both << 7;

    both.seekg(0);
    int bidirectional_value = 0;
    if (!(both >> bidirectional_value)) return 2;

    assert(bidirectional_value == 7);

    std::array<char, 4> small{};

    // 数组只能放 4 个字符，写不下 5 个；fail() 能检查失败，但不代表只设置了 failbit。
    std::ospanstream limited{std::span<char>{small}};

    limited << "12345";

    assert(limited.fail());

    std::cout << "implementation: standard C++23 spanstream\n";
#else
    // 当前库没有 spanstream，下面用本地缓冲区连接固定 span 来演示读写。
    MemorySpanBuffer output_buffer{buffer};
    std::ostream output{&output_buffer};

    output << "write " << 42 << " to memory\n";

    if (!output) return 1;

    const auto written = output_buffer.written();
    MemorySpanBuffer input_buffer{written};
    std::istream input{&input_buffer};
    std::array<char, 4> small{};

    // 本地缓冲也不能增长；写不下时，ostream 会记录失败状态。
    MemorySpanBuffer small_buffer{small};
    std::ostream limited{&small_buffer};

    limited << "12345";

    assert(limited.fail());

    std::cout << "implementation: local MemorySpanBuffer; standard API unavailable\n";
#endif

    // 给出已经写入的长度，只读取这段字符，不读取数组中剩下的位置。
    std::string_view text{written.data(), written.size()};

    assert(text == "write 42 to memory\n");

    std::cout << text;

    std::string command;
    int value = 0;
    if (!(input >> command >> value)) return 3;

    assert(command == "write" && value == 42);

    std::cout << "parsed: " << command << ' ' << value << '\n';
    std::cout << "fixed capacity overflow: failbit\n";
}
```

实际输出：

```text
implementation: local MemorySpanBuffer; standard API unavailable
write 42 to memory
parsed: write 42
fixed capacity overflow: failbit
```

### 11.7.5 同步流（Synchronized Streams）

来源：书中第 149—149 页；PDF 第 162—162 页。

**原书片段与必要补全**（书第149页）。

```cpp
// 用同步流把 x 和 s 一起写出；同时写同一目标的线程也要用同步流，s 的并发修改仍需另行同步。
void safer(int x, string& s)
{
    osyncstream oss(cout);
    oss << x;
    oss << s;
}
```

原书 unsafe 分两次把 x 和 s 写进同一个 cout。默认同步的标准流允许并发调用，但两次写入之间仍可能插入其他线程的字符。
其他线程也要通过连接同一底层缓冲的 osyncstream 输出；原书段末误写 ostringstreams，这里按上下文改为 osyncstream。
完整例先检查内存中的消息完整，再排序显示；两个线程的实际执行顺序不固定。


多线程共享输出时，应由一个线程独占，或同步访问。
osyncstream 先把本次字符存到内部缓冲；销毁或调用 emit 时，再把整段字符一起写到目标。
要让整段消息不被拆开，所有同时写同一底层缓冲的线程都要通过 osyncstream 输出。

直接写入 cout 的内容仍可能插入同步段之间，或影响最终展示。
同步保证要求这些线程共享同一底层缓冲区，并一致使用同步接口。
osyncstream 只协调输出；多个线程读写同一个字符串等用户数据时，仍要单独同步。

标准 cout 默认保持同步，允许并发访问，但多次插入仍可能交错。
普通字符串流、文件流等没有因此获得任意并发读写的保证。
示例先 join 等两个线程结束，再读取目标并检查整条消息，最后排序，让显示顺序固定。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_07_05_osyncstream_atomic_messages.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §11.7.5；原书第 149—149 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    std::ostringstream target;
    // 每次调用把一条完整消息写入 target；所有调用结束前，target 必须还在。
    // 所有同时写入这个缓冲区的操作都要经过 osyncstream，才能保证消息不会互相拆开。
    const auto write_message = [&target](int number) {
        // 每次调用有自己的 output，先保存本条消息，函数返回时销毁 output 并一起写出。
        std::osyncstream output{target};
        output << "worker " << number << ": complete\n";
    };
    std::thread first{write_message, 1};
    std::thread second{write_message, 2};
    first.join();
    second.join();

    // 等两个线程都结束后才读取 target，避免读取时还有线程正在写入。
    std::istringstream input{target.str()};
    std::array<std::string, 2> lines;
    if (!std::getline(input, lines[0]) || !std::getline(input, lines[1])) return 1;
    std::string extra;
    const bool extra_read = static_cast<bool>(std::getline(input, extra));

    assert(!extra_read);

    // 两条消息谁先写入不固定；检查完整性后，先排序再显示。
    std::sort(lines.begin(), lines.end());

    assert(lines[0] == "worker 1: complete" && lines[1] == "worker 2: complete");

    for (const auto& line : lines) std::cout << line << '\n';
    std::cout << "complete synchronized messages: 2\n";
}
```

实际输出：

```text
worker 1: complete
worker 2: complete
complete synchronized messages: 2
```

## 11.8 C 风格 I/O（C-style I/O）

来源：书中第 149—150 页；PDF 第 162—163 页。

C++ 标准库保留 printf、scanf 等 C I/O。
格式说明写成一种类型，实际却传入另一种类型时，可能产生未定义行为；C 风格输入也容易因为类型或缓冲大小写错而出错。
C 风格接口也难以直接扩展到用户类型。

原书用 `%g` 配 int 的片段不能作为有效程序执行。

原书片段（不执行）：

```cpp
// 未定义行为：%g 要求 double，这里却传入 int；printf 的可变参数类型不匹配。
printf("an int %g and a string '%s'\n",123,"Hello!");
```

输出整数应使用 `%d`，也可以改用 format 的 `{}`。
本例执行类型匹配的 printf，并对照 format、print。

仅使用 C++ 标准流且关注性能时，可在首次 I/O 前调用 `sync_with_stdio(false)`，
关闭 C 与 C++ 标准流的同步；是否更快、快多少，需要实际测量。
关闭同步后再混用 printf 和 cout，不能继续假定两者会按原来的相对顺序输出。

本例混用两类 I/O，因此保留默认同步。
偏好格式串输出时，format 更具类型安全性；print 属于 C++23。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_08_c_stdio_and_type_safe_print.cpp)。完整模块补充：C++23；不含模块导入：C++23。

```cpp
// 对应《A Tour of C++》第三版 §11.8；原书第 149—150 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    // 这里同时用 printf 和 C++ 输出，保留默认同步设置来保持相对输出顺序。
    const int result = std::printf("C printf: an int %d and a string '%s'\n", 123, "Hello!");

    // printf 返回写出的字符数，出错时返回负数；它不是返回参数 123。
    if (result < 0) return 1;

    std::cout << std::format("format: an int {} and a string '{}'\n", 123, "Hello!");
    std::println("print: an int {} and a string '{}'", 123, "Hello!");

    // %g 需要 double，不能传 int；这个错误组合会产生未定义行为，这里不执行它。
    assert(result > 0);
}
```

实际输出：

```text
C printf: an int 123 and a string 'Hello!'
format: an int 123 and a string 'Hello!'
print: an int 123 and a string 'Hello!'
```

## 11.9 文件系统（File System）

来源：书中第 150—150 页；PDF 第 163—163 页。

filesystem 用来操作路径、文件和目录，例如复制文件、查询属性和遍历目录。读取文件内容可以使用 ifstream 等文件流。
各系统的路径、属性与操作差异较大。
包含 `<filesystem>` 后，可以用同一组接口连接路径、遍历目录、查询文件类型和权限。

同样的接口不表示所有平台规则都一样；权限、文件命名和路径编码仍受系统限制。
Unicode 路径处理需要结合系统的本机编码约定。
原书建议查阅以下参考文档。

| 参考文档 |
|---|
| cppreference |
| Boost.Filesystem |

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_09_portable_filesystem_path_navigation.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §11.9；原书第 150—150 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    // 这里仅组成路径文本，没有访问磁盘，也没有创建目录或文件。
    const auto path = std::filesystem::path{"project"} / "src" / "lesson.cpp";

    assert(path.filename() == "lesson.cpp" && path.extension() == ".cpp");

    // generic_string 用通用分隔符 / 显示路径，便于看清连接后的各个组件。
    std::cout << "path: " << path.generic_string() << '\n';
    std::cout << "parent: " << path.parent_path().generic_string() << '\n';
    std::cout << "extension: " << path.extension().generic_string() << '\n';
}
```

实际输出：

```text
path: project/src/lesson.cpp
parent: project/src
extension: .cpp
```

### 11.9.1 路径（Paths）

来源：书中第 150—153 页；PDF 第 163—166 页。

**原书片段与必要补全**（书第150—153页）。

```cpp
// p 是目录时遍历这一层；文件系统操作异常在本函数中报告到 cerr。
void print_directory(filesystem::path p)
try {
    if (filesystem::is_directory(p)) {
        cout << p << ":\n";
        for (const filesystem::directory_entry& x : filesystem::directory_iterator{p})
            cout << "  " << x.path() << '\n';
    }
} catch (const filesystem::filesystem_error& ex) {
    cerr << ex.what() << '\n';
}
```

原书对 .、..、/、c: 和用户输入的路径调用这个函数；完整例只遍历自己创建的目录，再按扩展名分类。
原书的 `const path& f=x` 用了 directory_entry 到路径的转换；完整例直接写 x.path()，说明路径从目录条目取得。


创建 path 只是保存路径；它不会访问磁盘检查文件是否存在。
可以用 argv 构造路径，也可以把路径直接传给 ofstream 打开文件。
这个路径能不能用，还要看操作系统；实际操作后仍要检查失败状态或异常。

可遍历 .、..、系统根目录或用户输入的路径。
访问权限和根路径语法受系统约定限制。

以下三项查询各自独立执行。

| 查询接口 |
|---|
| `exists` |
| `is_regular_file` |
| `file_size` |

查询完以后，其他进程可能马上删除或修改文件；一次 exists 成功，不能保证接着打开也成功。
两个路径文本不同，也可能指向同一个物理文件，不能只靠路径比较判断。

| 文件系统类型 | 用途 |
|---|---|
| path | 文件或目录路径 |
| filesystem_error | 文件系统操作异常 |
| directory_entry | 目录条目，包含路径与可查询属性 |
| directory_iterator | 单层目录遍历 |
| recursive_directory_iterator | 目录及子目录遍历 |

| 路径类型或操作 | 含义 |
|---|---|
| value_type | 本机字符类型：典型 POSIX 为 char，Windows 为 wchar_t |
| string_type | basic_string<value_type> |
| const_iterator | 按路径组件访问的双向迭代器 |
| iterator | const_iterator 的别名 |
| p=p2 | 赋值 |
| p/=p2 | 按路径规则添加组件，需要时插入分隔符 |
| p+=p2 | 直接追加路径字符，不自动加分隔符 |
| native() | 返回原生路径字符串的只读引用，没有复制字符串 |
| string() | 转换为 string 的表示，受本机编码影响 |
| generic_string() | 通用格式，以 / 分隔组件 |
| filename() | 最后的文件名组件 |
| stem() | 去掉最后扩展名的文件名部分 |
| extension() | 最后扩展名，通常含点 |
| begin()、end() | 路径组件迭代边界 |
| ==、!= | 比较路径文本的组件，不检查磁盘上的文件身份 |
| <、<=、>、>= | 按路径文本组件比较先后顺序 |
| is>>p、os<<p | 用引号和转义读写路径文本，保留中间空格 |
| u8path(s) | 原书 UTF-8 源构造方式；C++20 起已弃用 |

现代代码可直接从 u8string 或 UTF-8 字面量构造 path。
原书的 `c:` 示意 Windows 卷路径，卷相对路径与根路径并不相同。
不要把某个平台的路径字符串规则用于所有系统。

目录不一定按名字顺序返回；想固定显示顺序，就先把路径保存到 vector，再排序。
`recursive_directory_iterator` 包含子目录。

遍历可能受权限影响。
递归遍历默认不进入目录符号链接指向的目录；主动开启跟随时，要防止链接让遍历绕回之前的目录。

按 extension 分类 `.exe`、`.cpp`、`.C`、`.cxx` 只是命名约定。
名字以 .cpp 结尾，不保证里面真是 C++ 源码；.exe 也不保证可执行权限，具体遍历见下节。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_09_01_path_components_join_and_quoted_io.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §11.9.1；原书第 150—153 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>

import std;

int main(int argc, char* argv[])
{
    namespace fs = std::filesystem;
    fs::path path{"dir"};
    path /= "hypothetical.cpp";
    fs::path appended = path;

    // += 直接追加 .bak，得到 hypothetical.cpp.bak；最后一个扩展名是 .bak。
    appended += ".bak";

    assert(path.stem() == "hypothetical" && appended.extension() == ".bak");

    std::cout << "joined: " << path.generic_string() << '\n';
    std::cout << "appended: " << appended.generic_string() << '\n';
    std::cout << "filename/stem/extension: " << path.filename().generic_string() << '/'
              << path.stem().generic_string() << '/' << path.extension().generic_string() << '\n';

    // 遍历时分别得到目录名和文件名，不是一个个字符；转成 string 时还要遵守平台编码。
    for (const auto& component : path) std::cout << "component: " << component.generic_string() << '\n';

    const fs::path spaced{"dir/file name.cpp"};
    std::ostringstream encoded;

    // 输出路径时会加引号和转义，读回时文件名里的空格不会把路径截断。
    encoded << spaced;

    std::istringstream decoded{encoded.str()};
    fs::path restored;
    if (!(decoded >> restored)) return 1;

    assert(restored == spaced);

    std::cout << "quoted path: " << encoded.str() << '\n';

    // C++20 起可以从 char8_t 的 UTF-8 文本创建 path；native() 用什么编码仍取决于平台。
    const fs::path utf8{u8"dir/lesson.cpp"};

    assert(utf8.filename() == "lesson.cpp");

    if (argc > 1) {
        const fs::path argument{argv[1]};
        std::error_code error;
        const bool present = fs::exists(argument, error);

        // 先看 error；查询出错要处理错误，查询成功但返回 false 通常表示路径不存在。
        if (error) return 2;
        std::cout << "argument exists: " << std::boolalpha << present << '\n';
    }
}
```

实际输出：

```text
joined: dir/hypothetical.cpp
appended: dir/hypothetical.cpp.bak
filename/stem/extension: hypothetical.cpp/hypothetical/.cpp
component: dir
component: hypothetical.cpp
quoted path: "dir/file name.cpp"
```

### 11.9.2 文件与目录（Files and Directories）

来源：书中第 153—154 页；PDF 第 166—167 页。

标准库提供可在多种系统上合理实现的常见文件操作。
同一操作还可能接收权限等更多参数；原书没有详细介绍这些用法。

| 文件系统操作 | 作用 |
|---|---|
| exists(p) | 查询文件系统对象是否存在 |
| copy(p1,p2) | 复制文件或目录，失败抛异常 |
| copy(p1,p2,e) | 同上，用 error_code 报告失败 |
| copy_file(p1,p2) | 复制文件内容，返回是否复制 |
| create_directory(p) | 创建这一层目录，上一级目录必须已经存在 |
| create_directories(p) | 同时创建必要的中间目录 |
| current_path() | 查询进程当前工作目录 |
| current_path(p) | 改变整个进程的工作目录，其他相对路径操作也会受影响 |
| file_size(p) | 普通文件大小，单位为字节 |
| remove(p) | 删除文件或空目录，返回是否删除 |

多数访问操作可以通过异常或 error_code 报告错误。
预期经常失败时，可选择错误码重载；遇到异常情况时，可选择抛异常的重载。
无论选择哪种形式，都要检查并处理错误；传了 error_code，操作也仍可能失败。

使用错误码的重载可以把文件系统操作错误写进 error_code，但不能一概保证分配等其他步骤绝不抛异常。
路径不存在时，exists 可以正常返回 false，error_code 仍为空；false 本身不表示查询失败。
某些操作没有完全对应的错误码重载，应按具体函数签名使用。

| 文件类型查询 | 含义 |
|---|---|
| is_block_file | 块设备 |
| is_character_file | 字符设备 |
| is_directory | 目录 |
| is_empty | 空文件或空目录；是属性查询，不是类型 |
| is_fifo | 命名管道 |
| is_other | 已存在且非普通文件、目录、符号链接的其他类型 |
| is_regular_file | 普通文件 |
| is_socket | 命名 IPC socket |
| is_symlink | 符号链接 |
| status_known | 类型信息不是 file_type::none |

多数类型查询接受 path 或 file_status；is_empty 接受路径。
status 通常查看符号链接指向的对象；symlink_status 查看符号链接本身。

file_status::permissions 给出查询到的权限；最终能否打开或修改文件，仍要看实际操作是否成功。

本例演示创建与复制文件、排序展示目录条目、比较文件大小，以及两种错误报告方式。
按扩展名分类仅说明文件命名约定；示例不调用平台专用接口。
不改变整个进程的 current_path，避免影响同时运行的代码。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_09_02_filesystem_operations_and_file_status.cpp)。完整模块补充：C++23；不含模块导入：C++17。

```cpp
// 对应《A Tour of C++》第三版 §11.9.2；原书第 153—154 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>

import std;

// 负责清理自己创建的临时目录；不能复制或移动，避免多个对象负责删除同一目录。
class TaskDirectory {
    std::filesystem::path path_;
    // 只有创建目录成功后才设为 true；销毁时只有 true 才尝试清理这个目录。
    bool owned_ = false;

public:
    // 构造成功就已经创建了目录；系统出错或所有候选名字都用完时抛出异常。
    explicit TaskDirectory(const std::string& task)
    {
        // 先准备好路径再创建目录；创建成功后只改 bool 标记，这一步不会抛出异常。
        const auto root = std::filesystem::temp_directory_path();
        for (int attempt = 0; attempt != 1000; ++attempt) {
            path_ = root / (task + "_" + std::to_string(attempt));
            std::error_code error;

            // 只有新建成功才负责清理；目录已存在且没有其他错误时，换下一个名字继续试。
            if (std::filesystem::create_directory(path_, error)) {
                owned_ = true;
                return;
            }

            if (error) throw std::filesystem::filesystem_error("create task directory", path_, error);
        }

        throw std::runtime_error("no task directory available");
    }

    TaskDirectory(const TaskDirectory&) = delete;
    TaskDirectory& operator=(const TaskDirectory&) = delete;

    TaskDirectory(TaskDirectory&&) = delete;
    TaskDirectory& operator=(TaskDirectory&&) = delete;

    // 尝试删除自己创建的目录；清理出错也不抛出异常，目录可能仍留在磁盘上。
    ~TaskDirectory() noexcept
    {
        if (owned_) {
            try { std::error_code error; std::filesystem::remove_all(path_, error); }
            catch (...) {}
        }
    }

    // 返回 path_ 的引用，不复制路径；使用这个引用时，TaskDirectory 对象必须还在。
    const std::filesystem::path& path() const noexcept { return path_; }
};

int main()
{
    namespace fs = std::filesystem;
    const TaskDirectory directory{"tour3_11_09_02"};
    const auto source = directory.path() / "lesson.cpp";
    {
        std::ofstream output{source};
        if (!output) return 1;
        output << "int main() {}\n";
        output.close();
        if (!output) return 2;
    }

    const auto nested = directory.path() / "nested" / "child";

    // true 表示新建了目录；如果这些目录本来就都有了，可以返回 false 而不报错。
    const bool made = fs::create_directories(nested);

    assert(made && fs::is_directory(nested));

    const auto copy = directory.path() / "copy.cxx";

    // 默认不覆盖已有目标；这里把副本放进自己刚创建的目录，目标还不存在。
    const bool copied = fs::copy_file(source, copy);

    assert(copied && fs::file_size(copy) == fs::file_size(source));

    std::error_code error;
    fs::copy(source, directory.path() / "another.C", error);
    if (error) return 3;

    // 这里只知道查询那一刻的文件状态；查询之后，其他进程仍可能修改文件。
    const auto status = fs::status(source);

    assert(fs::is_regular_file(status) && fs::status_known(status));

    std::cout << "regular source: " << std::boolalpha << fs::is_regular_file(status) << '\n';

    std::vector<fs::path> paths;
    for (const fs::directory_entry& entry : fs::directory_iterator{directory.path()})
        paths.push_back(entry.path().filename());

    // 目录遍历顺序不固定，先把路径排序，再按固定顺序显示。
    std::sort(paths.begin(), paths.end());
    for (const auto& path : paths) {
        std::cout << "entry: " << path.generic_string();
        const auto extension = path.extension().string();
        if (extension == ".cpp" || extension == ".C" || extension == ".cxx")
            std::cout << " [C++ name]";
        std::cout << '\n';
    }

    int recursive_count = 0;
    for (const auto& entry : fs::recursive_directory_iterator{directory.path()}) {
        (void)entry;
        ++recursive_count;
    }

    assert(recursive_count == 5);

    std::cout << "recursive entries: " << recursive_count << '\n';

    // remove 返回有没有删掉对象；对象本来就不存在时，false 不一定是错误。
    const bool removed = fs::remove(copy);

    assert(removed && !fs::exists(copy));

    const bool absent = fs::exists(directory.path() / "missing", error);

    assert(!absent && !error);

    std::cout << "absent path: false; error: false\n";

    // 文件不存在时先检查错误码，不能把返回的错误值当成文件大小。
    const auto invalid_size = fs::file_size(directory.path() / "missing", error);
    (void)invalid_size;

    assert(error);

    std::cout << "missing file_size error: true\n";

    try { (void)fs::file_size(directory.path() / "missing"); }
    catch (const fs::filesystem_error&) { std::cout << "throwing overload: filesystem_error\n"; }
}
```

实际输出：

```text
regular source: true
entry: another.C [C++ name]
entry: copy.cxx [C++ name]
entry: lesson.cpp [C++ name]
entry: nested
recursive entries: 5
absent path: false; error: false
missing file_size error: true
throwing overload: filesystem_error
```

## 11.10 建议（Advice）

来源：书中第 154—156 页；PDF 第 167—169 页。

| 序号 | 原书建议 |
|---|---|
| 1 | iostream 按类型选择读写操作，也能为用户类型添加 << 和 >>；§11.1。 |
| 2 | 能直接按类型读取时，就用流提取；需要检查字符细节时再逐字符读；§11.3。 [CG: SL.io.1] |
| 3 | 输入可能不符合格式，读完后先检查结果再使用值；§11.3。 [CG: SL.io.2] |
| 4 | 只需换行时用 '\n'，需要立即刷新时再用 endl。 [CG: SL.io.50] |
| 5 | 用户类型能清楚地写成文本时，可以为它定义 << 和 >>；§11.5。 |
| 6 | 普通信息写到 cout，错误信息写到 cerr；§11.1。 |
| 7 | 流可处理 char、wchar_t，或支持所需操作的自定义字符类型；§11.7。 |
| 8 | 需要二进制 I/O 时，选择合适模式；binary 不会把 << 自动改成原始对象字节写入；§11.1。 |
| 9 | 标准输入输出、文件和内存字符串各有对应的流类；§11.7。 |
| 10 | 一次表达式可以连续写多个 <<，按顺序输出几个值；§11.2。 |
| 11 | 一次表达式可以连续写多个 >>，再检查整个表达式是否成功；§11.3。 |
| 12 | 读入 string 时它会按需增长，不受预设数组长度限制；分配仍可能失败；§11.3。 |
| 13 | 默认 >> 先跳过开头的空格和换行；需要保留它们时选择其他读取方式；§11.3。 |
| 14 | 检查 fail 状态并处理可恢复错误；不能只清掉 badbit 就忽略底层错误；§11.4。 |
| 15 | 为用户类型编写 << 和 >>，把它的文本规则放在对应函数里；§11.5。 |
| 16 | 这些操作符可以写成普通函数，不需要改 istream 或 ostream 类；§11.5。 |
| 17 | 需要改变进制、精度或对齐时，用流操纵符或 format 的字段说明符；§11.6。 |
| 18 | 改变流的 precision 后，后面的浮点数也按新精度显示；§11.6.1。 |
| 19 | 设置 scientific 等浮点格式后，后面的浮点数继续使用它；§11.6.1。 |
| 20 | 使用基础操纵符前，包含 ios、iostream 等对应头文件；§11.6。 |
| 21 | 多数流格式会继续生效；width 通常只用于下一个适用字段；§11.6.1。 |
| 22 | 使用 setw、setprecision 等带参数操纵符时，需要 iomanip；§11.6。 |
| 23 | 时间和日期有标准输出格式，但时区输出还要满足支持条件；§11.6。 |
| 24 | 流不能复制；很多具体流可以移动，但不能把标准 cout 按值移走；§11.7。 |
| 25 | 文件流构造后，先检查打开成功，再读取或写入；§11.7.2。 |
| 26 | 想先在内存里写出文本，可以用字符串流或固定内存流；§11.7.3、§11.7.4。 |
| 27 | 源类型能写成文本、目标类型能读回时，可以定义基于流的转换；§11.7.3。 |
| 28 | printf、scanf 等接口需要调用者保证格式与参数类型匹配；§11.8。 |
| 29 | 只用 C++ 标准流且关注性能时，可在首次 I/O 前关闭 C stdio 同步，再测量效果；§11.8。 [CG: SL.io.10] |
| 30 | 文件和目录操作优先用 filesystem，减少直接调用平台专用接口；§11.9。 |

想把值转成文本后再还原，还要检查精度、locale 设置和输入是否全部读完；仅仅转换没报错还不够。
spanstream 与 zoned_time 的支持条件见对应小节。

完整补充示例：[实现文件](../examples/11_io_and_filesystem/11_10_checked_stream_conversion_and_formatting.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §11.10；原书第 154—156 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    // 本例只使用 C++ I/O，首次读写前关闭与 C stdio 的同步。
    std::ios_base::sync_with_stdio(false);
    std::istringstream input{"42"};
    int value = 0;

    // 先检查 >> 是否读成功；即使 value 已初始化为 0，也不能省掉检查。
    if (!(input >> value)) return 1;
    const auto output = std::format("checked value: {}", value);

    assert(value == 42 && output == "checked value: 42");

    std::cout << output << '\n';
}
```

实际输出：

```text
checked value: 42
```
