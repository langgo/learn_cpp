# 第 8 章 I/O 流（I/O Streams）

> 所见即所得。—— Brian W. Kernighan

依据《A Tour of C++》（2014）第 8 章。
原书采用 C++11。
来源：书中第 85—94 页，PDF 第 96—105 页。

下文保留原编号与全部建议；与原书不同的修正、后续标准补充分别说明。

本章完整代码均已使用 Clang 的 C++23 模式编译运行。
编译时启用 `-Wall -Wextra -Wpedantic -Wshadow -Werror -pthread`。
8.7 的文件隔离补充按 C++17 验证。

其他示例也已按最低标准 C++11 编译运行。

从 `a-tour-of-cpp-1st-edition/` 目录执行，任选对应文件：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/08_io_streams/08_01_stream_value_text_roundtrip.cpp -o /tmp/cpp-tour-08-01
/tmp/cpp-tour-08-01
```

## 8.1 简介（Introduction）

来源：书中第 85—86 页；PDF 第 96—97 页。

I/O 流库提供带缓冲的格式化与非格式化输入输出，处理文本和数值。
`ostream` 把有类型的值转换成字符序列；`istream` 把字符序列按目标类型转换成值。
流缓冲区（stream buffer）连接字符序列与具体输入输出介质。

| 方向 | 转换 | 常见目标或来源 |
|---|---|---|
| 输出 `ostream` | 字符、整数、用户类型等 → 字符序列 | 标准输出、文件、字符串 |
| 输入 `istream` | 字符序列 → 字符、整数、用户类型等 | 标准输入、文件、字符串 |

流操作具有类型安全性、类型敏感性和可扩展性。
操作符根据参数类型决定转换方式，不会因格式字符串写错而把参数解释成另一类型。
用户类型可定义对应的 `<<`、`>>`，无需修改标准库流类。

判断输入是否合法，仍须检查流状态；类型安全不保证任意输入都能成功。

图形界面交互通过其他库实现，不属于本书讨论的 ISO 标准库。
流还支持二进制 I/O、不同字符类型、locale 和更复杂的缓冲策略；原书不讨论这些细节。
本例验证字符与整数的往返，并展示宽字符流。

宽字符类型的宽度与编码因实现而异，不能假定它一定采用 Unicode 编码。

完整示例：[实现文件](../examples/08_io_streams/08_01_stream_value_text_roundtrip.cpp)。最低标准：C++11。

```cpp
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
```

实际输出：

```text
bytes: c 123
values: c, 123
wide stream roundtrip: true
```

## 8.2 输出（Output）

来源：书中第 86—87 页；PDF 第 97—98 页。

`<ostream>` 定义内置类型的输出接口；程序可以为用户类型扩展输出操作。
`std::cout` 是标准输出流，`std::cerr` 用于错误报告。
使用这些标准对象的程序需要包含 `<iostream>`。

输出操作符 `<<` 把右侧的值送入左侧流。

输出整数 `10` 会生成字符 `1`、`0`，不是写入整数对象的二进制内存表示。
直接输出 `10` 与输出值为 10 的 `int` 变量效果相同。
分别输出字符串、整数和换行，与把这些操作连成一个表达式，效果相同。

`<<` 返回同一个流的引用，使下一次插入可以接着执行。

单引号定义字符常量。
`char` 输出为字符，`int` 输出为数字。
原例先定义 `int b = 'b'`，再输出 `'a'`、b、`'c'`。

原书使用 ASCII 兼容编码，因此输出为 `a98c`。
字符 `'b'` 的执行编码值不是所有 C++ 实现都必须等于 98。
下面结果来自当前运行环境，断言只检查转换关系，不断言 ASCII 编码。

**原书片段与补全。** 原书的四种输出写法如下。依赖 `<iostream>`；`f`、`g` 都输出 10，`h(10)` 与 `h2(10)` 都输出同一行。完整示例再用流参数验证连写。

```cpp
void f() { std::cout << 10; }
void g() { int i{10}; std::cout << i; }
void h(int i)
{
    std::cout << "the value of i is ";
    std::cout << i;
    std::cout << '\n';
}
void h2(int i) { std::cout << "the value of i is " << i << '\n'; }
void k()
{
    int b = 'b';
    char c = 'c';
    std::cout << 'a' << b << c;
}
```

完整示例：[实现文件](../examples/08_io_streams/08_02_chained_output_and_character_encoding.cpp)。最低标准：C++11。

```cpp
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
```

实际输出：

```text
the value of i is 10
a98c
numeric output agrees with execution encoding: true
```

`a98c` 使用当前环境的 ASCII 兼容执行编码；编码值有实现差异。

## 8.3 输入（Input）

来源：书中第 87—89 页；PDF 第 98—100 页。

`<istream>` 提供输入接口。
`std::cin` 是标准输入流。`>>` 右侧的对象接收输入，其类型决定可接受的文本表示。
例如 `int` 读取整数，`double` 可读取 `12.34e5` 形式的浮点数。

输入操作返回流引用，也可连写为 `input >> integer >> real`。
只有提取成功后才使用结果，避免把读取失败当作有效输入。

默认格式化提取跳过开头空白，如空格、换行。数字提取在遇到不能继续构成该数字的字符时结束。
相应的数值格式也会处理符号、指数等，因此浮点提取并非只接受十进制数字字符。书中的输入 `1234`、`12.34e5` 可分处两行，也可用空格隔开。

用 `>>` 读取 `string` 时，默认读到下一个空白为止。
输入 `Eric Bloodaxe`，第一次只读到 `Eric`，因此输出 `Hello, Eric!`。
要保留名字中的空格，使用 `std::getline(input, name)`。

它消费换行分隔符，但不把换行存入字符串，下一次读取从下一行开始。
于是可得到 `Hello, Eric Bloodaxe!`。

`string` 按内容扩展，不必预先估算字符数组的最大长度。
原书用包含几兆字节分号的输入说明这一性质；本例使用 4096 个分号，只打印长度。
动态增长可以避免固定缓冲区越界，但内存并非无限，仍可能遇到分配失败或长度限制。

混用 `>>` 与 `getline()` 时，要处理 `>>` 遗留的换行。
示例用 `std::ws` 跳过空白后读姓名；这也会跳过行首空格和空白行。
如果需要保留这些内容，应只消费确定的行尾分隔符，不要直接使用 `ws`。

**原书片段与补全。** 原书直接读取 `cin`，姓名分别按单词和整行处理。依赖 `<iostream>`、`<string>`；完整示例以固定内存输入验证相同提取接口。

```cpp
void hello()
{
    std::cout << "Please enter your name\n";
    std::string str;
    std::cin >> str;
    if (std::cin) std::cout << "Hello, " << str << "!\n";
}
void hello_line()
{
    std::cout << "Please enter your name\n";
    std::string str;
    if (std::getline(std::cin, str))
        std::cout << "Hello, " << str << "!\n";
}
```

完整示例：[实现文件](../examples/08_io_streams/08_03_formatted_input_words_and_lines.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§8.3；原书第 87—89 页。
// 教学重点：输入：目标类型、词与行的边界、空白处理和字符串扩展。

#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // 使用确定输入展示与 cin 相同的格式化提取；默认跳过空格和换行。
    std::istringstream numbers{" 1234\n12.34e5\n"};
    int integer = 0;
    double real = 0;
    // 右侧对象类型分别要求整数和浮点表示；指数形式合法，失败时提前退出。
    if (!(numbers >> integer >> real)) return 1;
    // 整数可精确核对，浮点值则检查合理范围，避免把二进制浮点精确相等当作一般规律。
    assert(integer == 1234 && real > 1233999 && real < 1234001);
    // fixed 与精度 0 只控制显示，不把 real 的存储类型或数值改成整数。
    std::cout << integer << ' ' << std::fixed << std::setprecision(0) << real << '\n';

    std::istringstream words{"Eric Bloodaxe\n"};
    std::string name;
    // string 的 >> 读一个空白分隔词，所以带空格的姓名只能先得到 Eric。
    if (!(words >> name)) return 1;
    assert(name == "Eric");
    std::cout << "Hello, " << name << "!\n";
    std::istringstream lines{"Eric Bloodaxe\nnext\n"};
    // getline 保留行内空格，消费但不保存末尾换行；下一次读取从 next 行开始。
    if (!std::getline(lines, name)) return 1;
    assert(name == "Eric Bloodaxe");
    std::cout << "Hello, " << name << "!\n";
    std::string next;
    if (!std::getline(lines, next)) return 1;
    std::cout << "next line: " << next << '\n';

    // 在 >> 后读整行，先处理尚未消费的换行。
    std::istringstream mixed{"7\nEric Bloodaxe\n"};
    if (!(mixed >> integer)) return 1;
    // ws 跳过所有连续空白，不只一个换行；若需保留姓名前的空格，应另行处理确定的行尾。
    if (!std::getline(mixed >> std::ws, name)) return 1;
    std::cout << "mixed: " << integer << ", " << name << '\n';
    // string 自动扩展以容纳输入，不必预设字符数组上限；这不承诺内存无限。
    std::istringstream large{std::string(4096, ';')};
    std::string grown;
    if (!(large >> grown)) return 1;
    assert(grown.size() == 4096);
    std::cout << "string grew to: " << grown.size() << '\n';
}
```

