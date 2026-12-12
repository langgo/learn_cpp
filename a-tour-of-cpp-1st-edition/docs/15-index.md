# 完整索引与出版介绍（Index）

来源：《A Tour of C++》，Bjarne Stroustrup，Addison-Wesley。
2013 年首次印刷，版权年份为 2014。
索引位于原书 171–181 页，对应本地 PDF 第 182–192 页。
末尾还收录了 PDF 第 193 页出版介绍的译文；该页没有印刷页码。

> 知识有两种：我们自己了解某个主题，或知道去哪里找到有关它的信息。
> ——塞缪尔·约翰逊（Samuel Johnson）

本表保留完整索引，包含 581 个主词条和 462 个子词条，共 1,043 项。

词条按原书的符号组和字母组排列；原书没有 Q、Y、Z 组。
`父词条` › `子词条` 表示原索引的缩进关系。
同名但含义或字体不同的原词条分别保留，例如内建数组与 `std::array`。

“原书页码”列保留原索引的引用数字，范围以 `–` 表示。
`—` 表示原索引该项没有独立页码，页码见其子项。

“笔记章节”列是本项目的阅读链接，与原书页码分别列示。
正文和索引在 PDF 中的页序为原书页码加 11；前言使用罗马数字页码。

已修复文本提取造成的词内空格和连字问题，例如将 `str ing` 还原为 `string`。
印刷错误保留在英文词条中，具体说明见表后的“原书索引说明”。