实际输出：

```text
1234 1234000
Hello, Eric!
Hello, Eric Bloodaxe!
next line: next
mixed: 7, Eric Bloodaxe
string grew to: 4096
```

## 8.4 I/O 状态（I/O State）

来源：书中第 89—90 页；PDF 第 100—101 页。

每个流保留状态，可用来判断操作结果。典型写法是 `while (input >> value)`：提取操作返回流引用。循环条件检查流的 `failbit` 和 `badbit`；两者都未设置时，条件为真。
读取整数序列会在遇到非整数、输入终点或底层错误时停止。不能仅凭循环退出，就推断输入已正常到达文件末尾。

| 接口或状态 | 含义 |
|---|---|
| `good()` | 所有错误状态位均未设置 |
| `eof()` / `eofbit` | 操作观察到输入终点 |
| `fail()` / `failbit` | 格式提取失败等；`fail()` 也包括 `badbit` |
| `bad()` / `badbit` | 底层读写的严重错误 |
| 条件中的流 / `operator bool` | 等价于检查 `!fail()`，不等同于 `good()` |
| `clear()` | 默认清除状态位；不移除输入中尚未读取的字符 |
| `setstate(bits)` | 在已有状态上增加指定状态位 |

状态位可同时存在。
成功读到最后一个整数时，也可能已设置 `eofbit`；此时条件仍为真，而 `good()` 为假。
再次提取却读不到值时，通常同时设置 `eofbit`、`failbit`。

本例分别验证这两种情况。

流还管理格式状态与缓冲机制，格式设置见 8.6。
用户可以通过 `setstate()` 将自己识别出的格式错误反映到流中，并在可恢复时用 `clear()` 复位。

原书用 `{...}` 表示嵌套整数序列：整数读取失败后，先区分 EOF 与可恢复格式错误，再清除状态，尝试读取花括号。
遇到开括号时增加嵌套层级，闭括号结束当前层，其他字符则使输入失败。
示例补齐层级检查，并在不可恢复输入上立即退出。

恢复操作必须消费阻碍输入的字符；如果只反复调用 `clear()`，仍会在同一位置失败。
不要把 `badbit` 当作普通格式错误反复清除。

完整示例：[实现文件](../examples/08_io_streams/08_04_stream_state_and_input_recovery.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§8.4；原书第 89—90 页。
// 教学重点：流状态：检查成功、区分 EOF 和失败，并消费分隔符恢复读取。

#include <cassert>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// 接收通用 istream 引用，既适用于内存文本，也适用于文件；返回的 vector 独立拥有元素。
std::vector<int> read_ints(std::istream& input)
{
    std::vector<int> result;
    // 条件检查提取返回的流，不检查 value 的真假；失败的提取结果不会加入序列。
    for (int value = 0; input >> value;) result.push_back(value);
    return result;
}

int main()
{
    std::istringstream sequence{"1 2 3"};
    const auto values = read_ints(sequence);
    // 最后一项读取成功后循环还会再试一次，读不到值时 EOF 与 fail 状态同时出现。
    assert(values.size() == 3 && sequence.eof() && sequence.fail());
    std::cout << "integers: " << values.size() << ", stopped at EOF\n";

    std::istringstream nested{"1 { 2 } 3"};
    // depth 是当前嵌套层数，不允许未打开就关闭；count 只记录成功读取的整数。
    int depth = 0;
    int count = 0;
    for (;;) {
        int value = 0;
        if (nested >> value) {
            std::cout << "value " << value << " at depth " << depth << '\n';
            ++count;
            continue;
        }
        // 先排除底层严重错误，再将 EOF 当作输入结束；不能把所有失败都视为可恢复格式问题。
        if (nested.bad()) return 1;
        if (nested.eof()) break;
        // 清除格式失败，再消费阻碍整数读取的字符，避免重复失败。
        // clear 只复位状态，输入中的花括号仍在；随后必须读取它，才能继续尝试整数。
        nested.clear();
        char delimiter = '\0';
        if (!(nested >> delimiter)) return 1;
        // 用读出的分隔符调整层级；未知分隔符或无对应开括号的闭括号属于本格式错误。
        if (delimiter == '{') ++depth;
        else if (delimiter == '}' && depth > 0) --depth;
        else {
            // setstate 在已有状态上追加 failbit，让外层代码用统一的流状态观察格式失败。
            nested.setstate(std::ios_base::failbit);
            return 1;
        }
    }
    // 对本次成功路径同时核对整数个数和配对层级；本例没有实现任意嵌套语法的完整解析器。
    assert(count == 3 && depth == 0);
    if (count != 3 || depth != 0) return 1;
    std::cout << "balanced: true\n";

    std::istringstream final_value{"9"};
    int value = 0;
    // 这次提取成功读到最后的 9，同时可能设置 eofbit；只有 eofbit 时，流条件不会变为假。
    final_value >> value;
    assert(final_value.eof() && !final_value.fail());
    // operator bool 等价于 !fail()，good() 则要求所有状态位为零，因此本例二者不同。
    std::cout << std::boolalpha << "last read succeeded: "
              << static_cast<bool>(final_value) << ", good: "
              << final_value.good() << '\n';
}
```

实际输出：

```text
integers: 3, stopped at EOF
value 1 at depth 0
value 2 at depth 1
value 3 at depth 0
balanced: true
last read succeeded: true, good: false
```

## 8.5 用户类型的 I/O（I/O of User-Deﬁned Types）

来源：书中第 90—91 页；PDF 第 101—102 页。

对具有明确文本表示的用户类型，可以定义 `<<`、`>>`。`Entry` 表示电话簿条目，由姓名与号码组成，输出形式为 `{"name", number}`。
操作符采用非成员函数：第一个参数是流引用，返回值也是同一流的引用。输出对象通过 `const Entry&` 传入，输入对象通过 `Entry&` 传入。

无需修改 `istream` 或 `ostream`，流连写和状态检查会自动适用。

输出按确定格式生成字符。
输入则需要检查每个分隔符和数值提取结果。
原书先匹配 `{` 与 `"`，再读姓名，到下一引号结束，之后检查逗号、号码和 `}`。

默认构造的 `string` 为空，适合逐字符追加姓名。

`input >> character` 默认跳过空白，`input.get(character)` 不跳过。因此姓名外的空白可以忽略，姓名内部的空格得以保留。
原书给出了 John Marwood Cleese 与 Michael Edward Palin 两条记录。
即使花括号、逗号附近的空白不同，也能读取并生成同样的规范输出。

只有全部字段和分隔符正确时才赋值给目标条目。
失败时设置 `std::ios_base::failbit`，返回流，让调用方统一检查。
原书第 90 页设置状态的那一行印刷损坏，PDF 原页也不可编译。

本例使用正确的 `input.setstate(std::ios_base::failbit)`，
并增加闭引号检查及“失败不改变目标”的验证。

这是本章使用的最小格式，不支持姓名中的转义引号或反斜杠规则。这组输入输出操作仅对不含引号的姓名实现预期的往返转换。
示例用 `int` 保存号码，便于教学；真实电话号码可能有前导零、区号等，通常需要用字符串表示。更系统的字符模式识别可参考第 7 章正则表达式。

完整示例：[实现文件](../examples/08_io_streams/08_05_entry_stream_operators_and_validation.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§8.5；原书第 90—91 页。
// 教学重点：用户类型 I/O：操作符契约、分隔符解析及失败时保留目标值。

#include <cassert>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>

// 姓名按值拥有字符；int 号码沿用原书教学，实际电话号码常需保留前导零等文本信息。
struct Entry {
    std::string name;
    int number;
};

// 非成员操作符借用输出流和只读条目；返回流引用使多次 << 可连写，无需修改 ostream。
std::ostream& operator<<(std::ostream& output, const Entry& entry)
{
    // 输出固定分隔符构成文本表示；本格式未转义姓名中的引号，只适用不含引号的姓名。
    return output << "{\"" << entry.name << "\", " << entry.number << '}';
}

// 输入目标通过可修改引用传入，但解析先在局部对象中完成，避免部分失败改变已有条目。
std::istream& operator>>(std::istream& input, Entry& entry)
{
    char opening = '\0';
    char quote = '\0';
    // 短路条件依次检查读取成功与分隔符内容；格式化 char 提取默认忽略外部空白。
    if (input >> opening && opening == '{' && input >> quote && quote == '"') {
        // 默认空字符串逐步积累姓名；get 不跳过空白，姓名中的空格因此保留。
        std::string name;
        char character = '\0';
        // 显式记录终止引号，区分正常结束姓名与提前 EOF。
        bool closed = false;
        // get() 保留姓名中的空格；本格式不支持转义引号。
        while (input.get(character)) {
            if (character == '"') { closed = true; break; }
            name += character;
        }
        int number = 0;
        char comma = '\0';
        char ending = '\0';
        // 姓名闭合后才能读取逗号、整数和右花括号；所有检查成功才提交目标赋值。
        if (closed && input >> comma && comma == ',' &&
            input >> number >> ending && ending == '}') {
            // 提交成功结果并返回同一流；失败路径不会执行这次赋值，但已消费的输入并不会回滚。
            entry = {name, number};
            return input;
        }
    }
    // 把自定义格式失败反映为 failbit，保留已有 EOF 或 bad 状态；返回值仍允许调用方统一检查。
    input.setstate(std::ios_base::failbit);
    return input;
}

int main()
{
    std::istringstream input{R"({ "John Marwood Cleese" , 123456 }
{"Michael Edward Palin",987654})"};
    int count = 0;
    // 用自定义 >> 作为条件，成功后再调用自定义 <<，验证格式变化不损失姓名中的空格。
    for (Entry entry{}; input >> entry;) {
        std::cout << entry << '\n';
        ++count;
    }
    assert(count == 2 && input.eof());
    if (count != 2 || !input.eof()) return 1;
    Entry unchanged{"keep", 7};
    // 用错误闭合符触发失败，断言同时检查失败状态和目标保留原值。
    std::istringstream invalid{R"({"broken",42])"};
    invalid >> unchanged;
    assert(invalid.fail() && unchanged.name == "keep" && unchanged.number == 7);
    std::cout << "invalid format: failbit, destination unchanged\n";
}
```

实际输出：

```text
{"John Marwood Cleese", 123456}
{"Michael Edward Palin", 987654}
invalid format: failbit, destination unchanged
```

## 8.6 格式控制（Formatting）

来源：书中第 91—92 页；PDF 第 102—103 页。

操纵器（manipulator）控制输入输出格式。
无参数操纵器定义在 `<ios>`、`<istream>`、`<ostream>` 等头中。
带参数的操纵器需要 `<iomanip>`。

整数默认按十进制输出，`hex`、`oct` 分别改成十六进制和八进制，`dec` 可恢复十进制。
1234 的三种输出是 `1234,4d2,2322`。

| 浮点操纵器 | 格式 | 精度的作用 |
|---|---|---|
| `defaultfloat` | 根据值和精度选择一般十进制形式 | 有效数字数量 |
| `scientific` | 小数点前一位，带十进制指数 | 小数点后位数 |
| `fixed` | 整数部分加小数部分，不使用指数 | 小数点后位数 |
| `hexfloat` | 十六进制尾数与二进制指数，C++11 | 不按 `precision()` 限制十六进制位数 |

`precision()` 设置精度，`setprecision()` 提供连写接口。
一般形式不一定补足指定的有效位数；`fixed`、`scientific` 则会按精度补足小数位。
输出会舍入，不是简单截断，精度设置不改变整数输出。

原例把 1234.56789 的一般精度设为 8，得到 1234.5679。
设为 4，得到 1235；整数 123456 保持原样。

精度和多数格式操纵器会持续影响后续输出，直到再次修改。本例用独立字符串流隔离演示，并用 `defaultfloat` 恢复一般浮点形式。
`setw()` 设置下一次相应格式化操作的最小字段宽度，通常在一次输出后复位。因此，不能认为所有操纵器都会持续生效。

原书打印指数 `e+002`、十六进制 `0x1.edd2f2p+6`。
下面保留实际执行结果；指数位数、浮点表示和十六进制输出位数可能随实现变化。
不能仅凭这类输出差异，就认定计算值有误。

完整示例：[实现文件](../examples/08_io_streams/08_06_numeric_formats_and_sticky_precision.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§8.6；原书第 91—92 页。
// 教学重点：格式控制：数值基数、浮点精度、持久状态和一次性字段宽度。

#include <cassert>
#include <iomanip>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // 把整数格式变化放在独立流中，避免 hex、oct 的持久状态影响后面的 cout。
    std::ostringstream integers;
    // 默认十进制，hex 和 oct 改变后续整数的基数；输出文本变化，整数值保持不变。
    integers << 1234 << ',' << std::hex << 1234 << ',' << std::oct << 1234;
    assert(integers.str() == "1234,4d2,2322");
    std::cout << integers.str() << '\n';
    // 数值可在编译期初始化，格式化仍发生在运行时；十六进制尾数和指数位数可能因实现而异。
    constexpr double value = 123.456;
    // 依次比较一般、科学、十六进制与固定浮点形式；defaultfloat 显式恢复一般形式。
    // scientific 和 fixed 的精度指小数位数，一般形式指有效数字，hexfloat 不按该精度截短。
    std::cout << value << "; " << std::scientific << value << "; "
              << std::hexfloat << value << "; " << std::fixed << value << "; "
              << std::defaultfloat << value << '\n';
    // precision 持续作用于后续浮点输出，按精度舍入；这项设置不改变整数 123456 的输出。
    std::cout.precision(8);
    std::cout << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    // 减少有效数字会让 1234.56789 显示为 1235；这不是把原浮点对象重新赋值。
    std::cout.precision(4);
    std::cout << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::ostringstream fixed;
    // 独立流中用 setprecision(2) 指定两位小数，后面的 2.5 仍补为 2.50。
    fixed << std::fixed << std::setprecision(2) << 1.25 << ' ' << 2.5;
    assert(fixed.str() == "1.25 2.50");
    std::cout << "sticky fixed: " << fixed.str() << '\n';
    // setw 是下一字段的最小宽度，常在一次格式化后复位；第二个 42 不沿用五列宽度。
    std::cout << std::setw(5) << 42 << '|' << 42 << '\n';
}
```

实际输出：

```text
1234,4d2,2322
123.456; 1.234560e+02; 0x1.edd2f1a9fbe77p+6; 123.456000; 123.456
1234.5679 1234.5679 123456
1235 1235 123456
sticky fixed: 1.25 2.50
   42|42
```

十六进制尾数和指数位数为当前实现的实测输出，其他实现可能不同。

## 8.7 文件流（File Streams）

来源：书中第 92—92 页；PDF 第 103—103 页。

`<fstream>` 提供文件流，使用方式与标准输入输出流一致。

| 类型 | 用途 |
|---|---|
| `ifstream` | 从文件读取，作为 `istream` 使用 |
| `ofstream` | 向文件写入，作为 `ostream` 使用 |
| `fstream` | 读取和写入文件，分别作为输入流、输出流使用 |

通常在构造时给出文件名，或者先构造再调用 `open()`。
打开后应检查状态；失败时明确报告读写错误，并停止使用该文件流。
可以用 `is_open()` 检查是否确实关联文件，用流状态检查上次操作是否失败。

读写结束后还须检查写入、关闭等操作是否成功，不能只检查初次打开。

原书第 92 页的输入例只默认构造了 `fstream ifs`，没有打开错误消息中提到的 `source` 文件。
PDF 原页也缺少打开动作。
默认构造成功不表示已关联文件。示例更正为实际使用路径构造流，并检查 `is_open()`。

文件流管理缓冲区与文件资源，离开作用域时关闭文件。
它们不能复制；不要用拷贝文件流的方式分享读取位置和状态。
更细致的打开模式、文件定位等超出原书范围。

示例仅用 `ios::in | ios::out` 表达 `fstream` 的双向用途。

**C++17 补充。** 文件 I/O 本身在 C++11 中可用。
本例用 `std::filesystem` 创建唯一临时目录，避免同名文件冲突。

实际目录前缀为 `cpp_tour_08_07_`。
文件名也带本节编号；删除成功后输出结果。
负责目录所有权的对象禁止复制和移动，析构时尽力清理目录。

目录创建成功后，该对象通过不抛异常的 `path::swap()` 接管目录。
清理失败可能使目录残留；析构函数捕获异常，避免异常向外传播。
因此此例最低标准为 C++17，其余本章示例为 C++11。

随机值只用于隔离路径，不出现在输出中，也不用于概率分布断言。

**原书片段与补全。** 保留原书 `target`、`source` 文件的任务。以下给输入流补上原页遗漏的打开动作，依赖 `<fstream>`、`<stdexcept>`。固定名称只用于说明接口，完整程序使用隔离路径。

```cpp
void open_files()
{
    std::ofstream ofs("target");
    if (!ofs) throw std::runtime_error{"couldn't open 'target' for writing"};
    // 原页只有 fstream ifs；这里补文件名和读模式。
    std::fstream ifs("source", std::ios::in);
    if (!ifs.is_open() || !ifs)
        throw std::runtime_error{"couldn't open 'source' for reading"};
}
```

完整示例：[实现文件](../examples/08_io_streams/08_07_cpp17_file_streams_and_temporary_cleanup.cpp)。最低标准：C++17（使用 filesystem 隔离临时文件）。

```cpp
// 对应《A Tour of C++》§8.7；原书第 92 页。
// 教学重点：文件流：打开、读写、关闭与文件生命周期；临时目录隔离为 C++17 补充。

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <system_error>
#include <type_traits>

// 本例为原书文件流主题补充 C++17 写法：RAII 对象清理本次创建的目录，文件流管理各自的文件句柄。
// 路径值可以复制；拥有者禁止复制，避免重复清理。
class TemporaryDirectory {
public:
    TemporaryDirectory()
    {
        // 随机后缀只用于路径隔离，不打印或断言固定随机序列。
        std::random_device random;
        for (int attempt = 0; attempt < 100; ++attempt) {
            auto candidate = std::filesystem::temp_directory_path() /
                ("cpp_tour_08_07_" + std::to_string(random()) + "_" +
                 std::to_string(attempt));
            // 直接尝试创建目录，以返回值判断本次是否创建成功，避免先检查存在再创建的竞争窗口。
            if (std::filesystem::create_directory(candidate)) {
                // swap 不抛异常，创建成功后立即接管清理责任。
                path_.swap(candidate);
                return;
            }
        }
        // 有限次数仍无法取得目录时报告失败；不把别的示例目录当作自己的可清理资源。
        throw std::runtime_error{"cannot create unique temporary directory"};
    }
    // 析构时尽力清理；error_code 重载仍可能因分配等原因抛出异常。
    ~TemporaryDirectory() noexcept
    {
        try {
            std::error_code ignored;
            std::filesystem::remove_all(path_, ignored);
        } catch (...) {
            // 析构不传播清理异常；失败时目录可能残留。
        }
    }
    // 目录只由本对象清理；本例不提供复制或转移所有权。
    TemporaryDirectory(const TemporaryDirectory&) = delete;
    TemporaryDirectory& operator=(const TemporaryDirectory&) = delete;
    TemporaryDirectory(TemporaryDirectory&&) = delete;
    TemporaryDirectory& operator=(TemporaryDirectory&&) = delete;
    // 返回的只读引用借用成员路径；调用方不得在对象销毁后继续通过该引用访问路径。
    const std::filesystem::path& path() const { return path_; }
private:
    std::filesystem::path path_;
};

int main()
{
    // C++17 补充：唯一目录隔离本节文件，离开作用域自动清理。
    static_assert(!std::is_copy_constructible_v<TemporaryDirectory>);
    static_assert(!std::is_move_constructible_v<TemporaryDirectory>);
    static_assert(std::is_nothrow_destructible_v<TemporaryDirectory>);
    TemporaryDirectory temporary;
    const auto file = temporary.path() / "entry_08_07.txt";
    {
        // 给出路径才真正打开文件；is_open 检查关联，流条件检查错误状态，两者含义不同。
        std::ofstream output{file};
        if (!output.is_open() || !output) return 1;
        output << "John 123456\n";
        // 显式关闭会提交缓冲输出；再检查状态，才能发现写入或关闭阶段的错误。
        output.close();
        if (!output) return 1;
    }
    {
        // 上一作用域已经关闭输出文件，现在用同样的格式化提取接口从文件读回值。
        std::ifstream input{file};
        if (!input.is_open() || !input) return 1;
        std::string name;
        int number = 0;
        if (!(input >> name >> number)) return 1;
        assert(name == "John" && number == 123456);
        std::cout << name << ' ' << number << '\n';
    }
    {
        // 明确指定输入与输出模式；读写流也能用 getline，作用域结束时自动关闭文件句柄。
        std::fstream both{file, std::ios::in | std::ios::out};
        if (!both.is_open() || !both) return 1;
        std::string line;
        if (!std::getline(both, line)) return 1;
        assert(line == "John 123456");
        std::cout << "fstream read: " << line << '\n';
    }
    // 默认构造尚未关联文件，即使状态尚好也不能据此判断已打开；原书这里缺少打开动作。
    std::ifstream unopened;
    assert(!unopened.is_open());
    std::cout << "default constructed stream attached: false\n";
    // 所有文件流已离开作用域后再删除文件；文件删除结果显式检查，目录随后由 temporary 析构清理。
    if (!std::filesystem::remove(file)) return 1;
    assert(!std::filesystem::exists(file));
    std::cout << "temporary file removed: true\n";
}
```

实际输出：

```text
John 123456
fstream read: John 123456
default constructed stream attached: false
temporary file removed: true
```

## 8.8 字符串流（String Streams）

来源：书中第 92—93 页；PDF 第 103—104 页。

`<sstream>` 为内存中的字符串提供流接口。
字符串流与文件流、标准流使用相同的格式控制、用户类型操作符和状态检查方式。

| 类型 | 用途 |
|---|---|
| `istringstream` | 从已有字符串中提取值 |
| `ostringstream` | 将格式化输出保存到字符串 |
| `stringstream` | 同时支持内存中的输入与输出 |

`ostringstream::str()` 返回当前内容的字符串副本。
原书在这一句将对象名写成 `istringstream`。
PDF 第 93 页也采用这一写法；本节依据紧邻的输出例说明 `ostringstream`。

输入字符串流也有 `str()`，用于取得缓冲区内容，不用于生成格式化输出。

常见用途是先用输出字符串流集中格式化文本，再交给 GUI。
从 GUI 得到字符串后，则可用输入字符串流解析其中的值。
示例输出 `{temperature,1.234568e+02}`，指数位数为当前实现的实际结果。

原书定义 `to<Target, Source>()`：将源值插入 `stringstream`，再提取为目标值。
最后跳过尾部空白并确认没有多余输入。
失败时抛出 `runtime_error`。

源类型须有可用的 `<<`，目标类型须有可用的 `>>`，且两者的文本格式相容。
这并不表示任意两种类型都能无损转换。

| 调用 | 模板实参来源 |
|---|---|
| `to<std::string, double>(1.2)` | 显式写出 Target 与 Source |
| `to<std::string>(1.2)` | Target 显式指定，Source 推导为 double |
| `to<>(1.2)` | Target 使用默认 string，Source 由实参推导 |
| `to(1.2)` | 同上；模板实参可推导或有默认值时可省略 `<>` |

本例初始化目标值，并将 EOF 检查与跳过尾部空白分开处理。这样可避免成功提取已到末尾后再次提取，造成额外的失败状态。
`42   ` 可以转换成整数，`42x` 因多余字符而被拒绝。字符串目标的 `>>` 默认只读一个单词，所以这个泛型转换也会拒绝 `Eric Bloodaxe`。

需要完整字符串时直接传递字符串，或采用专门的整行处理。
浮点数转文本还受默认精度和 locale 影响，不能由本例推导出无损往返保证。

这一组合展示了模板默认实参、类型推导与标准库流接口如何共同提供泛型操作。

**原书片段与补全。** 原书的 `to` 按值接收 `Source`，最后通过 `ws` 与 EOF 检查完整输入。下列独立命名空间避免与完整示例的补充实现重名；依赖 `<sstream>`、`<string>`、`<stdexcept>`。

```cpp
namespace book {
template<typename Target = std::string, typename Source = std::string>
Target to(Source arg)
{
    std::stringstream interpreter;
    Target result;
    if (!(interpreter << arg) || !(interpreter >> result)
        || !(interpreter >> std::ws).eof())
        throw std::runtime_error{"to<>() failed"};
    return result;
}
}
```

完整示例：[实现文件](../examples/08_io_streams/08_08_stringstream_conversion_and_trailing_input.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§8.8；原书第 92—93 页。
// 教学重点：字符串流：泛型文本转换、模板实参推导和完整输入检查。

#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// 源类型须支持流插入，目标类型须支持流提取，模板才可实例化；文本表示还须相容，转换才可能成功。
template<typename Target = std::string, typename Source = std::string>
// 参数只借用源对象，返回的目标值拥有自己的结果；转换并非按内存布局重新解释对象。
Target to(const Source& argument)
{
    // 同一字符串流有输入与输出位置，先格式化写入，再从起点按目标类型提取。
    std::stringstream interpreter;
    // 目标须可默认初始化，只有提取成功才返回；数值转换还受默认精度和 locale 影响。
    Target result{};
    // 短路判断让写入失败后不继续解析，提取失败统一转为运行时异常。
    if (!(interpreter << argument) || !(interpreter >> result))
        throw std::runtime_error{"to<>() failed"};
    // 提取可能已成功并置 eofbit；只在尚未到末尾时跳过尾部空白。
    if (!interpreter.eof()) interpreter >> std::ws;
    // 跳过尾部空白后还须确认 EOF，否则 42x 之类输入虽可先读出整数，仍应判为整体转换失败。
    if (interpreter.bad() || !interpreter.eof())
        throw std::runtime_error{"to<>() failed"};
    return result;
}

int main()
{
    std::ostringstream output;
    // 输出流先在内存中格式化，可把 str() 得到的独立文本交给 GUI 等调用方。
    output << "{temperature," << std::scientific << 123.4567890 << '}';
    std::cout << output.str() << '\n';
    // 四种调用展示显式实参、Source 推导和默认 Target；无需显式指定每个模板参数。
    const auto first = to<std::string, double>(1.2);
    const auto second = to<std::string>(1.2);
    const auto third = to<>(1.2);
    const auto fourth = to(1.2);
    assert(first == "1.2" && first == second && second == third && third == fourth);
    std::cout << first << ' ' << second << ' ' << third << ' ' << fourth << '\n';
    // 允许尾部空白，却不允许额外非空白内容，转换范围在函数内被完整检查。
    const int number = to<int>(std::string{"42   "});
    assert(number == 42);
    std::cout << "parsed with trailing spaces: " << number << '\n';
    try {
        // 把带多余字符的文本作为失败路径；成功提取前缀不等于成功转换完整输入。
        static_cast<void>(to<int>(std::string{"42x"}));
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "42x: rejected\n";
    }
    try {
        // 目标 string 的 >> 仍只读一个词，后面的 Bloodaxe 未消费，因此拒绝这个多词转换。
        static_cast<void>(to<std::string>(std::string{"Eric Bloodaxe"}));
        return 1;
    } catch (const std::runtime_error&) {
        std::cout << "multiword string: rejected by token conversion\n";
    }
}
```

实际输出：

```text
{temperature,1.234568e+02}
1.2 1.2 1.2 1.2
parsed with trailing spaces: 42
42x: rejected
multiword string: rejected by token conversion
```

## 8.9 建议（Advice）

来源：书中第 93—94 页；PDF 第 104—105 页。

以下逐条保留原书 23 条建议，引用中的小节号沿用原书。

1. 本章内容大致对应 [Stroustrup,2013] 第 38 章，该书讲解更详细。
2. I/O 流具有类型安全、类型敏感和可扩展性；§8.1。
3. 用户类型的值若能用有意义的文本表示，可定义 `<<`、`>>`；§8.1、§8.2、§8.3。
4. 普通输出用 `cout`，错误报告用 `cerr`；§8.1。
5. 标准库有普通字符流与宽字符流，也可为符合接口要求的其他字符类型定义流；§8.1。
6. 流支持二进制 I/O；§8.1。
7. 标准 I/O、文件和字符串都有对应流类型；§8.2、§8.3、§8.7、§8.8。
8. 连写 `<<` 可以缩短输出代码；§8.2。
9. 连写 `>>` 可以缩短输入代码；§8.3。
10. 输入到 `string` 不会溢出固定字符数组；§8.3。存储仍受资源限制。
11. `>>` 默认跳过前导空白；§8.3。
12. 通过 `fail` 状态处理可能恢复的 I/O 错误；§8.4。恢复时还要处理相应输入。
13. 可以为自己的类型定义 `<<`、`>>`；§8.5。
14. 添加这些操作符无需修改 `istream` 或 `ostream`；§8.5。
15. 使用操纵器控制格式；§8.6。
16. `precision()` 设置影响后续浮点输出；§8.6。
17. `scientific` 等浮点格式设置影响后续浮点输出；§8.6。
18. 使用标准基本格式操纵器时包含 `<ios>`；§8.6。输入输出专用操纵器还按接口包含相应头文件。
19. 使用带参数的标准操纵器时包含 `<iomanip>`；§8.6。
20. 不要尝试复制文件流。
21. 使用文件流前，确认已关联文件；§8.7。
22. 用字符串流完成内存中的格式化；§8.8。
23. 若两个类型的字符串表示相容，可以通过该表示定义转换；§8.8。转换可能失败或损失精度。

示例将整数、浮点值从内存中读出，再集中格式化为文本。
它检查输入结果，验证精度设置持续影响后续输出，错误路径使用 `cerr`。

完整示例：[实现文件](../examples/08_io_streams/08_09_checked_input_and_message_formatting.cpp)。最低标准：C++11。

```cpp
// 对应《A Tour of C++》§8.9；原书第 93—94 页。
// 教学重点：应用本章建议：检查流输入、错误报告与局部格式化输出。

#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // 内存流采用与标准输入、文件流相同的提取和格式控制。
    std::istringstream input{" 1234 2.5"};
    // 目标类型决定读入的格式，默认跳过开头空白；连写可保持同一输入源。
    int number = 0;
    double price = 0;
    // 必须检查读入结果，失败时用 cerr 报错并退出，普通结果才交给 cout。
    if (!(input >> number >> price)) {
        std::cerr << "invalid input\n";
        return 1;
    }
    // 检查成功读取的值；浮点验证采用区间，不把十进制书写当作二进制精确表示的普遍保证。
    assert(number == 1234 && price > 2.49 && price < 2.51);
    // 把显示格式集中在局部字符串流中，不改变 cout 的全局格式状态。
    std::ostringstream message;
    // 整数使用默认十进制，浮点用 fixed 和两位小数；操作符按不同类型选择表示。
    message << "number=" << number << ", price="
            << std::fixed << std::setprecision(2) << price;
    assert(message.str() == "number=1234, price=2.50");
    // str() 返回当前文本的副本，适合把组装完成的消息交给其他接口。
    std::cout << message.str() << '\n';
    // 格式和精度是持久状态，追加的 1.25 继续使用 fixed 的两位小数。
    message << ", next=" << 1.25;
    assert(message.str() == "number=1234, price=2.50, next=1.25");
    std::cout << message.str() << '\n';
}
```

实际输出：

```text
number=1234, price=2.50
number=1234, price=2.50, next=1.25
```