## 符号与数字（Token）

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `!=, not-equal operator` | 不等运算符（`!=`） | 6 | [第 1 章](01-the-basics.md) |
| `", string literal` | 字符串字面量 | 3 | [第 1 章](01-the-basics.md) |
| `$, regex` | 结束位置标记（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `%` | 取模／求余 | — | [第 1 章](01-the-basics.md) |
| `%` › `modulus operator` | 取模／求余 › 取模运算符 | 6 | [第 1 章](01-the-basics.md) |
| `%` › `remainder operator` | 取模／求余 › 求余运算符 | 6 | [第 1 章](01-the-basics.md) |
| `%=, operator` | 求余赋值 | 7 | [第 1 章](01-the-basics.md) |
| `&` | 取地址／左值引用 | — | [第 1 章](01-the-basics.md) |
| `&` › `address-of operator` | 取地址／左值引用 › 取地址运算符 | 10 | [第 1 章](01-the-basics.md) |
| `&` › `reference to` | 取地址／左值引用 › 引用声明 | 10 | [第 1 章](01-the-basics.md) |
| `&&, rvalue reference` | 右值引用（&&） | 51 | [第 4 章](04-classes.md) |
| `(, regex` | 分组起始符（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `(), call operator` | 调用运算符（`()`） | 64 | [第 5 章](05-templates.md) |
| `(? pattern` | 扩展分组模式 | 82 | [第 7 章](07-strings-and-regular-expressions.md) |
| `), regex` | 分组结束符（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `∗` | 星号：乘法、解引用或重复 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `∗` › `contents-of operator` | 星号：乘法、解引用或重复 › 解引用运算符 | 10 | [第 1 章](01-the-basics.md) |
| `∗` › `multiply operator` | 星号：乘法、解引用或重复 › 乘法运算符 | 6 | [第 1 章](01-the-basics.md) |
| `∗` › `pointer to` | 星号：乘法、解引用或重复 › 指针声明 | 9 | [第 1 章](01-the-basics.md) |
| `∗` › `regex` | 星号：乘法、解引用或重复 › 正则表达式 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `∗=, scaling operator` | 乘法赋值 | 7 | [第 1 章](01-the-basics.md) |
| `∗? lazy` | 非贪婪的零次或多次重复 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `+` | 加号：加法或重复 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `+` › `plus operator` | 加号：加法或重复 › 加法运算符 | 6 | [第 1 章](01-the-basics.md) |
| `+` › `regex` | 加号：加法或重复 › 正则表达式 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `+` › `string concatenation` | 加号：加法或重复 › 字符串拼接 | 75 | [第 7 章](07-strings-and-regular-expressions.md) |
| `++, increment operator` | 递增运算符（`++`） | 7 | [第 1 章](01-the-basics.md) |
| `+=` | 加法／追加赋值 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `+=` › `operator` | 加法／追加赋值 › 运算符 | 7 | [第 1 章](01-the-basics.md) |
| `+=` › `string append` | 加法／追加赋值 › 字符串追加 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `+? lazy` | 非贪婪的一次或多次重复 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `-, minus operator` | 减法运算符（`-`） | 6 | [第 1 章](01-the-basics.md) |
| `--, decrement operator` | 递减运算符（`--`） | 7 | [第 1 章](01-the-basics.md) |
| `., regex` | 非行终止字符标记（默认正则语法） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `/, divide operator` | 除法运算符（`/`） | 6 | [第 1 章](01-the-basics.md) |
| `// comment` | // 行注释 | 2 | [第 1 章](01-the-basics.md) |
| `/=, scaling operator` | 除法赋值 | 7 | [第 1 章](01-the-basics.md) |
| `: public` | 公有继承声明 | 40 | [第 4 章](04-classes.md) |
| `<<, output operator` | 输出运算符（`<<`） | 2 | [第 1 章](01-the-basics.md) |
| `<=, less-than-or-equal operator` | 小于等于运算符（`<=`） | 6 | [第 1 章](01-the-basics.md) |
| `<, less-than operator` | 小于运算符（`<`） | 6 | [第 1 章](01-the-basics.md) |
| `=` | 赋值／初始化 | — | [第 1 章](01-the-basics.md)、[第 4 章](04-classes.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `=` › `0` | 赋值／初始化 › 零 | 39 | [第 4 章](04-classes.md) |
| `=` › `and ==` | 赋值／初始化 › 与相等比较的关系 | 6 | [第 1 章](01-the-basics.md) |
| `=` › `auto` | 赋值／初始化 › 自动推导类型 | 7 | [第 1 章](01-the-basics.md) |
| `=` › `initializer` | 赋值／初始化 › 初始化器 | 6 | [第 1 章](01-the-basics.md) |
| `=` › `string assignment` | 赋值／初始化 › 字符串赋值 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `==` | 相等比较 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `==` › `= and` | 相等比较 › 与赋值／初始化的关系 | 6 | [第 1 章](01-the-basics.md) |
| `==` › `equal operator` | 相等比较 › 相等运算符 | 6 | [第 1 章](01-the-basics.md) |
| `==` › `string` | 相等比较 › 字符串 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `>, greater-than operator` | 大于运算符（`>`） | 6 | [第 1 章](01-the-basics.md) |
| `>=, greater-than-or-equal operator` | 大于等于运算符（`>=`） | 6 | [第 1 章](01-the-basics.md) |
| `>> template arguments` | 嵌套模板实参的右尖括号 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `?, regex` | 可选标记（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `?? lazy` | 非贪婪的可选匹配 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `[, regex` | 字符集合起始符（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `[]` | 下标／数组声明 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-strings-and-regular-expressions.md)、[第 11 章](11-utilities.md) |
| `[]` › `array` | 方括号 › std::array 的下标访问 | 122 | [第 11 章](11-utilities.md) |
| `[]` › `array of` | 方括号 › 内建数组声明 | 9 | [第 1 章](01-the-basics.md) |
| `[]` › `string` | 方括号 › std::string 的下标访问 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\, backslash` | 反斜杠 | 3 | [第 1 章](01-the-basics.md) |
| `], regex` | 字符集合结束符（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `ˆ, regex` | 起始位置标记（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `_1, placeholders` | 第一个参数占位符 | 126 | [第 11 章](11-utilities.md) |
| `_2, placeholders` | 第二个参数占位符 | 126 | [第 11 章](11-utilities.md) |
| `{, regex` | 重复次数起始符（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `{}` | 语句分组／列表初始化 | — | [第 1 章](01-the-basics.md) |
| `{}` › `grouping` | 语句分组／列表初始化 › 分组 | 2 | [第 1 章](01-the-basics.md) |
| `{}` › `initializer` | 语句分组／列表初始化 › 初始化器 | 6 | [第 1 章](01-the-basics.md) |
| `{}? lazy` | 非贪婪的指定次数重复 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\|, regex` | 选择标记（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `}, regex` | 重复次数结束符（正则表达式） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `˜, destructor` | 析构函数标记 | 37 | [第 4 章](04-classes.md) |
| `0` | 零 | — | [第 1 章](01-the-basics.md)、[第 4 章](04-classes.md) |
| `0` › `=` | 零 › 赋值／初始化 | 39 | [第 4 章](04-classes.md) |
| `0` › `nullptr NULL` | 零 › nullptr 与 NULL | 12 | [第 1 章](01-the-basics.md) |
| `0x hexadecimal literal` | 0x 十六进制字面量 | 161 | [第 14 章](14-history-and-compatibility.md) |

## A

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `abs()` | 绝对值 | 134 | [第 12 章](12-numerics.md) |
| `abstract` | 抽象 | — | [第 4 章](04-classes.md) |
| `abstract` › `class` | 抽象 › 类 | 40 | [第 4 章](04-classes.md) |
| `abstract` › `type` | 抽象 › 类型 | 39 | [第 4 章](04-classes.md) |
| `accumulate()` | 累加 | 135 | [第 12 章](12-numerics.md) |
| `acquisition RAII, resource` | 资源获取即初始化（RAII） | 118 | [第 11 章](11-utilities.md) |
| `adaptor, function` | 函数适配器 | 125 | [第 11 章](11-utilities.md) |
| `address-of operator &` | 取地址运算符（&） | 10 | [第 1 章](01-the-basics.md) |
| `adjacent_difference()` | 相邻差分 | 135 | [第 12 章](12-numerics.md) |
| `aims, C++11` | C++11 的目标 | 158 | [第 14 章](14-history-and-compatibility.md) |
| `algorithm` | 算法 | 107 | [第 10 章](10-algorithms.md) |
| `algorithm` › `container` | 算法 › 容器 | 108, 115 | [第 10 章](10-algorithms.md) |
| `algorithm` › `numerical` | 算法 › 数值 | 135 | [第 12 章](12-numerics.md) |
| `algorithm` › `standard library` | 算法 › 标准库 | 114 | [第 10 章](10-algorithms.md) |
| `<algorithm>` | 算法头文件 | 73, 114 | [第 6 章](06-library-overview.md)、[第 10 章](10-algorithms.md) |
| `alias, using` | using 类型别名 | 67 | [第 5 章](05-templates.md) |
| `alignas` | 对齐说明 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `alignof` | 查询对齐要求 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `allocation` | 分配 | 37 | [第 4 章](04-classes.md) |
| `almost container` | 类似容器的类型 | 121 | [第 11 章](11-utilities.md) |
| `alnum, regex` | 字母或数字字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `alpha, regex` | 字母字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `[[:alpha:]] letter` | 字母字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `ANSI C++` | ANSI C++ 标准 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `append +=, string` | 字符串追加（+=） | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `argument` | 实参 | — | [第 4 章](04-classes.md)、[第 5 章](05-templates.md) |
| `argument` › `passing, function` | 实参 › 函数实参传递 | 52 | [第 4 章](04-classes.md) |
| `argument` › `type` | 实参 › 类型 | 61 | [第 5 章](05-templates.md) |
| `argument` › `value` | 实参 › 值 | 61 | [第 5 章](05-templates.md) |
| `arithmetic` | 算术 | — | [第 1 章](01-the-basics.md)、[第 12 章](12-numerics.md) |
| `arithmetic` › `conversions, usual` | 算术 › 通常算术转换 | 6 | [第 1 章](01-the-basics.md) |
| `arithmetic` › `operator` | 算术 › 运算符 | 6 | [第 1 章](01-the-basics.md) |
| `arithmetic` › `vector` | 算术 › 向量算术 | 138 | [第 12 章](12-numerics.md) |
| `ARM` | 《C++ 注释参考手册》 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `array` | 内建数组 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-utilities.md) |
| `array` › `array vs.` | 内建数组 › 与 std::array 的比较 | 123 | [第 11 章](11-utilities.md) |
| `array` › `of []` | 内建数组 › 以 [] 声明的数组 | 9 | [第 1 章](01-the-basics.md) |
| `array` | 标准定长数组容器（std::array） | 122 | [第 11 章](11-utilities.md) |
| `array` › `[]` | 标准定长数组容器（std::array） › 下标访问 | 122 | [第 11 章](11-utilities.md) |
| `array` › `data()` | 标准定长数组容器（std::array） › 底层数据指针 | 122 | [第 11 章](11-utilities.md) |
| `array` › `initialize` | 标准定长数组容器（std::array） › 初始化 | 122 | [第 11 章](11-utilities.md) |
| `array` › `size()` | 标准定长数组容器（std::array） › 元素数量 | 122 | [第 11 章](11-utilities.md) |
| `array` › `vs. array` | 标准定长数组容器（std::array） › 与内建数组的比较 | 123 | [第 11 章](11-utilities.md) |
| `array` › `vs. vector` | 标准定长数组容器（std::array） › 与 std::vector 的比较 | 122 | [第 11 章](11-utilities.md) |
| `<array>` | 数组容器头文件 | 73 | [第 6 章](06-library-overview.md) |
| `asin()` | 反正弦 | 134 | [第 12 章](12-numerics.md) |
| `assembler` | 汇编语言 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `assertion static_assert` | 静态断言（static_assert） | 30 | [第 3 章](03-modularity.md) |
| `assignment` | 赋值 | — | [第 4 章](04-classes.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `assignment` › `=, string` | 赋值 › 字符串赋值 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `assignment` › `copy` | 赋值 › 拷贝 | 49, 52 | [第 4 章](04-classes.md) |
| `assignment` › `move` | 赋值 › 移动 | 51–52 | [第 4 章](04-classes.md) |
| `associative array – see map` | 关联数组；参见 map | 参见 map | [第 9 章](09-containers.md) |
| `async() launch` | 异步启动 | 150 | [第 13 章](13-concurrency.md) |
| `at()` | 带边界检查的元素访问 | 98 | [第 9 章](09-containers.md) |
| `atan()` | 反正切 | 134 | [第 12 章](12-numerics.md) |
| `atan2()` | 根据两个分量计算反正切 | 134 | [第 12 章](12-numerics.md) |
| `AT&T Bell Laboratories` | AT&T 贝尔实验室 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `auto =` | 用 auto 从初始化器推导变量类型 | 7 | [第 1 章](01-the-basics.md) |
| `auto_ptr, deprecated` | 已弃用的 auto_ptr | 161 | [第 14 章](14-history-and-compatibility.md) |

## B

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `back_inserter()` | 尾部插入迭代器 | 108 | [第 10 章](10-algorithms.md) |
| `backslash \` | 反斜杠 | 3 | [第 1 章](01-the-basics.md) |
| `base and derived class` | 基类与派生类 | 40 | [第 4 章](04-classes.md) |
| `basic_string` | 基本字符串模板 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `BCPL` | BCPL 语言 | 162 | [第 14 章](14-history-and-compatibility.md) |
| `begin()` | 起始迭代器 | 100, 108 | [第 9 章](09-containers.md)、[第 10 章](10-algorithms.md) |
| `beginner, book for` | 适合初学者的书籍 | 1 | [第 1 章](01-the-basics.md) |
| `Bell Laboratories, AT&T` | AT&T 贝尔实验室 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `bibliography` | 参考文献 | 166 | [第 14 章](14-history-and-compatibility.md) |
| `binary search` | 二分查找 | 114 | [第 10 章](10-algorithms.md) |
| `bind()` | 绑定函数与实参 | 126 | [第 11 章](11-utilities.md) |
| `bind()` › `and overloading` | 绑定函数与实参 › 与重载的关系 | 126 | [第 11 章](11-utilities.md) |
| `binder` | 绑定器 | 125 | [第 11 章](11-utilities.md) |
| `bit-field, bitset and` | 位域与 bitset | 123 | [第 11 章](11-utilities.md) |
| `bitset` | 固定位数的位集合 | 123 | [第 11 章](11-utilities.md) |
| `bitset` › `and bit-field` | 固定位数的位集合 › 与位域的关系 | 123 | [第 11 章](11-utilities.md) |
| `bitset` › `and enum` | 固定位数的位集合 › 与枚举的关系 | 123 | [第 11 章](11-utilities.md) |
| `blank, regex` | 水平空白字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `block` | 语句块 | — | [第 3 章](03-modularity.md)、[第 9 章](09-containers.md) |
| `block` › `as function body, try` | 语句块 › 以 try 语句块作为函数体 | 99 | [第 9 章](09-containers.md) |
| `block` › `try` | 语句块 › 异常处理语句块 | 28 | [第 3 章](03-modularity.md) |
| `body, function` | 函数体 | 2 | [第 1 章](01-the-basics.md) |
| `book for beginner` | 适合初学者的书籍 | 1 | [第 1 章](01-the-basics.md) |
| `bool` | 布尔类型 | 5 | [第 1 章](01-the-basics.md) |
| `break` | 退出循环或 switch | 13 | [第 1 章](01-the-basics.md) |

## C

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `C` | C 语言 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `and C++ compatibility` | C 语言 › 与 C++ 的兼容性 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `Classic` | C 语言 › 经典 C | 162 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `difference from` | C 语言 › 与 C++ 的差异 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `K&R` | C 语言 › Kernighan 与 Ritchie 的 C | 162 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `macro, difference from` | C 语言 › 宏的差异 | 165 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `programmer` | C 语言 › 程序员 | 168 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `void ∗assignment, difference from` | C 语言 › void* 指针赋值与 C++ 的差异 | 165 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `with Classes` | C 语言 › 带类的 C | 154 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `with Classes language features` | C 语言 › 带类的 C 的语言特性 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `C` › `with Classes standard library` | C 语言 › 带类的 C 的标准库 | 156 | [第 14 章](14-history-and-compatibility.md) |
| `C++` | C++ 语言 | — | [第 1 章](01-the-basics.md)、[第 14 章](14-history-and-compatibility.md) |
| `C++` › `ANSI` | C++ 语言 › 美国国家标准协会 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `compatibility, C and` | C++ 语言 › 与 C 的兼容性 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `core language` | C++ 语言 › 核心语言 | 2 | [第 1 章](01-the-basics.md) |
| `C++` › `history` | C++ 语言 › 历史 | 153 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `ISO` | C++ 语言 › 国际标准化组织 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `meaning` | C++ 语言 › 含义 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `programmer` | C++ 语言 › 程序员 | 168 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `pronunciation` | C++ 语言 › 读法 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `standard, ISO` | C++ 语言 › ISO 标准 | 2 | [第 1 章](01-the-basics.md) |
| `C++` › `standard library` | C++ 语言 › 标准库 | 2 | [第 1 章](01-the-basics.md) |
| `C++` › `standardization` | C++ 语言 › 标准化 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `C++` › `timeline` | C++ 语言 › 时间线 | 154 | [第 14 章](14-history-and-compatibility.md) |
| `C++03` | C++03 标准 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `C++0x, C++11` | C++0x 与 C++11 | 155, 158 | [第 14 章](14-history-and-compatibility.md) |
| `C++11` | C++11 标准 | — | [第 14 章](14-history-and-compatibility.md) |
| `C++11` › `aims` | C++11 标准 › 目标 | 158 | [第 14 章](14-history-and-compatibility.md) |
| `C++11` › `C++0x` | C++11 标准 › 制定 C++11 时使用的名称 | 155, 158 | [第 14 章](14-history-and-compatibility.md) |
| `C++11` › `language features` | C++11 标准 › 语言特性 | 158 | [第 14 章](14-history-and-compatibility.md) |
| `C++11` › `library components` | C++11 标准 › 库组件 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `C++98` | C++98 标准 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `C++98` › `standard library` | C++98 标准 › 标准库 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `C11` | C11 标准 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `C89 and C99` | C89 与 C99 标准 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `C99, C89 and` | C89 与 C99 标准 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `call operator ()` | 调用运算符（()） | 64 | [第 5 章](05-templates.md) |
| `callback` | 回调 | 128 | [第 11 章](11-utilities.md) |
| `capacity()` | 容量 | 97 | [第 9 章](09-containers.md) |
| `capture list` | 捕获列表 | 65 | [第 5 章](05-templates.md) |
| `carries_dependency` | 携带依赖属性 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `cast` | 类型转换 | 39 | [第 4 章](04-classes.md) |
| `cast` › `deprecated C-style` | 类型转换 › 作者建议弃用的 C 风格转换 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `cast` › `named` | 类型转换 › 具名 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `catch` | 捕获异常 | — | [第 3 章](03-modularity.md)、[第 9 章](09-containers.md) |
| `catch` › `clause` | 捕获异常 › 子句 | 28 | [第 3 章](03-modularity.md) |
| `catch` › `every exception` | 捕获异常 › 所有异常 | 99 | [第 9 章](09-containers.md) |
| `catch(...)` | 捕获任意异常 | 99 | [第 9 章](09-containers.md) |
| `ceil()` | 向上取整 | 134 | [第 12 章](12-numerics.md) |
| `char` | 字符类型 | 5 | [第 1 章](01-the-basics.md) |
| `character sets, multiple` | 多个字符集 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `chrono` | 时间设施 | 125 | [第 11 章](11-utilities.md) |
| `<chrono>` | 时间头文件 | 73, 125, 146 | [第 6 章](06-library-overview.md)、[第 11 章](11-utilities.md)、[第 13 章](13-concurrency.md) |
| `class` | 类 | 34 | [第 4 章](04-classes.md) |
| `class` › `concrete` | 类 › 具体 | 34 | [第 4 章](04-classes.md) |
| `class` › `scope` | 类 › 作用域 | 8 | [第 1 章](01-the-basics.md) |
| `class` › `template` | 类 › 模板 | 59 | [第 5 章](05-templates.md) |
| `class` | 类 | — | [第 4 章](04-classes.md) |
| `class` › `abstract` | 类 › 抽象 | 40 | [第 4 章](04-classes.md) |
| `class` › `base and derived` | 类 › 基类与派生类 | 40 | [第 4 章](04-classes.md) |
| `class` › `hierarchy` | 类 › 层次结构 | 42 | [第 4 章](04-classes.md) |
| `Classic C` | 经典 C | 162 | [第 14 章](14-history-and-compatibility.md) |
| `C-library header` | C 标准库头文件 | 73 | [第 6 章](06-library-overview.md) |
| `clock timing` | 时钟计时 | 146 | [第 13 章](13-concurrency.md) |
| `<cmath>` | 数学头文件 | 73, 134 | [第 6 章](06-library-overview.md)、[第 12 章](12-numerics.md) |
| `cntrl, regex` | 控制字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `code complexity, function and` | 函数与代码复杂度 | 4 | [第 1 章](01-the-basics.md) |
| `comment, //` | 行注释（//） | 2 | [第 1 章](01-the-basics.md) |
| `communication, task` | 任务通信 | 147 | [第 13 章](13-concurrency.md) |
| `comparison operator` | 比较运算符 | 6 | [第 1 章](01-the-basics.md) |
| `compatibility, C and C++` | C 与 C++ 的兼容性 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `compilation` | 编译 | — | [第 3 章](03-modularity.md)、[第 5 章](05-templates.md) |
| `compilation` › `model, template` | 编译 › 模板编译模型 | 68 | [第 5 章](05-templates.md) |
| `compilation` › `separate` | 编译 › 分离编译 | 24 | [第 3 章](03-modularity.md) |
| `compiler` | 编译器 | 2 | [第 1 章](01-the-basics.md) |
| `compile-time` | 编译期 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-utilities.md) |
| `compile-time` › `computation` | 编译期 › 计算 | 128 | [第 11 章](11-utilities.md) |
| `compile-time` › `evaluation` | 编译期 › 求值 | 9 | [第 1 章](01-the-basics.md) |
| `complete encapsulation` | 完整封装 | 52 | [第 4 章](04-classes.md) |
| `complex` | 复数类型 | 35, 135 | [第 4 章](04-classes.md)、[第 12 章](12-numerics.md) |
| `<complex>` | 复数头文件 | 73, 134–135 | [第 6 章](06-library-overview.md)、[第 12 章](12-numerics.md) |
| `complexity, function and code` | 函数与代码复杂度 | 4 | [第 1 章](01-the-basics.md) |
| `components, C++11 library` | C++11 库组件 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `computation, compile-time` | 编译期计算 | 128 | [第 11 章](11-utilities.md) |
| `concatenation +, string` | 字符串拼接（+） | 75 | [第 7 章](07-strings-and-regular-expressions.md) |
| `concept` | 概念／模板要求 | 63 | [第 5 章](05-templates.md) |
| `concrete` | 具体 | — | [第 4 章](04-classes.md) |
| `concrete` › `class` | 具体 › 类 | 34 | [第 4 章](04-classes.md) |
| `concrete` › `type` | 具体 › 类型 | 34 | [第 4 章](04-classes.md) |
| `concurrency` | 并发 | 141 | [第 13 章](13-concurrency.md) |
| `condition, declaration in` | 条件中的声明 | 47 | [第 4 章](04-classes.md) |
| `condition_variable` | 条件变量 | 146 | [第 13 章](13-concurrency.md) |
| `condition_variable` › `notify_one()` | 条件变量 › 通知一个等待者 | 147 | [第 13 章](13-concurrency.md) |
| `condition_variable` › `wait()` | 条件变量 › 释放锁并等待，返回前重新获取锁 | 146 | [第 13 章](13-concurrency.md) |
| `<condition_variable>` | 条件变量头文件 | 146 | [第 13 章](13-concurrency.md) |
| `const, immutability` | const 与不可变性 | 8 | [第 1 章](01-the-basics.md) |
| `constant expression` | 常量表达式 | 9 | [第 1 章](01-the-basics.md) |
| `const_cast` | 调整 const 限定的显式转换 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `constexpr` | 常量表达式说明符 | — | [第 1 章](01-the-basics.md) |
| `constexpr` › `function` | 常量表达式说明符 › 函数 | 9 | [第 1 章](01-the-basics.md) |
| `constexpr` › `immutability` | 常量表达式说明符 › 不可变性 | 8 | [第 1 章](01-the-basics.md) |
| `const_iterator` | 只读迭代器 | 112 | [第 10 章](10-algorithms.md) |
| `constructor` | 构造函数 | — | [第 3 章](03-modularity.md)、[第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `constructor` › `and destructor` | 构造函数 › 与析构函数的关系 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `constructor` › `copy` | 构造函数 › 拷贝 | 49, 52 | [第 4 章](04-classes.md) |
| `constructor` › `default` | 构造函数 › 默认 | 35 | [第 4 章](04-classes.md) |
| `constructor` › `delegating` | 构造函数 › 委托 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `constructor` › `explicit` | 构造函数 › 显式 | 53 | [第 4 章](04-classes.md) |
| `constructor` › `inheriting` | 构造函数 › 继承 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `constructor` › `initializer-list` | 构造函数 › 初始化列表 | 38 | [第 4 章](04-classes.md) |
| `constructor` › `invariant and` | 构造函数 › 与不变式的关系 | 29 | [第 3 章](03-modularity.md) |
| `constructor` › `move` | 构造函数 › 移动 | 51–52 | [第 4 章](04-classes.md) |
| `container` | 容器 | 36, 59, 95 | [第 4 章](04-classes.md)、[第 5 章](05-templates.md)、[第 9 章](09-containers.md) |
| `container` › `algorithm` | 容器 › 算法 | 108, 115 | [第 10 章](10-algorithms.md) |
| `container` › `almost` | 容器 › 类似容器的类型 | 121 | [第 11 章](11-utilities.md) |
| `container` › `object in` | 容器 › 容器中的对象 | 98 | [第 9 章](09-containers.md) |
| `container` › `overview` | 容器 › 概览 | 103 | [第 9 章](09-containers.md) |
| `container` › `return` | 容器 › 返回 | 109 | [第 10 章](10-algorithms.md) |
| `container` › `sort()` | 容器 › 排序 | 129 | [第 11 章](11-utilities.md) |
| `container` › `specialized` | 容器 › 专用 | 121 | [第 11 章](11-utilities.md) |
| `container` › `standard library` | 容器 › 标准库 | 103 | [第 9 章](09-containers.md) |
| `contents-of operator ∗` | 解引用运算符（∗） | 10 | [第 1 章](01-the-basics.md) |
| `conversion` | 转换 | — | [第 1 章](01-the-basics.md)、[第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `conversion` › `explicit type` | 转换 › 显式类型 | 39, 161 | [第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `conversion` › `narrowing` | 转换 › 窄化 | 7 | [第 1 章](01-the-basics.md) |
| `conversions, usual arithmetic` | 通常算术转换 | 6 | [第 1 章](01-the-basics.md) |
| `copy` | 拷贝 | 48 | [第 4 章](04-classes.md) |
| `copy` › `and hierarchy` | 拷贝 › 与层次结构的关系 | 55 | [第 4 章](04-classes.md) |
| `copy` › `assignment` | 拷贝 › 赋值 | 49, 52 | [第 4 章](04-classes.md) |
| `copy` › `constructor` | 拷贝 › 构造函数 | 49, 52 | [第 4 章](04-classes.md) |
| `copy` › `cost of` | 拷贝 › 成本 | 50 | [第 4 章](04-classes.md) |
| `copy` › `memberwise` | 拷贝 › 逐成员拷贝 | 52 | [第 4 章](04-classes.md) |
| `copy()` | 拷贝算法 | 114 | [第 10 章](10-algorithms.md) |
| `copyif()` | 按条件拷贝（原索引拼写） | 114 | [第 10 章](10-algorithms.md) |
| `core language, C++` | C++ 核心语言 | 2 | [第 1 章](01-the-basics.md) |
| `cos()` | 余弦 | 134 | [第 12 章](12-numerics.md) |
| `cosh()` | 双曲余弦 | 134 | [第 12 章](12-numerics.md) |
| `cost of copy` | 拷贝成本 | 50 | [第 4 章](04-classes.md) |
| `count()` | 计数 | 114 | [第 10 章](10-algorithms.md) |
| `count_if()` | 按谓词计数 | 113–114 | [第 10 章](10-algorithms.md) |
| `cout, output` | cout 输出 | 2 | [第 1 章](01-the-basics.md) |
| `<cstdlib>` | C 标准通用工具头文件 | 73 | [第 6 章](06-library-overview.md) |
| `C-style` | C 风格 | — | [第 1 章](01-the-basics.md)、[第 12 章](12-numerics.md)、[第 14 章](14-history-and-compatibility.md) |
| `C-style` › `cast, deprecated` | C 风格 › 作者建议弃用的转换写法 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `C-style` › `error handling` | C 风格 › 错误处理 | 134 | [第 12 章](12-numerics.md) |
| `C-style` › `string` | C 风格 › 字符串 | 12 | [第 1 章](01-the-basics.md) |
| `Currying` | 柯里化 | 125 | [第 11 章](11-utilities.md) |

## D

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\d, regex` | 数字字符（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\D, regex` | 非数字字符（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `d, regex` | 数字字符记法（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `data race` | 数据竞争 | 142 | [第 13 章](13-concurrency.md) |
| `data(), array` | array 的底层数据指针 | 122 | [第 11 章](11-utilities.md) |
| `D&E` | 《C++ 的设计与演化》 | 154 | [第 14 章](14-history-and-compatibility.md) |
| `deadlock` | 死锁 | 145 | [第 13 章](13-concurrency.md) |
| `deallocation` | 释放已分配的存储 | 37 | [第 4 章](04-classes.md) |
| `declaration` | 声明 | 5 | [第 1 章](01-the-basics.md) |
| `declaration` › `function` | 声明 › 函数 | 3 | [第 1 章](01-the-basics.md) |
| `declaration` › `in condition` | 声明 › 条件中的声明 | 47 | [第 4 章](04-classes.md) |
| `declaration` › `interface` | 声明 › 接口 | 23 | [第 3 章](03-modularity.md) |
| `declarator operator` | 声明符中的运算符 | 11 | [第 1 章](01-the-basics.md) |
| `decltype` | 查询表达式类型 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `decrement operator --` | 递减运算符（--） | 7 | [第 1 章](01-the-basics.md) |
| `default` | 默认 | — | [第 4 章](04-classes.md) |
| `default` › `constructor` | 默认 › 构造函数 | 35 | [第 4 章](04-classes.md) |
| `default` › `operations` | 默认 › 操作 | 52 | [第 4 章](04-classes.md) |
| `=default` | 显式默认定义 | 53 | [第 4 章](04-classes.md) |
| `definition implementation` | 定义与实现 | 24 | [第 3 章](03-modularity.md) |
| `delegating constructor` | 委托构造函数 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `=delete` | 禁用函数 | 55 | [第 4 章](04-classes.md) |
| `delete` | 删除／释放 | — | [第 4 章](04-classes.md) |
| `delete` › `an operation` | 删除／释放 › 禁用操作 | 55 | [第 4 章](04-classes.md) |
| `delete` › `naked` | 删除／释放 › 未通过资源句柄管理资源的直接操作 | 38 | [第 4 章](04-classes.md) |
| `delete` › `operator` | 删除／释放 › 运算符 | 37 | [第 4 章](04-classes.md) |
| `deprecated` | 弃用 | — | [第 14 章](14-history-and-compatibility.md) |
| `deprecated` › `auto_ptr` | 弃用 › 旧式独占所有权智能指针 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `deprecated` › `C-style cast` | 弃用 › C 风格转换（作者建议） | 161 | [第 14 章](14-history-and-compatibility.md) |
| `deprecated` › `exception specification` | 弃用 › 异常说明 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `deprecated` › `feature` | 弃用 › 特性 | 160 | [第 14 章](14-history-and-compatibility.md) |
| `deque` | 双端队列 | 103 | [第 9 章](09-containers.md) |
| `derived class, base and` | 基类与派生类 | 40 | [第 4 章](04-classes.md) |
| `destructor` | 析构函数 | 37, 52 | [第 4 章](04-classes.md) |
| `destructor` › `˜` | 析构函数 › 析构函数标记 | 37 | [第 4 章](04-classes.md) |
| `destructor` › `constructor and` | 析构函数 › 与构造函数的关系 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `destructor` › `virtual` | 析构函数 › 虚析构函数 | 44 | [第 4 章](04-classes.md) |
| `dictionary – see map` | 字典；参见 map | 参见 map | [第 9 章](09-containers.md) |
| `difference` | 差异 | — | [第 14 章](14-history-and-compatibility.md) |
| `difference` › `from C` | 差异 › 与 C 语言的差异 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `difference` › `from C macro` | 差异 › 与 C 宏的差异 | 165 | [第 14 章](14-history-and-compatibility.md) |
| `difference` › `from C void ∗assignment` | 差异 › void* 指针赋值与 C 的差异 | 165 | [第 14 章](14-history-and-compatibility.md) |
| `digit, [[:digit:]]` | 数字字符类（[[:digit:]]） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `digit, regex` | 数字字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `[[:digit:]] digit` | 数字字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `dispatch, tag` | 标签分派 | 129 | [第 11 章](11-utilities.md) |
| `distribution, random` | 随机分布 | 136 | [第 12 章](12-numerics.md) |
| `divide operator /` | 除法运算符（/） | 6 | [第 1 章](01-the-basics.md) |
| `domain error` | 定义域错误 | 134 | [第 12 章](12-numerics.md) |
| `double` | 双精度浮点类型 | 5 | [第 1 章](01-the-basics.md) |
| `duck typing` | 鸭子类型 | 68 | [第 5 章](05-templates.md) |
| `duration` | 时长 | 125 | [第 11 章](11-utilities.md) |
| `duration_cast` | 时长单位转换 | 125 | [第 11 章](11-utilities.md) |
| `dynamic store` | 动态存储区 | 37 | [第 4 章](04-classes.md) |
| `dynamic_cast` | 运行时类型转换 | 47 | [第 4 章](04-classes.md) |
| `dynamic_cast` › `is instance of` | 运行时类型转换 › 判断是否为某类型的实例 | 47 | [第 4 章](04-classes.md) |
| `dynamic_cast` › `is kind of` | 运行时类型转换 › 判断是否属于某类型层次 | 47 | [第 4 章](04-classes.md) |

## E

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `EDOM` | 定义域错误码 | 134 | [第 12 章](12-numerics.md) |
| `element requirements` | 元素类型要求 | 98 | [第 9 章](09-containers.md) |
| `encapsulation, complete` | 完整封装 | 52 | [第 4 章](04-classes.md) |
| `end()` | 尾后迭代器 | 100, 108 | [第 9 章](09-containers.md)、[第 10 章](10-algorithms.md) |
| `engine, random` | 随机数引擎 | 136 | [第 12 章](12-numerics.md) |
| `enum, bitset and` | 枚举与 bitset | 123 | [第 11 章](11-utilities.md) |
| `equal operator ==` | 相等运算符（==） | 6 | [第 1 章](01-the-basics.md) |
| `equal_range()` | 按比较关系与给定值等价的元素范围 | 114, 124 | [第 10 章](10-algorithms.md)、[第 11 章](11-utilities.md) |
| `ERANGE` | 范围错误码 | 134 | [第 12 章](12-numerics.md) |
| `erase()` | 删除元素 | 101 | [第 9 章](09-containers.md) |
| `errno` | C 风格错误码 | 134 | [第 12 章](12-numerics.md) |
| `error` | 错误 | — | [第 3 章](03-modularity.md)、[第 12 章](12-numerics.md) |
| `error` › `domain` | 错误 › 定义域 | 134 | [第 12 章](12-numerics.md) |
| `error` › `handling` | 错误 › 处理 | 27 | [第 3 章](03-modularity.md) |
| `error` › `handling, C-style` | 错误 › C 风格错误处理 | 134 | [第 12 章](12-numerics.md) |
| `error` › `range` | 错误 › 范围 | 134 | [第 12 章](12-numerics.md) |
| `error` › `run-time` | 错误 › 运行时 | 27 | [第 3 章](03-modularity.md) |
| `essential operations` | 必需操作 | 52 | [第 4 章](04-classes.md) |
| `evaluation` | 求值 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-utilities.md) |
| `evaluation` › `compile-time` | 求值 › 编译期 | 9 | [第 1 章](01-the-basics.md) |
| `evaluation` › `partial` | 求值 › 部分求值 | 125 | [第 11 章](11-utilities.md) |
| `example` | 示例 | — | [第 1 章](01-the-basics.md)、[第 9 章](09-containers.md)、[第 10 章](10-algorithms.md)、[第 12 章](12-numerics.md) |
| `example` › `find_all()` | 示例 › 查找全部匹配项 | 109 | [第 10 章](10-algorithms.md) |
| `example` › `Hello, World!` | 示例 › Hello, World! 示例 | 2 | [第 1 章](01-the-basics.md) |
| `example` › `Rand_int` | 示例 › 随机整数生成器示例 | 137 | [第 12 章](12-numerics.md) |
| `example` › `Vec` | 示例 › 带范围检查的向量示例 | 98 | [第 9 章](09-containers.md) |
| `exception` | 异常 | 27 | [第 3 章](03-modularity.md) |
| `exception` › `and main()` | 异常 › 与程序入口的关系 | 99 | [第 9 章](09-containers.md) |
| `exception` › `catch every` | 异常 › 捕获所有异常 | 99 | [第 9 章](09-containers.md) |
| `exception` › `specification, deprecated` | 异常 › 已弃用的异常说明 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `explicit type conversion` | 显式类型转换 | 39, 161 | [第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `explicit constructor` | 显式构造函数 | 53 | [第 4 章](04-classes.md) |
| `exponential_distribution` | 指数分布 | 136 | [第 12 章](12-numerics.md) |
| `export removed` | 旧 export 模板机制已移除 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `expr()` | 指数函数条目（原索引拼写） | 134 | [第 12 章](12-numerics.md) |
| `expression` | 表达式 | — | [第 1 章](01-the-basics.md)、[第 5 章](05-templates.md) |
| `expression` › `constant` | 表达式 › 常量 | 9 | [第 1 章](01-the-basics.md) |
| `expression` › `lambda` | 表达式 › lambda 表达式 | 65 | [第 5 章](05-templates.md) |
| `extern template` | 显式实例化声明 | 159 | [第 14 章](14-history-and-compatibility.md) |

## F

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `fabs()` | 浮点绝对值 | 134 | [第 12 章](12-numerics.md) |
| `facilities, standard library` | 标准库设施 | 72 | [第 6 章](06-library-overview.md) |
| `feature, deprecated` | 已弃用的特性 | 160 | [第 14 章](14-history-and-compatibility.md) |
| `features` | 特性 | — | [第 14 章](14-history-and-compatibility.md) |
| `features` › `C with Classes language` | 特性 › 带类的 C 的语言特性 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `features` › `C++11 language` | 特性 › C++11 语言特性 | 158 | [第 14 章](14-history-and-compatibility.md) |
| `file, header` | 头文件 | 25 | [第 3 章](03-modularity.md) |
| `final` | 禁止进一步派生或覆盖 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `find()` | 查找 | 108, 114 | [第 10 章](10-algorithms.md) |
| `find_all() example` | 查找全部匹配项示例 | 109 | [第 10 章](10-algorithms.md) |
| `find_if()` | 按谓词查找 | 113–114 | [第 10 章](10-algorithms.md) |
| `first, pair member` | pair 的 first 成员 | 124 | [第 11 章](11-utilities.md) |
| `floor()` | 向下取整 | 134 | [第 12 章](12-numerics.md) |
| `fmod()` | 浮点余数 | 134 | [第 12 章](12-numerics.md) |
| `for` | for 循环 | — | [第 1 章](01-the-basics.md) |
| `for` › `statement` | for 循环 › 语句 | 10 | [第 1 章](01-the-basics.md) |
| `for` › `statement, range` | for 循环 › 范围 for 语句 | 10 | [第 1 章](01-the-basics.md) |
| `forward_list` | 单向链表 | 103 | [第 9 章](09-containers.md) |
| `<forward_list>` | 单向链表头文件 | 73 | [第 6 章](06-library-overview.md) |
| `free store` | 自由存储区 | 37 | [第 4 章](04-classes.md) |
| `frexp()` | 分解尾数与指数 | 134 | [第 12 章](12-numerics.md) |
| `<fstream>` | 文件流头文件 | 73 | [第 6 章](06-library-overview.md) |
| `__func__` | 当前函数名 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `function` | 函数 | 2 | [第 1 章](01-the-basics.md) |
| `function` › `adaptor` | 函数 › 适配器 | 125 | [第 11 章](11-utilities.md) |
| `function` › `and code complexity` | 函数 › 与代码复杂度的关系 | 4 | [第 1 章](01-the-basics.md) |
| `function` › `argument passing` | 函数 › 实参传递 | 52 | [第 4 章](04-classes.md) |
| `function` › `body` | 函数 › 函数体 | 2 | [第 1 章](01-the-basics.md) |
| `function` › `body, try block as` | 函数 › 以 try 语句块作为函数体 | 99 | [第 9 章](09-containers.md) |
| `function` › `constexpr` | 函数 › 可用于常量表达式的函数 | 9 | [第 1 章](01-the-basics.md) |
| `function` › `declaration` | 函数 › 声明 | 3 | [第 1 章](01-the-basics.md) |
| `function` › `implementation of virtual` | 函数 › 虚函数的实现 | 42 | [第 4 章](04-classes.md) |
| `function` › `mathematical` | 函数 › 数学函数 | 134 | [第 12 章](12-numerics.md) |
| `function` › `object` | 函数 › 函数对象 | 64 | [第 5 章](05-templates.md) |
| `function` › `overloading` | 函数 › 重载 | 4 | [第 1 章](01-the-basics.md) |
| `function` › `template` | 函数 › 模板 | 62 | [第 5 章](05-templates.md) |
| `function` › `type` | 函数 › 类型 | 128 | [第 11 章](11-utilities.md) |
| `function` › `value return` | 函数 › 按值返回 | 52 | [第 4 章](04-classes.md) |
| `function` | 可调用对象包装器（std::function） | 127 | [第 11 章](11-utilities.md) |
| `function` › `and nullptr` | 可调用对象包装器（std::function） › 与空指针字面量的关系 | 127 | [第 11 章](11-utilities.md) |
| `fundamental type` | 基本类型 | 5 | [第 1 章](01-the-basics.md) |
| `future` | 异步结果 | — | [第 13 章](13-concurrency.md) |
| `future` › `and promise` | 异步结果 › 与 promise 的配合 | 147 | [第 13 章](13-concurrency.md) |
| `future` › `member get()` | 异步结果 › get() 取得结果 | 147 | [第 13 章](13-concurrency.md) |
| `<future>` | 异步任务结果头文件 | 73, 147 | [第 6 章](06-library-overview.md)、[第 13 章](13-concurrency.md) |

## G

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `garbage collection` | 垃圾回收 | 54 | [第 4 章](04-classes.md) |
| `generic programming` | 泛型编程 | 62 | [第 5 章](05-templates.md) |
| `get<>()` | 按索引获取元组元素；按类型获取需 C++14 | 125 | [第 11 章](11-utilities.md) |
| `get(), future member` | future 的 get() 成员 | 147 | [第 13 章](13-concurrency.md) |
| `graph, regex` | 可见字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `greater-than operator >` | 大于运算符（>） | 6 | [第 1 章](01-the-basics.md) |
| `greater-than-or-equal operator >=` | 大于等于运算符（>=） | 6 | [第 1 章](01-the-basics.md) |
| `greedy match` | 贪婪匹配 | 80, 83 | [第 7 章](07-strings-and-regular-expressions.md) |
| `grouping, {}` | 语句分组（{}） | 2 | [第 1 章](01-the-basics.md) |

## H

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `half-open sequence` | 左闭右开序列 | 114 | [第 10 章](10-algorithms.md) |
| `handle` | 句柄 | 38 | [第 4 章](04-classes.md) |
| `handle` › `resource` | 句柄 › 资源 | 49, 119 | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `hash table` | 散列表 | 102 | [第 9 章](09-containers.md) |
| `header` | 头文件 | — | [第 3 章](03-modularity.md)、[第 6 章](06-library-overview.md) |
| `header` › `C-library` | 头文件 › C 标准库 | 73 | [第 6 章](06-library-overview.md) |
| `header` › `file` | 头文件 › 文件 | 25 | [第 3 章](03-modularity.md) |
| `header` › `standard library` | 头文件 › 标准库 | 73 | [第 6 章](06-library-overview.md) |
| `heap` | 堆 | 37 | [第 4 章](04-classes.md) |
| `Hello, World! example` | Hello, World! 示例 | 2 | [第 1 章](01-the-basics.md) |
| `hexadecimal literal, 0x` | 十六进制字面量（0x） | 161 | [第 14 章](14-history-and-compatibility.md) |
| `hierarchy` | 层次结构 | — | [第 4 章](04-classes.md) |
| `hierarchy` › `class` | 层次结构 › 类 | 42 | [第 4 章](04-classes.md) |
| `hierarchy` › `copy and` | 层次结构 › 与拷贝的关系 | 55 | [第 4 章](04-classes.md) |
| `hierarchy` › `navigation` | 层次结构 › 导航 | 47 | [第 4 章](04-classes.md) |
| `history, C++` | C++ 历史 | 153 | [第 14 章](14-history-and-compatibility.md) |
| `HOPL` | 编程语言历史会议 | 154 | [第 14 章](14-history-and-compatibility.md) |

## I

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `if statement` | if 语句 | 12 | [第 1 章](01-the-basics.md) |
| `immutability` | 不可变性 | — | [第 1 章](01-the-basics.md) |
| `immutability` › `const` | 不可变性 › 常量限定符 | 8 | [第 1 章](01-the-basics.md) |
| `immutability` › `constexpr` | 不可变性 › 常量表达式说明符 | 8 | [第 1 章](01-the-basics.md) |
| `implementation` | 实现 | — | [第 3 章](03-modularity.md)、[第 4 章](04-classes.md)、[第 7 章](07-strings-and-regular-expressions.md)、[第 10 章](10-algorithms.md) |
| `implementation` › `definition` | 实现 › 定义 | 24 | [第 3 章](03-modularity.md) |
| `implementation` › `inheritance` | 实现 › 继承 | 46 | [第 4 章](04-classes.md) |
| `implementation` › `iterator` | 实现 › 迭代器 | 111 | [第 10 章](10-algorithms.md) |
| `implementation` › `of virtual function` | 实现 › 虚函数的实现 | 42 | [第 4 章](04-classes.md) |
| `implementation` › `string` | 实现 › 字符串 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `in-class member initialization` | 类内成员初始化 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `#include` | 包含头文件指令 | 25 | [第 3 章](03-modularity.md) |
| `increment operator ++` | 递增运算符（++） | 7 | [第 1 章](01-the-basics.md) |
| `inheritance` | 继承 | 40 | [第 4 章](04-classes.md) |
| `inheritance` › `implementation` | 继承 › 实现 | 46 | [第 4 章](04-classes.md) |
| `inheritance` › `interface` | 继承 › 接口 | 46 | [第 4 章](04-classes.md) |
| `inheritance` › `multiple` | 继承 › 多重继承 | 156 | [第 14 章](14-history-and-compatibility.md) |
| `inheriting constructor` | 继承构造函数 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `initialization, in-class member` | 类内成员初始化 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `initialize` | 初始化 | 38 | [第 4 章](04-classes.md) |
| `initialize` › `array` | 初始化 › 数组 | 122 | [第 11 章](11-utilities.md) |
| `initializer` | 初始化器 | — | [第 1 章](01-the-basics.md) |
| `initializer` › `=` | 初始化器 › 赋值／初始化 | 6 | [第 1 章](01-the-basics.md) |
| `initializer` › `{}` | 初始化器 › 语句分组／列表初始化 | 6 | [第 1 章](01-the-basics.md) |
| `initializer-list constructor` | 初始化列表构造函数 | 38 | [第 4 章](04-classes.md) |
| `initializer_list` | 初始化列表类型 | 38 | [第 4 章](04-classes.md) |
| `inline` | 内联说明符 | 35 | [第 4 章](04-classes.md) |
| `inline` › `namespace` | 内联说明符 › 内联命名空间 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `inlining` | 内联展开 | 35 | [第 4 章](04-classes.md) |
| `inner_product()` | 内积 | 135 | [第 12 章](12-numerics.md) |
| `insert()` | 插入 | 101 | [第 9 章](09-containers.md) |
| `int` | 整数类型 | 5 | [第 1 章](01-the-basics.md) |
| `int` › `output bits of` | 整数类型 › 输出二进制位 | 123 | [第 11 章](11-utilities.md) |
| `interface` | 接口 | — | [第 3 章](03-modularity.md)、[第 4 章](04-classes.md) |
| `interface` › `declaration` | 接口 › 声明 | 23 | [第 3 章](03-modularity.md) |
| `interface` › `inheritance` | 接口 › 继承 | 46 | [第 4 章](04-classes.md) |
| `invariant` | 不变式 | 29 | [第 3 章](03-modularity.md) |
| `invariant` › `and constructor` | 不变式 › 与构造函数的关系 | 29 | [第 3 章](03-modularity.md) |
| `I/O, iterator and` | 输入输出（与迭代器的关系） | 112 | [第 10 章](10-algorithms.md) |
| `<ios>` | 流基类头文件 | 73 | [第 6 章](06-library-overview.md) |
| `<iostream>` | 标准输入输出流头文件 | 2, 73 | [第 1 章](01-the-basics.md)、[第 6 章](06-library-overview.md) |
| `iota()` | 连续值填充 | 135 | [第 12 章](12-numerics.md) |
| `is` | 类型判断 | — | [第 4 章](04-classes.md) |
| `is` › `instance of, dynamic_cast` | 类型判断 › 用 dynamic_cast 判断是否为某类型的实例 | 47 | [第 4 章](04-classes.md) |
| `is` › `kind of, dynamic_cast` | 类型判断 › 用 dynamic_cast 判断是否属于某类型层次 | 47 | [第 4 章](04-classes.md) |
| `ISO` | 国际标准化组织 | — | [第 1 章](01-the-basics.md)、[第 14 章](14-history-and-compatibility.md) |
| `ISO` › `C++` | 国际标准化组织 › C++ 语言 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `ISO` › `C++ standard` | 国际标准化组织 › C++ 标准 | 2 | [第 1 章](01-the-basics.md) |
| `ISO-14882` | C++ 国际标准编号 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `istream_iterator` | 输入流迭代器 | 112 | [第 10 章](10-algorithms.md) |
| `iterator` | 迭代器 | 108 | [第 10 章](10-algorithms.md) |
| `iterator` › `and I/O` | 迭代器 › 与输入输出的关系 | 112 | [第 10 章](10-algorithms.md) |
| `iterator` › `implementation` | 迭代器 › 实现 | 111 | [第 10 章](10-algorithms.md) |
| `iterator` | 迭代器类型 | 100, 112 | [第 9 章](09-containers.md)、[第 10 章](10-algorithms.md) |
| `<iterator>` | 迭代器头文件 | 130 | [第 11 章](11-utilities.md) |
| `iterator_category` | 迭代器类别 | 129 | [第 11 章](11-utilities.md) |
| `iterator_traits` | 迭代器特征 | 128, 130 | [第 11 章](11-utilities.md) |
| `iterator_type` | 迭代器类型 | 129 | [第 11 章](11-utilities.md) |

## J

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `join(), thread` | 等待线程结束（join()） | 142 | [第 13 章](13-concurrency.md) |

## K

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `key and value` | 键与值 | 101 | [第 9 章](09-containers.md) |
| `K&R C` | Kernighan 与 Ritchie 的 C | 162 | [第 14 章](14-history-and-compatibility.md) |

## L

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\L, regex` | 非小写字母（正则表达式，原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\l, regex` | 小写字母（正则表达式，原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `lambda expression` | lambda 表达式 | 65 | [第 5 章](05-templates.md) |
| `language` | 语言 | — | [第 6 章](06-library-overview.md)、[第 14 章](14-history-and-compatibility.md) |
| `language` › `and library` | 语言 › 与库的关系 | 71 | [第 6 章](06-library-overview.md) |
| `language` › `features, C with Classes` | 语言 › 带类的 C 的特性 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `language` › `features, C++11` | 语言 › C++11 特性 | 158 | [第 14 章](14-history-and-compatibility.md) |
| `launch, async()` | async() 启动 | 150 | [第 13 章](13-concurrency.md) |
| `lazy` | 非贪婪 | — | [第 7 章](07-strings-and-regular-expressions.md) |
| `lazy` › `∗?` | 非贪婪 › 非贪婪的零次或多次重复 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `lazy` › `+?` | 非贪婪 › 非贪婪的一次或多次重复 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `lazy` › `??` | 非贪婪 › 非贪婪的可选匹配 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `lazy` › `{}?` | 非贪婪 › 非贪婪的指定次数重复 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `lazy` › `match` | 非贪婪 › 匹配 | 80, 83 | [第 7 章](07-strings-and-regular-expressions.md) |
| `ldexp()` | 以 2 的幂缩放浮点值 | 134 | [第 12 章](12-numerics.md) |
| `leak, resource` | 资源泄漏 | 47, 54, 118 | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `less-than operator <` | 小于运算符（<） | 6 | [第 1 章](01-the-basics.md) |
| `less-than-or-equal operator <=` | 小于等于运算符（<=） | 6 | [第 1 章](01-the-basics.md) |
| `letter, [[:alpha:]]` | 字母字符类（[[:alpha:]]） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `library` | 库 | — | [第 6 章](06-library-overview.md)、[第 9 章](09-containers.md)、[第 10 章](10-algorithms.md)、[第 14 章](14-history-and-compatibility.md) |
| `library` › `algorithm, standard` | 库 › 标准算法 | 114 | [第 10 章](10-algorithms.md) |
| `library` › `C with Classes standard` | 库 › 带类的 C 的标准库 | 156 | [第 14 章](14-history-and-compatibility.md) |
| `library` › `C++98 standard` | 库 › C++98 标准库 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `library` › `components, C++11` | 库 › C++11 组件 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `library` › `container, standard` | 库 › 标准容器 | 103 | [第 9 章](09-containers.md) |
| `library` › `facilities, standard` | 库 › 标准库设施 | 72 | [第 6 章](06-library-overview.md) |
| `library` › `language and` | 库 › 与语言的关系 | 71 | [第 6 章](06-library-overview.md) |
| `library` › `non-standard` | 库 › 非标准 | 71 | [第 6 章](06-library-overview.md) |
| `library` › `standard` | 库 › 标准 | 71 | [第 6 章](06-library-overview.md) |
| `lifetime, scope and` | 作用域与生命周期 | 8 | [第 1 章](01-the-basics.md) |
| `<limits>` | 数值极限头文件 | 128, 138 | [第 11 章](11-utilities.md)、[第 12 章](12-numerics.md) |
| `linker` | 链接器 | 2 | [第 1 章](01-the-basics.md) |
| `list, capture` | 捕获列表 | 65 | [第 5 章](05-templates.md) |
| `list` | 链表 | 100, 103 | [第 9 章](09-containers.md) |
| `literal` | 字面量 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-strings-and-regular-expressions.md)、[第 14 章](14-history-and-compatibility.md) |
| `literal` › `", string` | 字面量 › 字符串字面量 | 3 | [第 1 章](01-the-basics.md) |
| `literal` › `0x hexadecimal` | 字面量 › 0x 十六进制字面量 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `literal` › `raw string` | 字面量 › 原始字符串 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `literal` › `user-defined` | 字面量 › 用户定义 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `local scope` | 局部作用域 | 8 | [第 1 章](01-the-basics.md) |
| `lock()` | 加锁 | 145 | [第 13 章](13-concurrency.md) |
| `lock()` › `and RAII` | 加锁 › 与资源获取即初始化的关系 | 145 | [第 13 章](13-concurrency.md) |
| `log()` | 自然对数 | 134 | [第 12 章](12-numerics.md) |
| `log10()` | 常用对数 | 134 | [第 12 章](12-numerics.md) |
| `long long` | long long 整数类型 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `lower, regex` | 小写字母字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |

## M

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `macro, difference from C` | 与 C 宏的差异 | 165 | [第 14 章](14-history-and-compatibility.md) |
| `main()` | 程序入口 | 2 | [第 1 章](01-the-basics.md) |
| `main()` › `exception and` | 程序入口 › 与异常的关系 | 99 | [第 9 章](09-containers.md) |
| `make_pair()` | 构造 pair | 124 | [第 11 章](11-utilities.md) |
| `make_shared()` | 创建对象并返回共享所有权智能指针 | 120 | [第 11 章](11-utilities.md) |
| `make_tuple()` | 构造 tuple | 125 | [第 11 章](11-utilities.md) |
| `make_unique()` | 创建对象并返回独占所有权智能指针 | 120 | [第 11 章](11-utilities.md) |
| `management, resource` | 资源管理 | 54, 117 | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `map` | 有序键值映射 | 101, 103 | [第 9 章](09-containers.md) |
| `<map>` | 有序映射头文件 | 73 | [第 6 章](06-library-overview.md) |
| `mapped type, value` | 映射值类型 | 101 | [第 9 章](09-containers.md) |
| `match` | 匹配 | — | [第 7 章](07-strings-and-regular-expressions.md) |
| `match` › `greedy` | 匹配 › 贪婪 | 80, 83 | [第 7 章](07-strings-and-regular-expressions.md) |
| `match` › `lazy` | 匹配 › 非贪婪 | 80, 83 | [第 7 章](07-strings-and-regular-expressions.md) |
| `mathematical` | 数学 | — | [第 12 章](12-numerics.md) |
| `mathematical` › `function` | 数学 › 函数 | 134 | [第 12 章](12-numerics.md) |
| `mathematical` › `functions, standard` | 数学 › 标准函数 | 134 | [第 12 章](12-numerics.md) |
| `<math.h>` | C 数学头文件 | 134 | [第 12 章](12-numerics.md) |
| `meaning, C++` | C++ 名称的含义 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `member initialization, in-class` | 类内成员初始化 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `memberwise copy` | 逐成员拷贝 | 52 | [第 4 章](04-classes.md) |
| `mem_fn()` | 成员函数适配器 | 126 | [第 11 章](11-utilities.md) |
| `<memory>` | 内存与智能指针头文件 | 73, 118, 120 | [第 6 章](06-library-overview.md)、[第 11 章](11-utilities.md) |
| `merge()` | 合并有序序列 | 114 | [第 10 章](10-algorithms.md) |
| `minus operator -` | 减法运算符（-） | 6 | [第 1 章](01-the-basics.md) |
| `model, template compilation` | 模板编译模型 | 68 | [第 5 章](05-templates.md) |
| `modf()` | 分离整数部分与小数部分 | 134 | [第 12 章](12-numerics.md) |
| `modularity` | 模块化 | 23 | [第 3 章](03-modularity.md) |
| `modulus operator %` | 取模运算符（%） | 6 | [第 1 章](01-the-basics.md) |
| `move` | 移动 | 51 | [第 4 章](04-classes.md) |
| `move` › `assignment` | 移动 › 赋值 | 51–52 | [第 4 章](04-classes.md) |
| `move` › `constructor` | 移动 › 构造函数 | 51–52 | [第 4 章](04-classes.md) |
| `move()` | 转换为右值引用（std::move） | 52, 114 | [第 4 章](04-classes.md)、[第 10 章](10-algorithms.md) |
| `multimap` | 允许重复键的有序映射 | 103 | [第 9 章](09-containers.md) |
| `multiple` | 多重／多个 | — | [第 7 章](07-strings-and-regular-expressions.md)、[第 14 章](14-history-and-compatibility.md) |
| `multiple` › `character sets` | 多重／多个 › 多个字符集 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `multiple` › `inheritance` | 多重／多个 › 多重继承 | 156 | [第 14 章](14-history-and-compatibility.md) |
| `multiply operator ∗` | 乘法运算符（∗） | 6 | [第 1 章](01-the-basics.md) |
| `multiset` | 允许重复值的有序集合 | 103 | [第 9 章](09-containers.md) |
| `mutex` | 互斥量 | 144 | [第 13 章](13-concurrency.md) |
| `<mutex>` | 互斥量头文件 | 144 | [第 13 章](13-concurrency.md) |

## N

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\n` | 换行符 | 3 | [第 1 章](01-the-basics.md) |
| `naked` | 未通过资源句柄管理资源的直接操作 | — | [第 4 章](04-classes.md) |
| `naked` › `delete` | 未通过资源句柄管理资源的直接操作 › 删除／释放 | 38 | [第 4 章](04-classes.md) |
| `naked` › `new` | 未通过资源句柄管理资源的直接操作 › 动态分配 | 38 | [第 4 章](04-classes.md) |
| `named cast` | 具名类型转换 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `namespace scope` | 命名空间作用域 | 8 | [第 1 章](01-the-basics.md) |
| `namespace` | 命名空间 | 26 | [第 3 章](03-modularity.md) |
| `namespace` › `inline` | 命名空间 › 内联命名空间 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `namespace` › `placeholders` | 命名空间 › 占位符 | 126 | [第 11 章](11-utilities.md) |
| `namespace` › `std` | 命名空间 › 标准库命名空间 | 72 | [第 6 章](06-library-overview.md) |
| `narrowing` | 窄化 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `narrowing` › `conversion` | 窄化 › 转换 | 7 | [第 1 章](01-the-basics.md) |
| `navigation, hierarchy` | 类层次导航 | 47 | [第 4 章](04-classes.md) |
| `new` | 动态分配 | — | [第 4 章](04-classes.md) |
| `new` › `naked` | 动态分配 › 未通过资源句柄管理资源的直接操作 | 38 | [第 4 章](04-classes.md) |
| `new` › `operator` | 动态分配 › 运算符 | 37 | [第 4 章](04-classes.md) |
| `noexcept` | 不传播异常的说明符 | 28 | [第 3 章](03-modularity.md) |
| `noexcept()` | 查询是否不抛出异常的运算符 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `non-standard library` | 非标准库 | 71 | [第 6 章](06-library-overview.md) |
| `noreturn` | 声明函数不会正常返回到调用者的属性 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `normal_distribution` | 正态分布 | 136 | [第 12 章](12-numerics.md) |
| `notation, regular expression` | 正则表达式记法 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `not-equal operator !=` | 不等运算符（!=） | 6 | [第 1 章](01-the-basics.md) |
| `notify_one(), condition_variable` | condition_variable 的 notify_one() 成员 | 147 | [第 13 章](13-concurrency.md) |
| `NULL 0, nullptr` | NULL、0 与 nullptr | 12 | [第 1 章](01-the-basics.md) |
| `nullptr` | 空指针字面量 | 11 | [第 1 章](01-the-basics.md) |
| `nullptr` › `function and` | 空指针字面量 › 与可调用对象包装器的关系 | 127 | [第 11 章](11-utilities.md) |
| `nullptr` › `NULL 0` | 空指针字面量 › NULL 与 0 | 12 | [第 1 章](01-the-basics.md) |
| `number, random` | 随机数 | 136 | [第 12 章](12-numerics.md) |
| `<numeric>` | 数值算法头文件 | 135 | [第 12 章](12-numerics.md) |
| `numerical algorithm` | 数值算法 | 135 | [第 12 章](12-numerics.md) |
| `numeric_limits` | 数值极限 | 138 | [第 12 章](12-numerics.md) |

## O

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `object` | 对象 | 5 | [第 1 章](01-the-basics.md) |
| `object` › `function` | 对象 › 函数对象 | 64 | [第 5 章](05-templates.md) |
| `object` › `in container` | 对象 › 容器中的对象 | 98 | [第 9 章](09-containers.md) |
| `object-oriented programming` | 面向对象编程 | 42 | [第 4 章](04-classes.md) |
| `operation, delete an` | 禁用操作 | 55 | [第 4 章](04-classes.md) |
| `operations` | 操作 | — | [第 4 章](04-classes.md) |
| `operations` › `default` | 操作 › 默认 | 52 | [第 4 章](04-classes.md) |
| `operations` › `essential` | 操作 › 必需 | 52 | [第 4 章](04-classes.md) |
| `operator` | 运算符 | — | [第 1 章](01-the-basics.md)、[第 4 章](04-classes.md)、[第 5 章](05-templates.md) |
| `operator` › `%=` | 运算符 › 求余赋值 | 7 | [第 1 章](01-the-basics.md) |
| `operator` › `+=` | 运算符 › 加法／追加赋值 | 7 | [第 1 章](01-the-basics.md) |
| `operator` › `&, address-of` | 运算符 › 取地址（&） | 10 | [第 1 章](01-the-basics.md) |
| `operator` › `(), call` | 运算符 › 调用（`()`） | 64 | [第 5 章](05-templates.md) |
| `operator` › `∗, contents-of` | 运算符 › 解引用（`∗`） | 10 | [第 1 章](01-the-basics.md) |
| `operator` › `--, decrement` | 运算符 › 递减（`--`） | 7 | [第 1 章](01-the-basics.md) |
| `operator` › `/, divide` | 运算符 › 除法（`/`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `==, equal` | 运算符 › 相等（`==`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `>, greater-than` | 运算符 › 大于（`>`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `>=, greater-than-or-equal` | 运算符 › 大于等于（`>=`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `++, increment` | 运算符 › 递增（`++`） | 7 | [第 1 章](01-the-basics.md) |
| `operator` › `<, less-than` | 运算符 › 小于（`<`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `<=, less-than-or-equal` | 运算符 › 小于等于（`<=`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `-, minus` | 运算符 › 减法（`-`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `%, modulus` | 运算符 › 取模（`%`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `∗, multiply` | 运算符 › 乘法（`∗`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `!=, not-equal` | 运算符 › 不等（`!=`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `<<, output` | 运算符 › 输出（`<<`） | 2 | [第 1 章](01-the-basics.md) |
| `operator` › `+, plus` | 运算符 › 加法（`+`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `%, remainder` | 运算符 › 求余（`%`） | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `∗=, scaling` | 运算符 › 乘法赋值 | 7 | [第 1 章](01-the-basics.md) |
| `operator` › `/=, scaling` | 运算符 › 除法赋值 | 7 | [第 1 章](01-the-basics.md) |
| `operator` › `arithmetic` | 运算符 › 算术 | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `comparison` | 运算符 › 比较 | 6 | [第 1 章](01-the-basics.md) |
| `operator` › `declarator` | 运算符 › 声明符中的运算符 | 11 | [第 1 章](01-the-basics.md) |
| `operator` › `delete` | 运算符 › 删除／释放 | 37 | [第 4 章](04-classes.md) |
| `operator` › `new` | 运算符 › 动态分配 | 37 | [第 4 章](04-classes.md) |
| `operator` › `overloaded` | 运算符 › 重载 | 36 | [第 4 章](04-classes.md) |
| `operator` › `user-defined` | 运算符 › 用户定义 | 36 | [第 4 章](04-classes.md) |
| `optimization, short-string` | 短字符串优化 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `ostream_iterator` | 输出流迭代器 | 112 | [第 10 章](10-algorithms.md) |
| `out_of_range` | 越界异常 | 98 | [第 9 章](09-containers.md) |
| `output` | 输出 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-utilities.md) |
| `output` › `bits of int` | 输出 › int 的二进制位 | 123 | [第 11 章](11-utilities.md) |
| `output` › `cout` | 输出 › 标准输出流 | 2 | [第 1 章](01-the-basics.md) |
| `output` › `operator <<` | 输出 › 流输出运算符 | 2 | [第 1 章](01-the-basics.md) |
| `overloaded operator` | 重载运算符 | 36 | [第 4 章](04-classes.md) |
| `overloading` | 重载 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-utilities.md) |
| `overloading` › `bind() and` | 重载 › 与函数和实参绑定的关系 | 126 | [第 11 章](11-utilities.md) |
| `overloading` › `function` | 重载 › 函数 | 4 | [第 1 章](01-the-basics.md) |
| `override` | 覆盖虚函数 | 40 | [第 4 章](04-classes.md) |
| `override` | override 说明符 | 45 | [第 4 章](04-classes.md) |
| `overview, container` | 容器概览 | 103 | [第 9 章](09-containers.md) |
| `ownership` | 所有权 | 118 | [第 11 章](11-utilities.md) |

## P

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `packaged_task thread` | 封装任务与线程的配合 | 149 | [第 13 章](13-concurrency.md) |
| `pair` | 二元组 | 124 | [第 11 章](11-utilities.md) |
| `pair` › `member first` | 二元组 › first 成员 | 124 | [第 11 章](11-utilities.md) |
| `pair` › `member second` | 二元组 › second 成员 | 124 | [第 11 章](11-utilities.md) |
| `parameterized type` | 参数化类型 | 59 | [第 5 章](05-templates.md) |
| `partial evaluation` | 部分求值 | 125 | [第 11 章](11-utilities.md) |
| `partial_sum()` | 部分和 | 135 | [第 12 章](12-numerics.md) |
| `passing data to task` | 向任务传入数据 | 143 | [第 13 章](13-concurrency.md) |
| `pattern, (?` | 扩展分组模式（(?） | 82 | [第 7 章](07-strings-and-regular-expressions.md) |
| `phone_book example` | 电话簿示例 | 96 | [第 9 章](09-containers.md) |
| `placeholders` | 占位符 | — | [第 11 章](11-utilities.md) |
| `placeholders` › `_1` | 占位符 › 第一个参数占位符 | 126 | [第 11 章](11-utilities.md) |
| `placeholders` › `_2` | 占位符 › 第二个参数占位符 | 126 | [第 11 章](11-utilities.md) |
| `placeholders` › `namespace` | 占位符 › 命名空间 | 126 | [第 11 章](11-utilities.md) |
| `plus operator +` | 加法运算符（+） | 6 | [第 1 章](01-the-basics.md) |
| `pointer` | 指针 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-utilities.md) |
| `pointer` › `smart` | 指针 › 智能 | 118 | [第 11 章](11-utilities.md) |
| `pointer` › `to ∗` | 指针 › 指针声明（*） | 9 | [第 1 章](01-the-basics.md) |
| `polymorphic type` | 多态类型 | 40 | [第 4 章](04-classes.md) |
| `pow()` | 幂函数 | 134 | [第 12 章](12-numerics.md) |
| `precondition` | 前置条件 | 29 | [第 3 章](03-modularity.md) |
| `predicate` | 谓词 | 64, 113 | [第 5 章](05-templates.md)、[第 10 章](10-algorithms.md) |
| `predicate` › `type` | 谓词 › 类型 | 130 | [第 11 章](11-utilities.md) |
| `print, regex` | 可打印字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `program` | 程序 | 2 | [第 1 章](01-the-basics.md) |
| `programmer` | 程序员 | — | [第 14 章](14-history-and-compatibility.md) |
| `programmer` › `C++` | 程序员 › C++ 语言 | 168 | [第 14 章](14-history-and-compatibility.md) |
| `programmer` › `C` | 程序员 › C 语言 | 168 | [第 14 章](14-history-and-compatibility.md) |
| `programming` | 编程 | — | [第 4 章](04-classes.md)、[第 5 章](05-templates.md) |
| `programming` › `generic` | 编程 › 泛型 | 62 | [第 5 章](05-templates.md) |
| `programming` › `object-oriented` | 编程 › 面向对象 | 42 | [第 4 章](04-classes.md) |
| `promise` | 设置异步结果的对象 | — | [第 13 章](13-concurrency.md) |
| `promise` › `future and` | 设置异步结果的对象 › 与 future 的配合 | 147 | [第 13 章](13-concurrency.md) |
| `promise` › `member set_exception()` | 设置异步结果的对象 › set_exception() 保存异常 | 147 | [第 13 章](13-concurrency.md) |
| `promise` › `member set_value()` | 设置异步结果的对象 › set_value() 保存值 | 147 | [第 13 章](13-concurrency.md) |
| `pronunciation, C++` | C++ 的读法 | 155 | [第 14 章](14-history-and-compatibility.md) |
| `punct, regex` | 标点字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `pure virtual` | 纯虚函数 | 39 | [第 4 章](04-classes.md) |
| `purpose, template` | 模板的用途 | 62 | [第 5 章](05-templates.md) |
| `push_back()` | 在尾部添加元素 | 38, 97, 101 | [第 4 章](04-classes.md)、[第 9 章](09-containers.md) |
| `push_front()` | 在首部添加元素 | 101 | [第 9 章](09-containers.md) |

## R

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `R"` | 原始字符串前缀 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `race, data` | 数据竞争 | 142 | [第 13 章](13-concurrency.md) |
| `RAII` | 资源获取即初始化 | — | [第 11 章](11-utilities.md)、[第 13 章](13-concurrency.md) |
| `RAII` › `lock() and` | 资源获取即初始化 › 与加锁的关系 | 145 | [第 13 章](13-concurrency.md) |
| `RAII` › `resource acquisition` | 资源获取即初始化 › 资源获取 | 118 | [第 11 章](11-utilities.md) |
| `RAII` | 资源获取即初始化 | 38 | [第 4 章](04-classes.md) |
| `Rand_int example` | 随机整数生成器示例 | 137 | [第 12 章](12-numerics.md) |
| `random number` | 随机数 | 136 | [第 12 章](12-numerics.md) |
| `random` | 随机 | — | [第 12 章](12-numerics.md) |
| `random` › `distribution` | 随机 › 分布 | 136 | [第 12 章](12-numerics.md) |
| `random` › `engine` | 随机 › 引擎 | 136 | [第 12 章](12-numerics.md) |
| `<random>` | 随机数头文件 | 73, 136 | [第 6 章](06-library-overview.md)、[第 12 章](12-numerics.md) |
| `range` | 范围 | — | [第 1 章](01-the-basics.md)、[第 9 章](09-containers.md)、[第 12 章](12-numerics.md) |
| `range` › `checking Vec` | 范围 › Vec 的范围检查 | 98 | [第 9 章](09-containers.md) |
| `range` › `error` | 范围 › 错误 | 134 | [第 12 章](12-numerics.md) |
| `range` › `for statement` | 范围 › 范围 for 语句 | 10 | [第 1 章](01-the-basics.md) |
| `raw string literal` | 原始字符串字面量 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `reference` | 引用 | — | [第 1 章](01-the-basics.md)、[第 4 章](04-classes.md) |
| `reference` › `&&, rvalue` | 引用 › 右值引用（&&） | 51 | [第 4 章](04-classes.md) |
| `reference` › `rvalue` | 引用 › 右值 | 52 | [第 4 章](04-classes.md) |
| `reference` › `to &` | 引用 › 引用声明（&） | 10 | [第 1 章](01-the-basics.md) |
| `regex` | 正则表达式 | — | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\|` | 正则表达式 › 选择分支 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `$` | 正则表达式 › 结束位置 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `(` | 正则表达式 › 分组起始 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `)` | 正则表达式 › 分组结束 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `∗` | 正则表达式 › 零次或多次重复 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `+` | 正则表达式 › 一次或多次重复 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `.` | 正则表达式 › 非行终止字符（默认语法） | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `?` | 正则表达式 › 零次或一次匹配 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `ˆ` | 正则表达式 › 起始位置 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `[` | 正则表达式 › 字符集合起始 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `]` | 正则表达式 › 字符集合结束 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `}` | 正则表达式 › 重复次数结束 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `{` | 正则表达式 › 重复次数起始 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `alnum` | 正则表达式 › 字母或数字字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `alpha` | 正则表达式 › 字母字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `blank` | 正则表达式 › 水平空白字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `cntrl` | 正则表达式 › 控制字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\d` | 正则表达式 › 数字字符 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `d` | 正则表达式 › 数字字符记法 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\D` | 正则表达式 › 非数字字符 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `digit` | 正则表达式 › 数字字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `graph` | 正则表达式 › 可见字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\l` | 正则表达式 › 小写字母（原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\L` | 正则表达式 › 非小写字母（原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `lower` | 正则表达式 › 小写字母字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `print` | 正则表达式 › 可打印字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `punct` | 正则表达式 › 标点字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `regular expression` | 正则表达式 › 正则表达式 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `repetition` | 正则表达式 › 重复 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\S` | 正则表达式 › 非空白字符 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\s` | 正则表达式 › 空白字符 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `s` | 正则表达式 › 空白字符记法 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `space` | 正则表达式 › 空白字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\U` | 正则表达式 › 非大写字母（原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\u` | 正则表达式 › 大写字母（原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `upper` | 正则表达式 › 大写字母字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `w` | 正则表达式 › 单词字符记法 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\w` | 正则表达式 › 单词字符 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `\W` | 正则表达式 › 非单词字符 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex` › `xdigit` | 正则表达式 › 十六进制数字字符类 | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `<regex>` | 正则表达式头文件 | 73, 78 | [第 6 章](06-library-overview.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `<regex>` › `regular expression` | 正则表达式头文件 › 正则表达式 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex_iterator` | 正则匹配迭代器 | 83 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regex_search` | 搜索正则表达式的匹配项 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regular` | 正则 | — | [第 7 章](07-strings-and-regular-expressions.md) |
| `regular` › `expression notation` | 正则 › 正则表达式记法 | 79 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regular` › `expression <regex>` | 正则 › 正则表达式头文件 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `regular` › `expression regex` | 正则 › regex 正则表达式类型 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `reinterpret_cast` | 重新解释类型的显式转换 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `remainder operator %` | 求余运算符（%） | 6 | [第 1 章](01-the-basics.md) |
| `removed, export` | 旧 export 模板机制已移除 | 161 | [第 14 章](14-history-and-compatibility.md) |
| `repetition, regex` | 正则表达式的重复匹配 | 80 | [第 7 章](07-strings-and-regular-expressions.md) |
| `replace()` | 替换 | 114 | [第 10 章](10-algorithms.md) |
| `replace()` › `string` | 替换 › 字符串替换 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `replace_if()` | 按谓词替换 | 114 | [第 10 章](10-algorithms.md) |
| `requirement, template` | 模板要求 | 63 | [第 5 章](05-templates.md) |
| `requirements, element` | 元素类型要求 | 98 | [第 9 章](09-containers.md) |
| `reserve()` | 预留容量 | 97 | [第 9 章](09-containers.md) |
| `resource` | 资源 | — | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `resource` › `acquisition RAII` | 资源 › 资源获取即初始化（RAII） | 118 | [第 11 章](11-utilities.md) |
| `resource` › `handle` | 资源 › 句柄 | 49, 119 | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `resource` › `leak` | 资源 › 泄漏 | 47, 54, 118 | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `resource` › `management` | 资源 › 管理 | 54, 117 | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `resource` › `safety` | 资源 › 安全 | 54 | [第 4 章](04-classes.md) |
| `rethrow` | 重新抛出异常 | 30 | [第 3 章](03-modularity.md) |
| `return` | 返回 | — | [第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `return` › `function value` | 返回 › 函数按值返回 | 52 | [第 4 章](04-classes.md) |
| `return` › `type, suffix` | 返回 › 后置返回类型 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `return` | return 语句 | — | [第 1 章](01-the-basics.md)、[第 10 章](10-algorithms.md) |
| `return` › `container` | return 语句 › 返回容器 | 109 | [第 10 章](10-algorithms.md) |
| `return` › `type, void` | return 语句 › void 返回类型 | 3 | [第 1 章](01-the-basics.md) |
| `returning results from task` | 从任务返回结果 | 144 | [第 13 章](13-concurrency.md) |
| `run-time error` | 运行时错误 | 27 | [第 3 章](03-modularity.md) |
| `rvalue` | 右值 | — | [第 4 章](04-classes.md) |
| `rvalue` › `reference` | 右值 › 引用 | 52 | [第 4 章](04-classes.md) |
| `rvalue` › `reference &&` | 右值 › 右值引用（&&） | 51 | [第 4 章](04-classes.md) |

## S

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\s, regex` | 空白字符（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `s, regex` | 空白字符记法（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\S, regex` | 非空白字符（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `safety, resource` | 资源安全 | 54 | [第 4 章](04-classes.md) |
| `scaling` | 缩放 | — | [第 1 章](01-the-basics.md) |
| `scaling` › `operator ∗=` | 缩放 › 乘法赋值运算符 | 7 | [第 1 章](01-the-basics.md) |
| `scaling` › `operator /=` | 缩放 › 除法赋值运算符 | 7 | [第 1 章](01-the-basics.md) |
| `scope` | 作用域 | — | [第 1 章](01-the-basics.md) |
| `scope` › `and lifetime` | 作用域 › 与生命周期的关系 | 8 | [第 1 章](01-the-basics.md) |
| `scope` › `class` | 作用域 › 类 | 8 | [第 1 章](01-the-basics.md) |
| `scope` › `local` | 作用域 › 局部 | 8 | [第 1 章](01-the-basics.md) |
| `scope` › `namespace` | 作用域 › 命名空间 | 8 | [第 1 章](01-the-basics.md) |
| `search, binary` | 二分查找 | 114 | [第 10 章](10-algorithms.md) |
| `second, pair member` | pair 的 second 成员 | 124 | [第 11 章](11-utilities.md) |
| `separate compilation` | 分离编译 | 24 | [第 3 章](03-modularity.md) |
| `sequence` | 序列 | 108 | [第 10 章](10-algorithms.md) |
| `sequence` › `half-open` | 序列 › 左闭右开 | 114 | [第 10 章](10-algorithms.md) |
| `set` | 有序集合 | 103 | [第 9 章](09-containers.md) |
| `<set>` | 有序集合头文件 | 73 | [第 6 章](06-library-overview.md) |
| `set_exception(), promise member` | promise 的 set_exception() 成员 | 147 | [第 13 章](13-concurrency.md) |
| `set_value(), promise member` | promise 的 set_value() 成员 | 147 | [第 13 章](13-concurrency.md) |
| `shared_ptr` | 共享所有权智能指针 | 118 | [第 11 章](11-utilities.md) |
| `sharing data task` | 任务间共享数据 | 144 | [第 13 章](13-concurrency.md) |
| `short-string optimization` | 短字符串优化 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `Simula` | Simula 语言 | 153 | [第 14 章](14-history-and-compatibility.md) |
| `sin()` | 正弦 | 134 | [第 12 章](12-numerics.md) |
| `sinh()` | 双曲正弦 | 134 | [第 12 章](12-numerics.md) |
| `size of type` | 类型大小 | 5 | [第 1 章](01-the-basics.md) |
| `size(), array` | array 的元素数量 | 122 | [第 11 章](11-utilities.md) |
| `sizeof` | 对象或类型的字节数 | 5 | [第 1 章](01-the-basics.md) |
| `sizeof()` | 查询类型大小 | 128 | [第 11 章](11-utilities.md) |
| `size_t` | 大小类型 | 67 | [第 5 章](05-templates.md) |
| `smart pointer` | 智能指针 | 118 | [第 11 章](11-utilities.md) |
| `sort()` | 排序 | 107, 114 | [第 10 章](10-algorithms.md) |
| `sort()` › `container` | 排序 › 容器 | 129 | [第 11 章](11-utilities.md) |
| `space, regex` | 空白字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `specialized container` | 专用容器 | 121 | [第 11 章](11-utilities.md) |
| `sqrt()` | 平方根 | 134 | [第 12 章](12-numerics.md) |
| `<sstream>` | 字符串流头文件 | 73 | [第 6 章](06-library-overview.md) |
| `standard` | 标准 | — | [第 1 章](01-the-basics.md)、[第 6 章](06-library-overview.md)、[第 9 章](09-containers.md)、[第 10 章](10-algorithms.md)、[第 12 章](12-numerics.md)、[第 14 章](14-history-and-compatibility.md) |
| `standard` › `ISO C++` | 标准 › ISO C++ 标准 | 2 | [第 1 章](01-the-basics.md) |
| `standard` › `library` | 标准 › 库 | 71 | [第 6 章](06-library-overview.md) |
| `standard` › `library algorithm` | 标准 › 库算法 | 114 | [第 10 章](10-algorithms.md) |
| `standard` › `library, C++` | 标准 › C++ 库 | 2 | [第 1 章](01-the-basics.md) |
| `standard` › `library, C with Classes` | 标准 › 带类的 C 的库 | 156 | [第 14 章](14-history-and-compatibility.md) |
| `standard` › `library, C++98` | 标准 › C++98 库 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `standard` › `library container` | 标准 › 库容器 | 103 | [第 9 章](09-containers.md) |
| `standard` › `library facilities` | 标准 › 库设施 | 72 | [第 6 章](06-library-overview.md) |
| `standard` › `library header` | 标准 › 库头文件 | 73 | [第 6 章](06-library-overview.md) |
| `standard` › `library std` | 标准 › std 标准库 | 72 | [第 6 章](06-library-overview.md) |
| `standard` › `mathematical functions` | 标准 › 数学函数 | 134 | [第 12 章](12-numerics.md) |
| `standardization, C++` | C++ 标准化 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `statement` | 语句 | — | [第 1 章](01-the-basics.md) |
| `statement` › `for` | 语句 › for 循环 | 10 | [第 1 章](01-the-basics.md) |
| `statement` › `if` | 语句 › if 条件语句 | 12 | [第 1 章](01-the-basics.md) |
| `statement` › `range for` | 语句 › 范围 for 循环 | 10 | [第 1 章](01-the-basics.md) |
| `statement` › `switch` | 语句 › switch 分支语句 | 13 | [第 1 章](01-the-basics.md) |
| `statement` › `while` | 语句 › while 循环 | 12 | [第 1 章](01-the-basics.md) |
| `static_assert` | 静态断言 | 138 | [第 12 章](12-numerics.md) |
| `static_assert` › `assertion` | 静态断言 › 断言 | 30 | [第 3 章](03-modularity.md) |
| `static_cast` | 静态类型转换 | 39, 161 | [第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `std` | 标准库命名空间 | 2 | [第 1 章](01-the-basics.md) |
| `std` › `namespace` | 标准库命名空间 › 命名空间 | 72 | [第 6 章](06-library-overview.md) |
| `std` › `standard library` | 标准库命名空间 › 标准库 | 72 | [第 6 章](06-library-overview.md) |
| `<stdexcept>` | 标准异常头文件 | 73 | [第 6 章](06-library-overview.md) |
| `STL` | 标准模板库 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `store` | 存储区 | — | [第 4 章](04-classes.md) |
| `store` › `dynamic` | 存储区 › 动态 | 37 | [第 4 章](04-classes.md) |
| `store` › `free` | 存储区 › 自由 | 37 | [第 4 章](04-classes.md) |
| `string` | 字符串 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `C-style` | 字符串 › C 风格 | 12 | [第 1 章](01-the-basics.md) |
| `string` › `literal "` | 字符串 › 字符串字面量（双引号） | 3 | [第 1 章](01-the-basics.md) |
| `string` › `literal, raw` | 字符串 › 原始字符串字面量 | 78 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `Unicode` | 字符串 › 统一码 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` | 字符串类型（std::string） | 75 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `[]` | 字符串类型（std::string） › 下标访问 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `==` | 字符串类型（std::string） › 相等比较 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `append +=` | 字符串类型（std::string） › 追加（+=） | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `assignment =` | 字符串类型（std::string） › 赋值（=） | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `concatenation +` | 字符串类型（std::string） › 拼接（+） | 75 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `implementation` | 字符串类型（std::string） › 实现 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `replace()` | 字符串类型（std::string） › 替换 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `string` › `substr()` | 字符串类型（std::string） › 子串 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `<string>` | 字符串头文件 | 73, 75 | [第 6 章](06-library-overview.md)、[第 7 章](07-strings-and-regular-expressions.md) |
| `subclass, superclass and` | 父类与子类 | 40 | [第 4 章](04-classes.md) |
| `substr(), string` | string 的子串操作 | 76 | [第 7 章](07-strings-and-regular-expressions.md) |
| `suffix return type` | 后置返回类型 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `superclass and subclass` | 父类与子类 | 40 | [第 4 章](04-classes.md) |
| `switch statement` | switch 语句 | 13 | [第 1 章](01-the-basics.md) |

## T

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `table, hash` | 散列表 | 102 | [第 9 章](09-containers.md) |
| `tag dispatch` | 标签分派 | 129 | [第 11 章](11-utilities.md) |
| `tanh()` | 双曲正切 | 134 | [第 12 章](12-numerics.md) |
| `task` | 任务 | — | [第 13 章](13-concurrency.md) |
| `task` › `and thread` | 任务 › 与线程的关系 | 142 | [第 13 章](13-concurrency.md) |
| `task` › `communication` | 任务 › 通信 | 147 | [第 13 章](13-concurrency.md) |
| `task` › `passing data to` | 任务 › 传入数据 | 143 | [第 13 章](13-concurrency.md) |
| `task` › `returning results from` | 任务 › 返回结果 | 144 | [第 13 章](13-concurrency.md) |
| `task` › `sharing data` | 任务 › 共享数据 | 144 | [第 13 章](13-concurrency.md) |
| `TC++PL` | 《C++ 程序设计语言》 | 154 | [第 14 章](14-history-and-compatibility.md) |
| `template` | 模板 | — | [第 5 章](05-templates.md)、[第 14 章](14-history-and-compatibility.md) |
| `template` › `arguments, >>` | 模板 › 嵌套模板实参的右尖括号（>>） | 159 | [第 14 章](14-history-and-compatibility.md) |
| `template` › `compilation model` | 模板 › 编译模型 | 68 | [第 5 章](05-templates.md) |
| `template` › `variadic` | 模板 › 可变参数 | 66 | [第 5 章](05-templates.md) |
| `template` | 模板 | 59 | [第 5 章](05-templates.md) |
| `template` › `class` | 模板 › 类 | 59 | [第 5 章](05-templates.md) |
| `template` › `extern` | 模板 › 显式实例化声明 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `template` › `function` | 模板 › 函数 | 62 | [第 5 章](05-templates.md) |
| `template` › `purpose` | 模板 › 用途 | 62 | [第 5 章](05-templates.md) |
| `template` › `requirement` | 模板 › 要求 | 63 | [第 5 章](05-templates.md) |
| `thread` | 线程 | — | [第 13 章](13-concurrency.md) |
| `thread` › `join()` | 线程 › 等待线程结束 | 142 | [第 13 章](13-concurrency.md) |
| `thread` › `packaged_task` | 线程 › 封装任务 | 149 | [第 13 章](13-concurrency.md) |
| `thread` › `task and` | 线程 › 与任务的关系 | 142 | [第 13 章](13-concurrency.md) |
| `<thread>` | 线程头文件 | 73, 142 | [第 6 章](06-library-overview.md)、[第 13 章](13-concurrency.md) |
| `thread_local` | 线程存储期说明符 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `time` | 时间 | 125 | [第 11 章](11-utilities.md) |
| `timeline, C++` | C++ 时间线 | 154 | [第 14 章](14-history-and-compatibility.md) |
| `time_point` | 时间点 | 125 | [第 11 章](11-utilities.md) |
| `timing, clock` | 时钟计时 | 146 | [第 13 章](13-concurrency.md) |
| `try` | 异常处理语句块 | — | [第 3 章](03-modularity.md)、[第 9 章](09-containers.md) |
| `try` › `block` | 异常处理语句块 › 语句块 | 28 | [第 3 章](03-modularity.md) |
| `try` › `block as function body` | 异常处理语句块 › 作为函数体的语句块 | 99 | [第 9 章](09-containers.md) |
| `tuple` | 元组 | 125 | [第 11 章](11-utilities.md) |
| `type` | 类型 | 5 | [第 1 章](01-the-basics.md) |
| `type` › `abstract` | 类型 › 抽象 | 39 | [第 4 章](04-classes.md) |
| `type` › `argument` | 类型 › 实参 | 61 | [第 5 章](05-templates.md) |
| `type` › `concrete` | 类型 › 具体 | 34 | [第 4 章](04-classes.md) |
| `type` › `conversion, explicit` | 类型 › 显式转换 | 39, 161 | [第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `type` › `function` | 类型 › 类型函数 | 128 | [第 11 章](11-utilities.md) |
| `type` › `fundamental` | 类型 › 基本 | 5 | [第 1 章](01-the-basics.md) |
| `type` › `parameterized` | 类型 › 参数化 | 59 | [第 5 章](05-templates.md) |
| `type` › `polymorphic` | 类型 › 多态 | 40 | [第 4 章](04-classes.md) |
| `type` › `predicate` | 类型 › 谓词 | 130 | [第 11 章](11-utilities.md) |
| `type` › `size of` | 类型 › 大小 | 5 | [第 1 章](01-the-basics.md) |
| `typename` | 类型名说明符 | 59, 110 | [第 5 章](05-templates.md)、[第 10 章](10-algorithms.md) |
| `<type_traits>` | 类型特征头文件 | 130 | [第 11 章](11-utilities.md) |
| `typing, duck` | 鸭子类型 | 68 | [第 5 章](05-templates.md) |

## U

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\u, regex` | 大写字母（正则表达式，原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\U, regex` | 非大写字母（正则表达式，原书记法） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `Unicode string` | 统一码字符串 | 77 | [第 7 章](07-strings-and-regular-expressions.md) |
| `uniform_int_distribution` | 均匀整数分布 | 136 | [第 12 章](12-numerics.md) |
| `uninitialized` | 未初始化 | 7 | [第 1 章](01-the-basics.md) |
| `unique_copy()` | 去除相邻重复项并拷贝 | 107, 114 | [第 10 章](10-algorithms.md) |
| `unique_lock` | 可控制的独占锁 | 144, 146 | [第 13 章](13-concurrency.md) |
| `unique_ptr` | 独占所有权智能指针 | 47, 118 | [第 4 章](04-classes.md)、[第 11 章](11-utilities.md) |
| `unordered_map` | 无序键值映射 | 102–103 | [第 9 章](09-containers.md) |
| `<unordered_map>` | 无序映射头文件 | 73 | [第 6 章](06-library-overview.md) |
| `unordered_multimap` | 允许重复键的无序映射 | 103 | [第 9 章](09-containers.md) |
| `unordered_multiset` | 允许重复值的无序集合 | 103 | [第 9 章](09-containers.md) |
| `unordered_set` | 无序集合 | 103 | [第 9 章](09-containers.md) |
| `unsigned` | 无符号类型 | 5 | [第 1 章](01-the-basics.md) |
| `upper, regex` | 大写字母字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `user-defined` | 用户定义 | — | [第 4 章](04-classes.md)、[第 14 章](14-history-and-compatibility.md) |
| `user-defined` › `literal` | 用户定义 › 字面量 | 159 | [第 14 章](14-history-and-compatibility.md) |
| `user-defined` › `operator` | 用户定义 › 运算符 | 36 | [第 4 章](04-classes.md) |
| `using alias` | using 类型别名 | 67 | [第 5 章](05-templates.md) |
| `usual arithmetic conversions` | 通常算术转换 | 6 | [第 1 章](01-the-basics.md) |
| `<utility>` | 通用工具头文件 | 73, 124–125 | [第 6 章](06-library-overview.md)、[第 11 章](11-utilities.md) |

## V

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `valarray` | 数值数组 | 138 | [第 12 章](12-numerics.md) |
| `<valarray>` | 数值数组头文件 | 138 | [第 12 章](12-numerics.md) |
| `value` | 值 | 5 | [第 1 章](01-the-basics.md) |
| `value` › `argument` | 值 › 实参 | 61 | [第 5 章](05-templates.md) |
| `value` › `key and` | 值 › 与键的关系 | 101 | [第 9 章](09-containers.md) |
| `value` › `mapped type` | 值 › 映射值类型 | 101 | [第 9 章](09-containers.md) |
| `value` › `return, function` | 值 › 函数按值返回 | 52 | [第 4 章](04-classes.md) |
| `value_type` | 元素值类型 | 67 | [第 5 章](05-templates.md) |
| `variable` | 变量 | 5 | [第 1 章](01-the-basics.md) |
| `variadic template` | 可变参数模板 | 66 | [第 5 章](05-templates.md) |
| `Vec` | 带范围检查的向量示例 | — | [第 9 章](09-containers.md) |
| `Vec` › `example` | 带范围检查的向量示例 › 示例 | 98 | [第 9 章](09-containers.md) |
| `Vec` › `range checking` | 带范围检查的向量示例 › 范围检查 | 98 | [第 9 章](09-containers.md) |
| `vector arithmetic` | 向量算术 | 138 | [第 12 章](12-numerics.md) |
| `vector` | 动态数组容器（std::vector） | 96, 103 | [第 9 章](09-containers.md) |
| `vector` › `array vs.` | 动态数组容器（std::vector） › 与 std::array 的比较 | 122 | [第 11 章](11-utilities.md) |
| `<vector>` | 动态数组容器头文件 | 73 | [第 6 章](06-library-overview.md) |
| `vector<bool>` | 布尔向量特化 | 121 | [第 11 章](11-utilities.md) |
| `virtual` | 虚函数说明符 | 39 | [第 4 章](04-classes.md) |
| `virtual` › `destructor` | 虚函数说明符 › 析构函数 | 44 | [第 4 章](04-classes.md) |
| `virtual` › `function, implementation of` | 虚函数说明符 › 虚函数的实现 | 42 | [第 4 章](04-classes.md) |
| `virtual` › `function table vtbl` | 虚函数说明符 › 虚函数表（vtbl） | 42 | [第 4 章](04-classes.md) |
| `virtual` › `pure` | 虚函数说明符 › 纯虚 | 39 | [第 4 章](04-classes.md) |
| `void` | 无值类型 | — | [第 1 章](01-the-basics.md)、[第 14 章](14-history-and-compatibility.md) |
| `void` › `∗` | 无值类型 › void* 指针 | 165 | [第 14 章](14-history-and-compatibility.md) |
| `void` › `∗assignment, difference from C` | 无值类型 › void* 指针赋值与 C 的差异 | 165 | [第 14 章](14-history-and-compatibility.md) |
| `void` › `return type` | 无值类型 › 返回类型 | 3 | [第 1 章](01-the-basics.md) |
| `vtbl, virtual function table` | 虚函数表（vtbl） | 42 | [第 4 章](04-classes.md) |

## W

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `w, regex` | 单词字符记法（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\w, regex` | 单词字符（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `\W, regex` | 非单词字符（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |
| `wait(), condition_variable` | condition_variable 的 wait() 成员 | 146 | [第 13 章](13-concurrency.md) |
| `WG21` | ISO C++ 标准化工作组 | 154 | [第 14 章](14-history-and-compatibility.md) |
| `while statement` | while 语句 | 12 | [第 1 章](01-the-basics.md) |

## X

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `X3J16` | ANSI C++ 标准化委员会 | 157 | [第 14 章](14-history-and-compatibility.md) |
| `xdigit, regex` | 十六进制数字字符类（正则表达式） | 81 | [第 7 章](07-strings-and-regular-expressions.md) |

## 原书索引说明

| 原词条 | 说明 |
|---|---|
| `deprecated C-style` 等 | 原索引采用作者建议的措辞；C++11、C++23 标准并未弃用 C 风格转换 |
| `.`、`blank` | 在默认 ECMAScript 语法中，点不匹配行终止字符；blank 表示水平空白，需与 space 区分 |
| `copyif()`，原书 174 页 | 原索引的印刷拼写；第 10 章的实际标准库算法是 `copy_if()`，原书 114 页 |
| `expr()`，原书 175 页 | 原索引的印刷拼写；第 12 章数学函数表列出的是 `exp(x)`，原书 134 页 |
| `make_unique()`，原书 120 页 | 本书处于 C++11 背景，此处是书中定义的辅助模板；`std::make_unique` 自 C++14 才进入标准库 |
| `concept`，原书 63 页 | 指模板的概念与要求；不能解释为 C++20 的 `concept` 语言机制 |
| `\l`、`\L`、`\u`、`\U`，原书 81 页 | 保留原书字符类记法。这些写法不能作为 C++11 默认 ECMAScript 正则语法的标准保证；小写、大写类别可用 `[[:lower:]]`、`[[:upper:]]` 表示 |
| 同名词条 | 原书用一般字体或代码字体区分概念、关键字和类型；中文列保留必要区分，重复行不合并 |
| `∗`、`ˆ`、`˜` | 保留原索引的印刷符号；编写 C++ 源码时相应使用 ASCII `*`、`^`、`~` |

## 出版介绍（PDF 第 193 页）

原页标题：“More Guides from the Inventor of C++”。
译为“C++ 创始人的其他指南”。
以下为原页对两本书的介绍。

| 书籍 | 原页介绍译文 | 出版信息 |
|---|---|---|
| *The C++ Programming Language, Fourth Edition* | 全面而详尽地介绍 C++ 语言，涵盖语言设施、抽象机制、标准库和关键设计技术。全书使用简洁的“纯 C++11”示例，说明语言的用法和程序设计方法。 | ISBN-13：978-0-321-56384-2；提供平装、精装和电子书 |
| *Programming: Principles and Practice Using C++* | 一本编程入门书，涵盖面向对象编程与泛型编程，并系统介绍 C++。全书从一开始就采用现代 C++ 编程技术，并通过 C++ 标准库简化编程任务。 | ISBN-13：978-0-321-54372-1 |

原页给出的更多信息和样章地址：
[informit.com/stroustrup](https://informit.com/stroustrup)。

## 完整性核对

已逐页读取原始提取文本，并按 PDF 两栏坐标恢复阅读顺序。
已核对全部 1,043 项的英文词条、父子关系、分组和原书页码，并完整保留原书索引。

前言、致谢、索引和出版介绍属于非编号的前后置材料，没有需要运行的程序。

| 分组 | 主词条 | 子词条 | 合计 |
|---|---:|---:|---:|
| Token | 50 | 28 | 78 |
| A | 38 | 22 | 60 |
| B | 20 | 5 | 25 |
| C | 73 | 74 | 147 |
| D | 37 | 20 | 57 |
| E | 23 | 16 | 39 |
| F | 24 | 21 | 45 |
| G | 9 | 0 | 9 |
| H | 10 | 7 | 17 |
| I | 34 | 24 | 58 |
| J | 1 | 0 | 1 |
| K | 2 | 0 | 2 |
| L | 24 | 22 | 46 |
| M | 32 | 9 | 41 |
| N | 22 | 10 | 32 |
| O | 15 | 38 | 53 |
| P | 26 | 15 | 41 |
| R | 32 | 66 | 98 |
| S | 48 | 41 | 89 |
| T | 20 | 28 | 48 |
| U | 19 | 2 | 21 |
| V | 14 | 14 | 28 |
| W | 6 | 0 | 6 |
| X | 2 | 0 | 2 |
| 合计 | 581 | 462 | 1043 |
