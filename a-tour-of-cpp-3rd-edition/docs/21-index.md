# 完整索引（Index）

| 项目 | 原书信息 |
|---|---|
| 来源 | Bjarne Stroustrup，A Tour of C++，第 3 版，Addison-Wesley |
| 出版背景 | 2022 年出版，版权页标注 © 2023；以 C++20 为背景 |
| 索引范围 | 原书 281–299 页；本地 PDF 第 294–312 页 |
| 完整数量 | 954 个主词条、977 个子词条，共 1,931 项 |
| 分组 | 符号与数字组，加 A–Z，共 27 组 |

> 知识有两种：我们自己了解某个主题，或知道去哪里找到有关它的信息。
> ——塞缪尔·约翰逊（Samuel Johnson，原书题辞）

遇到不认识的名称，可以在这张表里按英文或中文搜索，再点击“笔记章节”继续阅读。表格保留了原书的全部词条和排列顺序。
`›` 表示从大项继续细分，例如“数组 › 初始化”。同名词条仍分开列出，因为内建数组与 `std::array` 等名称可能指不同内容。

“原书页码”是原索引中的页码；`–` 连接起止页。
如果一项的页码写成 `—`，表示原书没有给它单独列页码，可以继续看它下面的细分项。
“笔记章节”直接链接到本项目文档，方便先读解释，再查原书。

英文列用代码字体标出原书中的代码名称，普通概念使用普通字体。
书中自己定义的示例类型也会出现在索引里，所以看到一个代码名称时，不要直接把它当作标准库类型。
索引帮助查找名称；这个名称具体做什么、在哪个版本加入、需要什么工具支持，见对应章节。

英文列保留原书拼写，便于对照原文。原书有些名称拼写错误，正确名称列在中文栏和文末说明中。
原书把两个 Vector 词条的页码排到了下一行，这里把页码放回了各自的词条。

## 符号与数字（Token）

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `!=` | 不等比较（!=） | — | [第 1 章](01-the-basics.md)、[第 12 章](12-containers.md) |
| `!=` › container | 不等比较（!=） › 容器 | 169 | [第 12 章](12-containers.md) |
| `!=` › not-equal operator | 不等比较（!=） › 不等运算符 | 7 | [第 1 章](01-the-basics.md) |
| `"` | 双引号 | — | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md) |
| `"` › literal operator | 双引号 › 字面量运算符 | 85 | [第 6 章](06-essential-operations.md) |
| `"` › string literal | 双引号 › 字符串字面量 | 3 | [第 1 章](01-the-basics.md) |
| `$`, `regex` | 结束位置标记（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `%` | 取模／求余 | — | [第 1 章](01-the-basics.md) |
| `%` › modulus operator | 取模／求余 › 取模运算符 | 7 | [第 1 章](01-the-basics.md) |
| `%` › remainder operator | 取模／求余 › 求余运算符 | 7 | [第 1 章](01-the-basics.md) |
| `%=`, operator | 求余赋值 | 7 | [第 1 章](01-the-basics.md) |
| `&` | 取地址／左值引用 | — | [第 1 章](01-the-basics.md) |
| `&` › address-of operator | 取地址／左值引用 › 取地址运算符 | 11 | [第 1 章](01-the-basics.md) |
| `&` › pointer | 取地址／左值引用 › 指针 | 11 | [第 1 章](01-the-basics.md) |
| `&` › reference to | 取地址／左值引用 › 引用声明 | 12 | [第 1 章](01-the-basics.md) |
| `&&`, rvalue reference | 右值引用（&&） | 77 | [第 6 章](06-essential-operations.md) |
| `’` | 单引号 | — | [第 1 章](01-the-basics.md) |
| `’` › `char` | 单引号 › char：字符类型 | 8 | [第 1 章](01-the-basics.md) |
| `’` › digit separator | 单引号 › 数字分隔符 | 6 | [第 1 章](01-the-basics.md) |
| `(`, `regex` | 分组起始符（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `()`, call operator | 调用运算符（()） | 94 | [第 7 章](07-templates.md) |
| `(?:` pattern | 非捕获分组模式（?:） | 134 | [第 10 章](10-strings-and-regular-expressions.md) |
| `)`, `regex` | 分组结束符（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `∗` | 星号：乘法、解引用或重复 | — | [第 1 章](01-the-basics.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 13 章](13-algorithms.md)、[第 16 章](16-utilities.md) |
| `∗` › contents-of operator | 星号：乘法、解引用或重复 › 解引用运算符 | 11 | [第 1 章](01-the-basics.md) |
| `∗` › iterator | 星号：乘法、解引用或重复 › 迭代器 | 179 | [第 13 章](13-algorithms.md) |
| `∗` › multiply operator | 星号：乘法、解引用或重复 › 乘法运算符 | 7 | [第 1 章](01-the-basics.md) |
| `∗` › operator | 星号：乘法、解引用或重复 › 运算符 | 220 | [第 16 章](16-utilities.md) |
| `∗` › pointer | 星号：乘法、解引用或重复 › 指针 | 11 | [第 1 章](01-the-basics.md) |
| `∗` › `regex` | 星号：乘法、解引用或重复 › 正则表达式 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `∗=`, scaling operator | 乘法赋值 | 7 | [第 1 章](01-the-basics.md) |
| `∗?` lazy | 非贪婪的零次或多次重复 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| `+` | 加号：加法或重复 | — | [第 1 章](01-the-basics.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 14 章](14-ranges.md) |
| `+` › iterator | 加号：加法或重复 › 迭代器 | 192 | [第 14 章](14-ranges.md) |
| `+` › plus operator | 加号：加法或重复 › 加法运算符 | 7 | [第 1 章](01-the-basics.md) |
| `+` › `regex` | 加号：加法或重复 › 正则表达式 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `+` › `string` concatenation | 加号：加法或重复 › 字符串拼接 | 125 | [第 10 章](10-strings-and-regular-expressions.md) |
| `++` | 递增（++） | — | [第 1 章](01-the-basics.md)、[第 13 章](13-algorithms.md)、[第 14 章](14-ranges.md) |
| `++` › increment operator | 递增（++） › 递增运算符 | 7 | [第 1 章](01-the-basics.md) |
| `++` › iterator | 递增（++） › 迭代器 | 179, 192 | [第 13 章](13-algorithms.md)、[第 14 章](14-ranges.md) |
| `+=` | 加法／追加赋值 | — | [第 1 章](01-the-basics.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 14 章](14-ranges.md) |
| `+=` › iterator | 加法／追加赋值 › 迭代器 | 192 | [第 14 章](14-ranges.md) |
| `+=` › operator | 加法／追加赋值 › 运算符 | 7 | [第 1 章](01-the-basics.md) |
| `+=` › `string` append | 加法／追加赋值 › 字符串追加 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `+?` lazy | 非贪婪的一次或多次重复 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| `-` | 减号 | — | [第 1 章](01-the-basics.md)、[第 14 章](14-ranges.md) |
| `-` › iterator | 减号 › 迭代器 | 192 | [第 14 章](14-ranges.md) |
| `-` › minus operator | 减号 › 减法运算符 | 7 | [第 1 章](01-the-basics.md) |
| `--` | 递减（--） | — | [第 1 章](01-the-basics.md)、[第 14 章](14-ranges.md) |
| `--` › decrement operator | 递减（--） › 递减运算符 | 7 | [第 1 章](01-the-basics.md) |
| `--` › iterator | 递减（--） › 迭代器 | 192 | [第 14 章](14-ranges.md) |
| `-=`, iterator | 迭代器的减法赋值（-=） | 192 | [第 14 章](14-ranges.md) |
| `->` | 箭头符号（-&gt;） | — | [第 2 章](02-user-defined-types.md)、[第 3 章](03-modularity.md)、[第 16 章](16-utilities.md) |
| `->` › member access | 箭头符号（-&gt;） › 成员访问 | 23 | [第 2 章](02-user-defined-types.md) |
| `->` › operator | 箭头符号（-&gt;） › 运算符 | 220 | [第 16 章](16-utilities.md) |
| `->` › `return` type | 箭头符号（-&gt;） › 返回类型 | 40 | [第 3 章](03-modularity.md) |
| `.` | 点号：成员访问／正则匹配 | — | [第 2 章](02-user-defined-types.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| `.` › member access | 点号：成员访问／正则匹配 › 成员访问 | 23 | [第 2 章](02-user-defined-types.md) |
| `.` › `regex` | 点号：成员访问／正则匹配 › 正则表达式 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `...`, variadic `template` | 可变参数模板（...） | 114 | [第 8 章](08-concepts-and-generic-programming.md) |
| `/`, divide operator | 除法运算符（/） | 7 | [第 1 章](01-the-basics.md) |
| `//` comment | // 行注释 | 2 | [第 1 章](01-the-basics.md) |
| `/=`, scaling operator | 除法赋值 | 7 | [第 1 章](01-the-basics.md) |
| `: public` | 公有继承声明 | 61 | [第 5 章](05-classes.md) |
| `<<` | 左移／输出符号（&lt;&lt;） | — | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md)、[第 11 章](11-input-and-output.md) |
| `<<` › output operator | 左移／输出符号（&lt;&lt;） › 输出运算符 | 3, 84 | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md) |
| `<<` › output `ostream` | 左移／输出符号（&lt;&lt;） › 向 ostream 输出 | 138 | [第 11 章](11-input-and-output.md) |
| `<=` | 小于等于（&lt;=） | — | [第 1 章](01-the-basics.md)、[第 12 章](12-containers.md) |
| `<=` › container | 小于等于（&lt;=） › 容器 | 169 | [第 12 章](12-containers.md) |
| `<=` › less-than-or-equal operator | 小于等于（&lt;=） › 小于等于运算符 | 7 | [第 1 章](01-the-basics.md) |
| `<=>` | 三路比较（&lt;=&gt;） | — | [第 6 章](06-essential-operations.md)、[第 12 章](12-containers.md) |
| `<=>` › container | 三路比较（&lt;=&gt;） › 容器 | 169 | [第 12 章](12-containers.md) |
| `<=>` › spaceship operator | 三路比较（&lt;=&gt;） › 三路比较运算符 | 81 | [第 6 章](06-essential-operations.md) |
| `<` | 小于（&lt;） | — | [第 1 章](01-the-basics.md)、[第 12 章](12-containers.md) |
| `<` › container | 小于（&lt;） › 容器 | 169 | [第 12 章](12-containers.md) |
| `<` › less-than operator | 小于（&lt;） › 小于运算符 | 7 | [第 1 章](01-the-basics.md) |
| `=` | 赋值／初始化 | — | [第 1 章](01-the-basics.md)、[第 5 章](05-classes.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 12 章](12-containers.md) |
| `=` › `0` | 赋值／初始化 › 零 | 60 | [第 5 章](05-classes.md) |
| `=` › and `==` | 赋值／初始化 › 与相等比较的关系 | 7 | [第 1 章](01-the-basics.md) |
| `=` › assignment | 赋值／初始化 › 赋值 | 17 | [第 1 章](01-the-basics.md) |
| `=` › `auto` | 赋值／初始化 › 自动推导类型 | 8 | [第 1 章](01-the-basics.md) |
| `=` › container | 赋值／初始化 › 容器 | 169 | [第 12 章](12-containers.md) |
| `=` › default | 赋值／初始化 › 默认定义 | 56 | [第 5 章](05-classes.md) |
| `=` › initializer | 赋值／初始化 › 初始化器 | 7 | [第 1 章](01-the-basics.md) |
| `=` › initializer narrowing | 赋值／初始化 › 初始化器中的窄化转换 | 8 | [第 1 章](01-the-basics.md) |
| `=` › `string` assignment | 赋值／初始化 › 字符串赋值 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `==` | 相等比较 | — | [第 1 章](01-the-basics.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 12 章](12-containers.md)、[第 14 章](14-ranges.md) |
| `==` › `=` and | 相等比较 › 与赋值／初始化的关系 | 7 | [第 1 章](01-the-basics.md) |
| `==` › container | 相等比较 › 容器 | 169 | [第 12 章](12-containers.md) |
| `==` › equal operator | 相等比较 › 相等运算符 | 7 | [第 1 章](01-the-basics.md) |
| `==` › iterator | 相等比较 › 迭代器 | 192 | [第 14 章](14-ranges.md) |
| `==` › `string` | 相等比较 › std::string：字符串类型 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `>` | 大于（&gt;） | — | [第 1 章](01-the-basics.md)、[第 12 章](12-containers.md) |
| `>` › container | 大于（&gt;） › 容器 | 169 | [第 12 章](12-containers.md) |
| `>` › greater-than operator | 大于（&gt;） › 大于运算符 | 7 | [第 1 章](01-the-basics.md) |
| `>=` | 大于等于（&gt;=） | — | [第 1 章](01-the-basics.md)、[第 12 章](12-containers.md) |
| `>=` › container | 大于等于（&gt;=） › 容器 | 169 | [第 12 章](12-containers.md) |
| `>=` › greater-than-or-equal operator | 大于等于（&gt;=） › 大于等于运算符 | 7 | [第 1 章](01-the-basics.md) |
| `>>` | 右移／输入符号（&gt;&gt;） | — | [第 6 章](06-essential-operations.md)、[第 11 章](11-input-and-output.md) |
| `>>` › input `istream` | 右移／输入符号（&gt;&gt;） › 从 istream 输入 | 139 | [第 11 章](11-input-and-output.md) |
| `>>` › input operator | 右移／输入符号（&gt;&gt;） › 输入运算符 | 84 | [第 6 章](06-essential-operations.md) |
| `?`, `regex` | 可选标记（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `?:` operator | 条件运算符（?:） | 82 | [第 6 章](06-essential-operations.md) |
| `??` lazy | 非贪婪的可选匹配 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| `[`, `regex` | 字符集合起始符（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `[&]` | 默认按引用捕获（\[&\]） | 95 | [第 7 章](07-templates.md) |
| `[=]` | 默认按值捕获（\[=\]） | 95 | [第 7 章](07-templates.md) |
| `[[]]` attribute syntax | 属性语法（\[\[...\]\]） | 263 | [第 19 章](19-history-and-compatibility.md) |
| `[]` | 下标／数组声明 | — | [第 1 章](01-the-basics.md)、[第 2 章](02-user-defined-types.md)、[第 3 章](03-modularity.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 12 章](12-containers.md)、[第 14 章](14-ranges.md)、[第 15 章](15-pointers-and-containers.md) |
| `[]` › array | 下标／数组声明 › 内建数组 | 11 | [第 1 章](01-the-basics.md) |
| `[]` › `array` | 下标／数组声明 › std::array：定长数组容器 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `[]` › `auto` | 下标／数组声明 › 自动推导类型 | 41 | [第 3 章](03-modularity.md) |
| `[]` › iterator | 下标／数组声明 › 迭代器 | 192 | [第 14 章](14-ranges.md) |
| `[]` › `string` | 下标／数组声明 › std::string：字符串类型 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `[]` › subscript operator | 下标／数组声明 › 下标运算符 | 25 | [第 2 章](02-user-defined-types.md) |
| `[]` › subscripting | 下标／数组声明 › 下标访问 | 169 | [第 12 章](12-containers.md) |
| `\`, backslash | 反斜杠 | 3 | [第 1 章](01-the-basics.md) |
| `]`, `regex` | 字符集合结束符（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `ˆ`, `regex` | 起始位置标记（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `{`, `regex` | 重复次数起始符（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `{}` | 语句分组／列表初始化 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-input-and-output.md) |
| `{}` › `format()` argument | 语句分组／列表初始化 › format() 的参数 | 144 | [第 11 章](11-input-and-output.md) |
| `{}` › grouping | 语句分组／列表初始化 › 分组 | 2 | [第 1 章](01-the-basics.md) |
| `{}` › initializer | 语句分组／列表初始化 › 初始化器 | 8 | [第 1 章](01-the-basics.md) |
| `{}?` lazy | 非贪婪的指定次数重复 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\|` | 竖线：管道／正则选择 | — | [第 10 章](10-strings-and-regular-expressions.md)、[第 14 章](14-ranges.md) |
| `\|` › pipeline | 竖线：管道／正则选择 › 管道 | 188 | [第 14 章](14-ranges.md) |
| `\|` › `regex` | 竖线：管道／正则选择 › 正则表达式 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `}`, `regex` | 重复次数结束符（正则表达式） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `˜`, destructor | 析构函数标记 | 57 | [第 5 章](05-classes.md) |
| `0` | 零 | — | [第 1 章](01-the-basics.md)、[第 5 章](05-classes.md) |
| `0` › `=` | 零 › 赋值／初始化 | 60 | [第 5 章](05-classes.md) |
| `0` › `nullptr NULL` | 零 › nullptr 与 NULL | 14 | [第 1 章](01-the-basics.md) |

## A

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `:%A`, `format()` | format() 的星期全名格式（:%A） | 146 | [第 11 章](11-input-and-output.md) |
| `abort()` | abort()：异常终止程序 | 225 | [第 16 章](16-utilities.md) |
| `abs()` | 绝对值 | 228 | [第 17 章](17-numerics.md) |
| abstract `class` | 抽象类 | 60 | [第 5 章](05-classes.md) |
| access | 访问 | — | [第 2 章](02-user-defined-types.md) |
| access › `.`, member | 访问 › 用点号访问成员（.） | 23 | [第 2 章](02-user-defined-types.md) |
| access › `->`, member | 访问 › 用箭头访问成员（-&gt;） | 23 | [第 2 章](02-user-defined-types.md) |
| `accumulate()` | 累加 | 229 | [第 17 章](17-numerics.md) |
| acquisition RAII, resource | 资源获取即初始化（RAII） | 197 | [第 15 章](15-pointers-and-containers.md) |
| Ada | Ada（示例中的姓名） | 208 | [第 15 章](15-pointers-and-containers.md) |
| adaptor | 适配器 | — | [第 14 章](14-ranges.md)、[第 16 章](16-utilities.md) |
| adaptor › function | 适配器 › 函数 | 216 | [第 16 章](16-utilities.md) |
| adaptor › lambda as | 适配器 › lambda 用作适配器 | 216 | [第 16 章](16-utilities.md) |
| adaptor › `range` | 适配器 › 范围 | 187 | [第 14 章](14-ranges.md) |
| address, memory | 内存地址 | 16 | [第 1 章](01-the-basics.md) |
| address-of operator `&` | 取地址运算符（&） | 11 | [第 1 章](01-the-basics.md) |
| `adjacent_difference()` | 相邻差分 | 229 | [第 17 章](17-numerics.md) |
| aims, C++11 | C++11 的目标 | 261 | [第 19 章](19-history-and-compatibility.md) |
| Alexander Fraser | Alexander Fraser（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| algorithm | 算法 | 173 | [第 13 章](13-algorithms.md) |
| algorithm › container | 算法 › 容器 | 175 | [第 13 章](13-algorithms.md) |
| algorithm › lifting | 算法 › 提升抽象层次 | 113 | [第 8 章](08-concepts-and-generic-programming.md) |
| algorithm › numerical | 算法 › 数值 | 229 | [第 17 章](17-numerics.md) |
| algorithm › parallel | 算法 › 并行 | 183 | [第 13 章](13-algorithms.md) |
| algorithm › standard library | 算法 › 标准库 | 181 | [第 13 章](13-algorithms.md) |
| `<algorithm>` | 算法头文件 | 123, 182 | [第 9 章](09-library-overview.md)、[第 13 章](13-algorithms.md) |
| alias | 别名 | — | [第 7 章](07-templates.md)、[第 17 章](17-numerics.md) |
| alias › `template` | 别名 › 模板 | 100 | [第 7 章](07-templates.md) |
| alias › type | 别名 › 类型 | 234 | [第 17 章](17-numerics.md) |
| alias › `using` | 别名 › using：别名、声明或指令 | 100 | [第 7 章](07-templates.md) |
| `alignas` | 对齐说明 | 263 | [第 19 章](19-history-and-compatibility.md) |
| `alignof` | 查询对齐要求 | 263 | [第 19 章](19-history-and-compatibility.md) |
| allocation | 分配 | 57 | [第 5 章](05-classes.md) |
| allocator `new`, container | 容器的 allocator 与 new | 167 | [第 12 章](12-containers.md) |
| almost container | 类似容器的类型 | 201 | [第 15 章](15-pointers-and-containers.md) |
| `alnum`, `regex` | 字母或数字字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `alpha`, `regex` | 字母字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `[[:alpha:]]` letter | 字母字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| alternatives, error handling | 错误处理的替代方式 | 47 | [第 4 章](04-error-handling.md) |
| Annemarie | Annemarie（示例中的姓名） | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| ANSI C++ | ANSI C++ 标准 | 260 | [第 19 章](19-history-and-compatibility.md) |
| `any` | any：保存任意可拷贝类型的值 | 211 | [第 15 章](15-pointers-and-containers.md) |
| Anya | Anya（示例中的姓名） | 208 | [第 15 章](15-pointers-and-containers.md) |
| append `+=`, `string` | 字符串追加（+=） | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| argument | 实参 | — | [第 3 章](03-modularity.md)、[第 6 章](06-essential-operations.md)、[第 7 章](07-templates.md)、[第 8 章](08-concepts-and-generic-programming.md)、[第 11 章](11-input-and-output.md) |
| argument › `{}`, `format()` | 实参 › format() 的替换字段（{}） | 144 | [第 11 章](11-input-and-output.md) |
| argument › constrained | 实参 › 受约束 | 89 | [第 7 章](07-templates.md) |
| argument › constrained `template` | 实参 › 受约束的模板实参 | 90 | [第 7 章](07-templates.md) |
| argument › default function | 实参 › 默认函数实参 | 38 | [第 3 章](03-modularity.md) |
| argument › default `template` | 实参 › 默认模板实参 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| argument › function | 实参 › 函数 | 37 | [第 3 章](03-modularity.md) |
| argument › lambda as | 实参 › lambda 用作实参 | 96 | [第 7 章](07-templates.md) |
| argument › order, `format()` | 实参 › format() 的参数顺序 | 145 | [第 11 章](11-input-and-output.md) |
| argument › passing, function | 实参 › 函数实参传递 | 72 | [第 6 章](06-essential-operations.md) |
| argument › type | 实参 › 类型 | 90 | [第 7 章](07-templates.md) |
| argument › value | 实参 › 值 | 90 | [第 7 章](07-templates.md) |
| arithmetic | 算术 | — | [第 1 章](01-the-basics.md)、[第 17 章](17-numerics.md) |
| arithmetic › conversions, usual | 算术 › 通常算术转换 | 7 | [第 1 章](01-the-basics.md) |
| arithmetic › operator | 算术 › 运算符 | 7 | [第 1 章](01-the-basics.md) |
| arithmetic › vector | 算术 › 向量 | 233 | [第 17 章](17-numerics.md) |
| `Arithmetic` example | Arithmetic 示例 | 108, 219 | [第 8 章](08-concepts-and-generic-programming.md)、[第 16 章](16-utilities.md) |
| ARM | 《C++ 注释参考手册》 | 260 | [第 19 章](19-history-and-compatibility.md) |
| array | 内建数组 | — | [第 1 章](01-the-basics.md)、[第 15 章](15-pointers-and-containers.md) |
| array › `[]` | 内建数组 › 下标／数组声明 | 11 | [第 1 章](01-the-basics.md) |
| array › `array` vs. | 内建数组 › 与 std::array 的比较 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `array` | std::array：定长数组容器 | 202 | [第 15 章](15-pointers-and-containers.md) |
| `array` › `[]` | std::array：定长数组容器 › 下标／数组声明 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `array` › `data()` | std::array：定长数组容器 › 底层数据指针 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `array` › initialize | std::array：定长数组容器 › 初始化 | 202 | [第 15 章](15-pointers-and-containers.md) |
| `array` › `size()` | std::array：定长数组容器 › 元素数量 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `array` › vs. array | std::array：定长数组容器 › 与内建数组的比较 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `array` › vs. `vector` | std::array：定长数组容器 › 与 std::vector 的比较 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `<array>` | 数组容器头文件 | 123 | [第 9 章](09-library-overview.md) |
| `asin()` | 反正弦 | 228 | [第 17 章](17-numerics.md) |
| assembler | 汇编语言 | 257 | [第 19 章](19-history-and-compatibility.md) |
| `assert()`, assertion | assert() 断言 | 49 | [第 4 章](04-error-handling.md) |
| assertion | 断言 | — | [第 4 章](04-error-handling.md) |
| assertion › `assert()` | 断言 › assert()：运行时断言 | 49 | [第 4 章](04-error-handling.md) |
| assertion › `expect()` | 断言 › expect()：书中断言示例函数 | 48 | [第 4 章](04-error-handling.md) |
| assertion › `static_assert` | 断言 › 静态断言 | 50 | [第 4 章](04-error-handling.md) |
| `assignable_from`, concept | assignable\_from：可从指定类型赋值的概念 | 190 | [第 14 章](14-ranges.md) |
| assignment | 赋值 | — | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| assignment › `=` | 赋值 › 赋值／初始化 | 17 | [第 1 章](01-the-basics.md) |
| assignment › `=`, `string` | 赋值 › 字符串赋值 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| assignment › copy | 赋值 › 拷贝 | 72, 75 | [第 6 章](06-essential-operations.md) |
| assignment › initialization and | 赋值 › 与初始化的关系 | 18 | [第 1 章](01-the-basics.md) |
| assignment › move | 赋值 › 移动 | 72, 78 | [第 6 章](06-essential-operations.md) |
| assignment-to-string-literal, removed | 字符串字面量到 char* 的隐式转换：已移除 | 267 | [第 19 章](19-history-and-compatibility.md) |
| associate type | 关联类型（原文 associate type） | 222 | [第 16 章](16-utilities.md) |
| associative array – see `map` | 关联数组；参见 map | — | [第 12 章](12-containers.md) |
| `async()` launch | 异步启动 | 247 | [第 18 章](18-concurrency.md) |
| `at()` | 带边界检查的元素访问 | 161 | [第 12 章](12-containers.md) |
| `atan()` | 反正切 | 228 | [第 17 章](17-numerics.md) |
| `atan2()` | 根据两个分量计算反正切 | 228 | [第 17 章](17-numerics.md) |
| `atexit()` | atexit()：登记正常终止时的处理函数 | 225 | [第 16 章](16-utilities.md) |
| `atomic` | atomic：原子类型 | 243 | [第 18 章](18-concurrency.md) |
| AT&T Bell Laboratories | AT&T 贝尔实验室 | 260 | [第 19 章](19-history-and-compatibility.md) |
| attribute | 属性 | — | [第 7 章](07-templates.md)、[第 19 章](19-history-and-compatibility.md) |
| attribute › `[[carries_dependency]]` | 属性 › \[\[carries\_dependency\]\]：标记依赖传递 | 263 | [第 19 章](19-history-and-compatibility.md) |
| attribute › `[[deprecated]]` | 属性 › \[\[deprecated\]\]：标记不再推荐的实体 | 264 | [第 19 章](19-history-and-compatibility.md) |
| attribute › `[[fallthrough]]` | 属性 › \[\[fallthrough\]\]：标记有意贯穿分支 | 264 | [第 19 章](19-history-and-compatibility.md) |
| attribute › `[[likely]]` | 属性 › \[\[likely\]\]：较可能执行的分支 | 265 | [第 19 章](19-history-and-compatibility.md) |
| attribute › `[[maybe_unused]]` | 属性 › \[\[maybe\_unused\]\]：允许未使用的实体 | 264 | [第 19 章](19-history-and-compatibility.md) |
| attribute › `[[nodiscard]]` | 属性 › \[\[nodiscard\]\]：提示不应丢弃结果 | 98, 264 | [第 7 章](07-templates.md)、[第 19 章](19-history-and-compatibility.md) |
| attribute › `[[noreturn]]` | 属性 › \[\[noreturn\]\]：函数不会正常返回 | 263 | [第 19 章](19-history-and-compatibility.md) |
| attribute › `[[no_unique_address]]` | 属性 › \[\[no\_unique\_address\]\]：允许成员复用存储位置 | 265 | [第 19 章](19-history-and-compatibility.md) |
| attribute › syntax, `[[]]` | 属性 › 属性语法（\[\[...\]\]） | 263 | [第 19 章](19-history-and-compatibility.md) |
| attribute › `[[unlikely]]` | 属性 › \[\[unlikely\]\]：较不可能执行的分支 | 265 | [第 19 章](19-history-and-compatibility.md) |
| `auto` | 自动推导类型 | — | [第 1 章](01-the-basics.md)、[第 3 章](03-modularity.md)、[第 8 章](08-concepts-and-generic-programming.md) |
| `auto` › `[]` | 自动推导类型 › 下标／数组声明 | 41 | [第 3 章](03-modularity.md) |
| `auto` › `=` | 自动推导类型 › 赋值／初始化 | 8 | [第 1 章](01-the-basics.md) |
| `auto` › `concept` and | 自动推导类型 › 与概念的关系 | 110 | [第 8 章](08-concepts-and-generic-programming.md) |
| `auto` › `return` type | 自动推导类型 › 返回类型 | 40 | [第 3 章](03-modularity.md) |
| `auto_ptr`, removed | auto\_ptr：已移除的智能指针 | 267 | [第 19 章](19-history-and-compatibility.md) |

## B

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `:%B`, `format()` | format() 的月份全名格式（:%B） | 146 | [第 11 章](11-input-and-output.md) |
| `:b`, `format()` | format() 的二进制整数格式（:b） | 145 | [第 11 章](11-input-and-output.md) |
| `back_inserter()` | 尾部插入迭代器 | 175 | [第 13 章](13-algorithms.md) |
| backslash `\` | 反斜杠 | 3 | [第 1 章](01-the-basics.md) |
| `bad_variant_access` | bad\_variant\_access：variant 访问异常 | 210 | [第 15 章](15-pointers-and-containers.md) |
| base | 基类 | — | [第 5 章](05-classes.md) |
| base › and derived `class` | 基类 › 基类与派生类 | 61 | [第 5 章](05-classes.md) |
| base › destructor for | 基类 › 基类的析构函数 | 65 | [第 5 章](05-classes.md) |
| `basic_string` | 基本字符串模板 | 128 | [第 10 章](10-strings-and-regular-expressions.md) |
| BCPL | BCPL 语言 | 269 | [第 19 章](19-history-and-compatibility.md) |
| `begin()` | 起始迭代器 | 83, 163, 169, 175 | [第 6 章](06-essential-operations.md)、[第 12 章](12-containers.md)、[第 13 章](13-algorithms.md) |
| beginner, book for | 适合初学者的书籍 | 1 | [第 1 章](01-the-basics.md) |
| Bell Laboratories, AT&T | AT&T 贝尔实验室 | 260 | [第 19 章](19-history-and-compatibility.md) |
| `beta()` | beta()：贝塔函数 | 228 | [第 17 章](17-numerics.md) |
| bibliography | 参考文献 | 271 | [第 19 章](19-history-and-compatibility.md) |
| `bidirectional_iterator`, concept | bidirectional\_iterator：双向迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| `bidirectional_range`, concept | bidirectional\_range：双向范围概念 | 193 | [第 14 章](14-ranges.md) |
| binary search | 二分查找 | 182 | [第 13 章](13-algorithms.md) |
| binding, structured | 结构化绑定 | 41 | [第 3 章](03-modularity.md) |
| bit manipulation | 位操作 | 224 | [第 16 章](16-utilities.md) |
| `bit_cast` | bit\_cast：按位表示转换 | 224 | [第 16 章](16-utilities.md) |
| bit-field, `bitset` and | 位域与 bitset | 204 | [第 15 章](15-pointers-and-containers.md) |
| `bitset` | 固定位数的位集合 | 204 | [第 15 章](15-pointers-and-containers.md) |
| `bitset` › and bit-field | 固定位数的位集合 › 与位域的关系 | 204 | [第 15 章](15-pointers-and-containers.md) |
| `bitset` › and `enum` | 固定位数的位集合 › 与枚举的关系 | 204 | [第 15 章](15-pointers-and-containers.md) |
| `blank`, `regex` | 水平空白字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| block | 语句块 | — | [第 4 章](04-error-handling.md)、[第 12 章](12-containers.md) |
| block › as function body, `try` | 语句块 › 以 try 语句块作为函数体 | 161 | [第 12 章](12-containers.md) |
| block › `try` | 语句块 › 异常处理语句块 | 44 | [第 4 章](04-error-handling.md) |
| body, function | 函数体 | 2 | [第 1 章](01-the-basics.md) |
| book for beginner | 适合初学者的书籍 | 1 | [第 1 章](01-the-basics.md) |
| `bool` | bool：布尔类型 | 6 | [第 1 章](01-the-basics.md) |
| `Boolean`, concept | Boolean：书中布尔概念示例 | 191 | [第 14 章](14-ranges.md) |
| `bounded_range`, concept | 原索引概念名；正文为 common\_range | 193 | [第 14 章](14-ranges.md) |
| `break` | 退出循环或 switch | 15 | [第 1 章](01-the-basics.md) |
| Brian Kernighan | Brian Kernighan（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| buffer overrun | 缓冲区越界 | 200 | [第 15 章](15-pointers-and-containers.md) |
| built-in type | 内建类型 | 21 | [第 2 章](02-user-defined-types.md) |
| byte, `std::byte` | 字节类型 std::byte | 224 | [第 16 章](16-utilities.md) |

## C

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| C | C 语言 | 257 | [第 19 章](19-history-and-compatibility.md) |
| C › and C++ compatibility | C 语言 › 与 C++ 的兼容性 | 268 | [第 19 章](19-history-and-compatibility.md) |
| C › Classic | C 语言 › 经典 C | 269 | [第 19 章](19-history-and-compatibility.md) |
| C › difference from | C 语言 › 与 C++ 的差异 | 268 | [第 19 章](19-history-and-compatibility.md) |
| C › K&R | C 语言 › Kernighan 与 Ritchie 的 C | 269 | [第 19 章](19-history-and-compatibility.md) |
| C › style | C 语言 › 风格 | 269 | [第 19 章](19-history-and-compatibility.md) |
| C › with Classes | C 语言 › 带类的 C | 256 | [第 19 章](19-history-and-compatibility.md) |
| C › with Classes language features | C 语言 › 带类的 C 的语言特性 | 258 | [第 19 章](19-history-and-compatibility.md) |
| C › with Classes standard library | C 语言 › 带类的 C 的标准库 | 259 | [第 19 章](19-history-and-compatibility.md) |
| C++ | C++ 语言 | — | [第 1 章](01-the-basics.md)、[第 19 章](19-history-and-compatibility.md) |
| C++ › ANSI | C++ 语言 › 美国国家标准协会 | 260 | [第 19 章](19-history-and-compatibility.md) |
| C++ › compatibility, C and | C++ 语言 › 与 C 的兼容性 | 268 | [第 19 章](19-history-and-compatibility.md) |
| C++ › Core Guidelines | C++ 语言 › C++ 核心指南（Core Guidelines） | 262 | [第 19 章](19-history-and-compatibility.md) |
| C++ › core language | C++ 语言 › 核心语言 | 2 | [第 1 章](01-the-basics.md) |
| C++ › evolution | C++ 语言 › 演进 | 256 | [第 19 章](19-history-and-compatibility.md) |
| C++ › history | C++ 语言 › 历史 | 255 | [第 19 章](19-history-and-compatibility.md) |
| C++ › ISO | C++ 语言 › 国际标准化组织 | 260 | [第 19 章](19-history-and-compatibility.md) |
| C++ › meaning | C++ 语言 › 含义 | 257 | [第 19 章](19-history-and-compatibility.md) |
| C++ › model | C++ 语言 › 模型 | 262 | [第 19 章](19-history-and-compatibility.md) |
| C++ › modern | C++ 语言 › 现代 C++ | 262 | [第 19 章](19-history-and-compatibility.md) |
| C++ › pronunciation | C++ 语言 › 读法 | 257 | [第 19 章](19-history-and-compatibility.md) |
| C++ › standard, ISO | C++ 语言 › ISO 标准 | 2 | [第 1 章](01-the-basics.md) |
| C++ › standard library | C++ 语言 › 标准库 | 2 | [第 1 章](01-the-basics.md) |
| C++ › standardization | C++ 语言 › 标准化 | 260 | [第 19 章](19-history-and-compatibility.md) |
| C++ › style | C++ 语言 › 风格 | 269 | [第 19 章](19-history-and-compatibility.md) |
| C++ › timeline | C++ 语言 › 时间线 | 256 | [第 19 章](19-history-and-compatibility.md) |
| C++ › use | C++ 语言 › 使用 | 262 | [第 19 章](19-history-and-compatibility.md) |
| C++ › users, number of | C++ 语言 › 用户数量 | 262 | [第 19 章](19-history-and-compatibility.md) |
| C++03 | C++03 标准 | 260 | [第 19 章](19-history-and-compatibility.md) |
| C++0x, C++11 | C++0x 与 C++11 | 257, 260 | [第 19 章](19-history-and-compatibility.md) |
| C++11 | C++11 标准 | — | [第 19 章](19-history-and-compatibility.md) |
| C++11 › aims | C++11 标准 › 目标 | 261 | [第 19 章](19-history-and-compatibility.md) |
| C++11 › C++0x | C++11 标准 › 制定阶段的名称（C++0x） | 257, 260 | [第 19 章](19-history-and-compatibility.md) |
| C++11 › language features | C++11 标准 › 语言特性 | 263 | [第 19 章](19-history-and-compatibility.md) |
| C++11 › library components | C++11 标准 › 库组件 | 265 | [第 19 章](19-history-and-compatibility.md) |
| C++14 | C++14 标准 | 261 | [第 19 章](19-history-and-compatibility.md) |
| C++14 › language features | C++14 标准 › 语言特性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| C++14 › library components | C++14 标准 › 库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| C++17 | C++17 标准 | 261 | [第 19 章](19-history-and-compatibility.md) |
| C++17 › language features | C++17 标准 › 语言特性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| C++17 › library components | C++17 标准 › 库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| C++20 | C++20 标准 | 1, 185, 261 | [第 1 章](01-the-basics.md)、[第 14 章](14-ranges.md)、[第 19 章](19-history-and-compatibility.md) |
| C++20 › `concept` | C++20 标准 › 概念 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| C++20 › language features | C++20 标准 › 语言特性 | 265 | [第 19 章](19-history-and-compatibility.md) |
| C++20 › library components | C++20 标准 › 库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| C++20 › `module` | C++20 标准 › 模块 | 33 | [第 3 章](03-modularity.md) |
| C++98 | C++98 标准 | 260 | [第 19 章](19-history-and-compatibility.md) |
| C++98 › standard library | C++98 标准 › 标准库 | 259 | [第 19 章](19-history-and-compatibility.md) |
| C11 | C11 标准 | 268 | [第 19 章](19-history-and-compatibility.md) |
| C+23, `spanstream` | spanstream 与 C++23（原文 C+23） | 149 | [第 11 章](11-input-and-output.md) |
| C89 and C99 | C89 与 C99 标准 | 268 | [第 19 章](19-history-and-compatibility.md) |
| C99, C89 and | C89 与 C99 标准 | 268 | [第 19 章](19-history-and-compatibility.md) |
| calendar | 日历 | 214 | [第 16 章](16-utilities.md) |
| call operator `()` | 调用运算符（()） | 94 | [第 7 章](07-templates.md) |
| callback | 回调 | 217 | [第 16 章](16-utilities.md) |
| `capacity()` | 容量 | 159, 169 | [第 12 章](12-containers.md) |
| capture list | 捕获列表 | 95 | [第 7 章](07-templates.md) |
| `[[carries_dependency]]` attribute | \[\[carries\_dependency\]\] 属性 | 263 | [第 19 章](19-history-and-compatibility.md) |
| cast | 类型转换 | 59 | [第 5 章](05-classes.md) |
| `catch` | 捕获异常 | — | [第 4 章](04-error-handling.md)、[第 12 章](12-containers.md) |
| `catch` › clause | 捕获异常 › 子句 | 44 | [第 4 章](04-error-handling.md) |
| `catch` › every exception | 捕获异常 › 所有异常 | 161 | [第 12 章](12-containers.md) |
| `catch(...)` | 捕获任意异常 | 161 | [第 12 章](12-containers.md) |
| `cbegin()` | cbegin()：只读起始迭代器 | 83 | [第 6 章](06-essential-operations.md) |
| `ceil()` | 向上取整 | 228 | [第 17 章](17-numerics.md) |
| `cend()` | cend()：只读尾后迭代器 | 83 | [第 6 章](06-essential-operations.md) |
| `cerr` | cerr：标准错误输出流 | 138 | [第 11 章](11-input-and-output.md) |
| `char` | char：字符类型 | 6 | [第 1 章](01-the-basics.md) |
| `char` › `’` | char：字符类型 › 单引号 | 8 | [第 1 章](01-the-basics.md) |
| character sets, multiple | 多个字符集 | 128 | [第 10 章](10-strings-and-regular-expressions.md) |
| check | 检查 | — | [第 4 章](04-error-handling.md) |
| check › compile-time | 检查 › 编译期 | 50 | [第 4 章](04-error-handling.md) |
| check › run-time | 检查 › 运行时 | 48 | [第 4 章](04-error-handling.md) |
| `Checked_iter` example | Checked\_iter 示例 | 174 | [第 13 章](13-algorithms.md) |
| checking | 检查 | — | [第 8 章](08-concepts-and-generic-programming.md)、[第 12 章](12-containers.md) |
| checking › cost of range | 检查 › 范围检查的成本 | 162 | [第 12 章](12-containers.md) |
| checking › `template` definition | 检查 › 模板定义检查 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| `chrono`, `namespace` | chrono 命名空间 | 214 | [第 16 章](16-utilities.md) |
| `<chrono>` | 时间头文件 | 123, 214, 243 | [第 9 章](09-library-overview.md)、[第 16 章](16-utilities.md)、[第 18 章](18-concurrency.md) |
| `cin` | cin：标准输入流 | 139 | [第 11 章](11-input-and-output.md) |
| `class` | 类 | 23, 54 | [第 2 章](02-user-defined-types.md)、[第 5 章](05-classes.md) |
| `class` › abstract | 类 › 抽象 | 60 | [第 5 章](05-classes.md) |
| `class` › and `struct` | 类 › 与 struct 的关系 | 25 | [第 2 章](02-user-defined-types.md) |
| `class` › base and derived | 类 › 基类与派生类 | 61 | [第 5 章](05-classes.md) |
| `class` › concrete | 类 › 具体 | 54 | [第 5 章](05-classes.md) |
| `class` › hierarchy | 类 › 层次结构 | 63 | [第 5 章](05-classes.md) |
| `class` › interface | 类 › 接口 | 23 | [第 2 章](02-user-defined-types.md) |
| `class` › member | 类 › 成员 | 23 | [第 2 章](02-user-defined-types.md) |
| `class` › scope | 类 › 作用域 | 9 | [第 1 章](01-the-basics.md) |
| `class` › `template` | 类 › 模板 | 88 | [第 7 章](07-templates.md) |
| Classic C | 经典 C | 269 | [第 19 章](19-history-and-compatibility.md) |
| clause, `requires` | requires 子句 | 105 | [第 8 章](08-concepts-and-generic-programming.md) |
| `clear()`, `iostream` | clear()：清除流状态 | 141 | [第 11 章](11-input-and-output.md) |
| C-library header | C 标准库头文件 | 123 | [第 9 章](09-library-overview.md) |
| clock | 时钟 | 214 | [第 16 章](16-utilities.md) |
| `clock` timing | 时钟计时 | 243 | [第 18 章](18-concurrency.md) |
| `<cmath>` | 数学头文件 | 123, 228 | [第 9 章](09-library-overview.md)、[第 17 章](17-numerics.md) |
| `cntrl`, `regex` | 控制字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| code complexity, function and | 函数与代码复杂度 | 5 | [第 1 章](01-the-basics.md) |
| comment, `//` | 行注释（//） | 2 | [第 1 章](01-the-basics.md) |
| `common_reference_with`, concept | common\_reference\_with：具有公共引用类型的概念 | 190 | [第 14 章](14-ranges.md) |
| `common_type_t` | common\_type\_t：公共类型别名 | 190, 221 | [第 14 章](14-ranges.md)、[第 16 章](16-utilities.md) |
| `common_view` | common\_view：统一起止迭代器类型的视图 | 187 | [第 14 章](14-ranges.md) |
| `common_with`, concept | common\_with：具有公共类型的概念 | 190 | [第 14 章](14-ranges.md) |
| communication, task | 任务通信 | 245 | [第 18 章](18-concurrency.md) |
| comparison operator | 比较运算符 | 7, 81 | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md) |
| compatibility, C and C++ | C 与 C++ 的兼容性 | 268 | [第 19 章](19-history-and-compatibility.md) |
| compilation | 编译 | — | [第 3 章](03-modularity.md)、[第 8 章](08-concepts-and-generic-programming.md) |
| compilation › model, `template` | 编译 › 模板编译模型 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |
| compilation › separate | 编译 › 分离 | 30 | [第 3 章](03-modularity.md) |
| compiler | 编译器 | 2 | [第 1 章](01-the-basics.md) |
| compile-time | 编译期 | — | [第 1 章](01-the-basics.md)、[第 4 章](04-error-handling.md)、[第 7 章](07-templates.md)、[第 16 章](16-utilities.md) |
| compile-time › check | 编译期 › 检查 | 50 | [第 4 章](04-error-handling.md) |
| compile-time › computation | 编译期 › 计算 | 218 | [第 16 章](16-utilities.md) |
| compile-time › evaluation | 编译期 › 求值 | 10 | [第 1 章](01-the-basics.md) |
| compile-time › `if` | 编译期 › if constexpr | 101 | [第 7 章](07-templates.md) |
| `complex` | 复数类型 | 55, 230 | [第 5 章](05-classes.md)、[第 17 章](17-numerics.md) |
| `<complex>` | 复数头文件 | 123, 228, 230 | [第 9 章](09-library-overview.md)、[第 17 章](17-numerics.md) |
| complexity, function and code | 函数与代码复杂度 | 5 | [第 1 章](01-the-basics.md) |
| components | 组件 | — | [第 19 章](19-history-and-compatibility.md) |
| components › C++11 library | 组件 › C++11 标准库组件 | 265 | [第 19 章](19-history-and-compatibility.md) |
| components › C++14 library | 组件 › C++14 标准库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| components › C++17 library | 组件 › C++17 标准库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| components › C++20 library | 组件 › C++20 标准库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| computation, compile-time | 编译期计算 | 218 | [第 16 章](16-utilities.md) |
| concatenation `+`, `string` | 字符串拼接（+） | 125 | [第 10 章](10-strings-and-regular-expressions.md) |
| concept | 概念 | 89 | [第 7 章](07-templates.md) |
| concept › `assignable_from` | 概念 › assignable\_from：可从指定类型赋值的概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `bidirectional_iterator` | 概念 › bidirectional\_iterator：双向迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `bidirectional_range` | 概念 › bidirectional\_range：双向范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `Boolean` | 概念 › Boolean：书中布尔概念示例 | 191 | [第 14 章](14-ranges.md) |
| concept › `bounded_range` | 概念 › 原索引概念名；正文为 common\_range | 193 | [第 14 章](14-ranges.md) |
| concept › `common_reference_with` | 概念 › common\_reference\_with：具有公共引用类型的概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `common_with` | 概念 › common\_with：具有公共类型的概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `constructible_from` | 概念 › constructible\_from：可由给定实参构造的概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `contiguous_iterator` | 概念 › contiguous\_iterator：连续迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `contiguous_range` | 概念 › contiguous\_range：连续范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `convertible_to` | 概念 › convertible\_to：可转换为指定类型的概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `copy_constructible` | 概念 › copy\_constructible：可拷贝构造的概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `default_initializable` | 概念 › default\_initializable：可默认初始化的概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `derived_from` | 概念 › derived\_from：派生关系概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `destructible` | 概念 › destructible：析构不抛出异常的概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `equality_comparable` | 概念 › equality\_comparable：支持相等比较的概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `equality_comparable_with` | 概念 › equality\_comparable\_with：跨类型相等比较概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `equivalence_relation` | 概念 › equivalence\_relation：等价关系概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `floating_point` | 概念 › floating\_point：浮点类型概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `forward_iterator` | 概念 › forward\_iterator：前向迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `forward_range` | 概念 › forward\_range：前向范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `input_iterator` | 概念 › input\_iterator：输入迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `input_or_output_iterator` | 概念 › input\_or\_output\_iterator：输入或输出迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `input_range` | 概念 › input\_range：输入范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `integral` | 概念 › integral：整数类型概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `invocable` | 概念 › invocable：可调用概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `mergeable` | 概念 › mergeable：可合并概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `mopyable` | 概念 › mopyable：原索引拼写；参见 copyable | 191 | [第 14 章](14-ranges.md) |
| concept › `movable` | 概念 › movable：可移动概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `move_constructible` | 概念 › move\_constructible：可移动构造的概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `output_iterator` | 概念 › output\_iterator：输出迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `output_range` | 概念 › output\_range：输出范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `permutable` | 概念 › permutable：可重排概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `predicate` | 概念 › predicate：谓词概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `random_access_iterator` | 概念 › random\_access\_iterator：随机访问迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `random_access_range` | 概念 › random\_access\_range：随机访问范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `range` | 概念 › ranges::range：范围概念 | 185 | [第 14 章](14-ranges.md) |
| concept › `range` | 概念 › ranges::range：范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `regular` | 概念 › regular：常规类型概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `regular_invocable` | 概念 › regular\_invocable：保持常规语义的可调用对象概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `relation` | 概念 › relation：关系概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `same_as` | 概念 › same\_as：相同类型概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `semiregular` | 概念 › semiregular：半常规类型概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `sentinel_for` | 概念 › sentinel\_for：适配指定迭代器的哨兵概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `signed_integral` | 概念 › signed\_integral：有符号整数类型概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `sized_range` | 概念 › sized\_range：可取得大小的范围概念 | 193 | [第 14 章](14-ranges.md) |
| concept › `sized_sentinel_for` | 概念 › sized\_sentinel\_for：可计算距离的哨兵概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `sortable` | 概念 › sortable：可排序概念 | 192 | [第 14 章](14-ranges.md) |
| concept › `strict_weak_order` | 概念 › strict\_weak\_order：严格弱序概念 | 191 | [第 14 章](14-ranges.md) |
| concept › `swappable` | 概念 › swappable：可交换概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `swappable_with` | 概念 › swappable\_with：跨类型可交换概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `three_way_comparable` | 概念 › three\_way\_comparable：支持三路比较的概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `three_way_comparable_with` | 概念 › three\_way\_comparable\_with：跨类型三路比较概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `totally_ordered` | 概念 › totally\_ordered：全序概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `totally_ordered_with` | 概念 › totally\_ordered\_with：跨类型全序概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `unsigned_integral` | 概念 › unsigned\_integral：无符号整数类型概念 | 190 | [第 14 章](14-ranges.md) |
| concept › `view` | 概念 › view：视图 | 193 | [第 14 章](14-ranges.md) |
| `concept` | 概念 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › and `auto` | 概念 › 与 auto 的关系 | 110 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › and type | 概念 › 与类型的关系 | 111 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › and variable | 概念 › 与变量的关系 | 111 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › based overloading | 概念 › 基于概念的重载 | 106 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › C++20 | 概念 › C++20 标准 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › definition of | 概念 › 概念定义 | 107 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › in `<concepts>` | 概念 › &lt;concepts&gt; 中的概念 | 190 | [第 14 章](14-ranges.md) |
| `concept` › in `<iterator>` | 概念 › &lt;iterator&gt; 中的概念 | 190 | [第 14 章](14-ranges.md) |
| `concept` › in `<ranges>` | 概念 › &lt;ranges&gt; 中的概念 | 190 | [第 14 章](14-ranges.md) |
| `concept` › `static_assert` and | 概念 › 与 static\_assert 的关系 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| `concept` › use | 概念 › 使用 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| concepts | 概念 | — | [第 14 章](14-ranges.md) |
| concepts › iterator | 概念 › 迭代器 | 192 | [第 14 章](14-ranges.md) |
| concepts › range | 概念 › ranges::range：范围概念 | 193 | [第 14 章](14-ranges.md) |
| concepts › type | 概念 › 类型 | 190 | [第 14 章](14-ranges.md) |
| `<concepts>` | &lt;concepts&gt; 头文件 | 123 | [第 9 章](09-library-overview.md) |
| `<concepts>` › `concept` in | &lt;concepts&gt; 头文件 › 其中的概念 | 190 | [第 14 章](14-ranges.md) |
| concrete | 具体 | — | [第 5 章](05-classes.md) |
| concrete › `class` | 具体 › 类 | 54 | [第 5 章](05-classes.md) |
| concrete › type | 具体 › 类型 | 54 | [第 5 章](05-classes.md) |
| concurrency | 并发 | 237 | [第 18 章](18-concurrency.md) |
| condition, declaration in | 条件中的声明 | 67 | [第 5 章](05-classes.md) |
| `condition_variable` | 条件变量 | 244 | [第 18 章](18-concurrency.md) |
| `condition_variable` › `notify_one()` | 条件变量 › 通知一个等待者 | 245 | [第 18 章](18-concurrency.md) |
| `condition_variable` › `wait()` | 条件变量 › 释放锁并等待，返回前重新获取锁 | 244 | [第 18 章](18-concurrency.md) |
| `<condition_variable>` | 条件变量头文件 | 244 | [第 18 章](18-concurrency.md) |
| `const` | 常量限定符 | — | [第 1 章](01-the-basics.md)、[第 5 章](05-classes.md) |
| `const` › immutability | 常量限定符 › 不可变性 | 10 | [第 1 章](01-the-basics.md) |
| `const` › member function | 常量限定符 › 成员函数 | 56 | [第 5 章](05-classes.md) |
| constant | 常量 | — | [第 1 章](01-the-basics.md)、[第 17 章](17-numerics.md) |
| constant › expression | 常量 › 表达式 | 10 | [第 1 章](01-the-basics.md) |
| constant › mathematical | 常量 › 数学 | 234 | [第 17 章](17-numerics.md) |
| `const_cast` | 调整 const 限定的显式转换 | 59 | [第 5 章](05-classes.md) |
| `consteval`, immutability | consteval 与不可变性 | 10 | [第 1 章](01-the-basics.md) |
| `constexpr` | 常量表达式说明符 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-templates.md) |
| `constexpr` › function | 常量表达式说明符 › constexpr 函数 | 10 | [第 1 章](01-the-basics.md) |
| `constexpr` › `if` | 常量表达式说明符 › if constexpr | 101 | [第 7 章](07-templates.md) |
| `constexpr` › immutability | 常量表达式说明符 › 不可变性 | 10 | [第 1 章](01-the-basics.md) |
| `const_iterator` | 只读迭代器 | 179 | [第 13 章](13-algorithms.md) |
| constrained | 受约束 | — | [第 7 章](07-templates.md) |
| constrained › argument | 受约束 › 实参 | 89 | [第 7 章](07-templates.md) |
| constrained › `template` | 受约束 › 模板 | 90 | [第 7 章](07-templates.md) |
| constrained › `template` argument | 受约束 › 模板实参 | 90 | [第 7 章](07-templates.md) |
| `constructible_from`, concept | constructible\_from：可由给定实参构造的概念 | 191 | [第 14 章](14-ranges.md) |
| construction, order of | 构造顺序 | 67 | [第 5 章](05-classes.md) |
| constructor | 构造函数 | 24 | [第 2 章](02-user-defined-types.md) |
| constructor › and destructor | 构造函数 › 与析构函数的关系 | 258 | [第 19 章](19-history-and-compatibility.md) |
| constructor › copy | 构造函数 › 拷贝 | 72, 75 | [第 6 章](06-essential-operations.md) |
| constructor › default | 构造函数 › 默认 | 56 | [第 5 章](05-classes.md) |
| constructor › delegating | 构造函数 › 委托 | 264 | [第 19 章](19-history-and-compatibility.md) |
| constructor › `explicit` | 构造函数 › 显式 | 73 | [第 6 章](06-essential-operations.md) |
| constructor › inherited | 构造函数 › 继承构造函数 | 161 | [第 12 章](12-containers.md) |
| constructor › inheriting | 构造函数 › 继承 | 264 | [第 19 章](19-history-and-compatibility.md) |
| constructor › initializer-list | 构造函数 › 初始化列表 | 58 | [第 5 章](05-classes.md) |
| constructor › invariant and | 构造函数 › 与不变式的关系 | 45 | [第 4 章](04-error-handling.md) |
| constructor › move | 构造函数 › 移动 | 72, 77 | [第 6 章](06-essential-operations.md) |
| `consumer()` example, `producer()` | producer()／consumer() 示例 | 244 | [第 18 章](18-concurrency.md) |
| container | 容器 | 57, 88, 157 | [第 5 章](05-classes.md)、[第 7 章](07-templates.md)、[第 12 章](12-containers.md) |
| container › `>=` | 容器 › 大于等于（&gt;=） | 169 | [第 12 章](12-containers.md) |
| container › `==` | 容器 › 相等比较 | 169 | [第 12 章](12-containers.md) |
| container › `>` | 容器 › 大于（&gt;） | 169 | [第 12 章](12-containers.md) |
| container › `=` | 容器 › 赋值／初始化 | 169 | [第 12 章](12-containers.md) |
| container › `<` | 容器 › 小于（&lt;） | 169 | [第 12 章](12-containers.md) |
| container › `<=` | 容器 › 小于等于（&lt;=） | 169 | [第 12 章](12-containers.md) |
| container › `<=>` | 容器 › 三路比较（&lt;=&gt;） | 169 | [第 12 章](12-containers.md) |
| container › `!=` | 容器 › 不等比较（!=） | 169 | [第 12 章](12-containers.md) |
| container › algorithm | 容器 › 算法 | 175 | [第 13 章](13-algorithms.md) |
| container › allocator `new` | 容器 › allocator 与 new | 167 | [第 12 章](12-containers.md) |
| container › almost | 容器 › 类似容器的类型 | 201 | [第 15 章](15-pointers-and-containers.md) |
| container › object in | 容器 › 容器中的对象 | 160 | [第 12 章](12-containers.md) |
| container › operation | 容器 › 操作 | 83 | [第 6 章](06-essential-operations.md) |
| container › overview | 容器 › 概览 | 168 | [第 12 章](12-containers.md) |
| container › `return` | 容器 › 返回 | 176 | [第 13 章](13-algorithms.md) |
| container › specialized | 容器 › 专用 | 201 | [第 15 章](15-pointers-and-containers.md) |
| container › standard library | 容器 › 标准库 | 168 | [第 12 章](12-containers.md) |
| contents-of operator `∗` | 解引用运算符（∗） | 11 | [第 1 章](01-the-basics.md) |
| `contiguous_iterator`, concept | contiguous\_iterator：连续迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| `contiguous_range`, concept | contiguous\_range：连续范围概念 | 193 | [第 14 章](14-ranges.md) |
| conventional operation | 常规操作 | 81 | [第 6 章](06-essential-operations.md) |
| conversion | 转换 | 73 | [第 6 章](06-essential-operations.md) |
| conversion › explicit type | 转换 › 显式类型 | 59 | [第 5 章](05-classes.md) |
| conversion › narrowing | 转换 › 窄化 | 8 | [第 1 章](01-the-basics.md) |
| conversions, usual arithmetic | 通常算术转换 | 7 | [第 1 章](01-the-basics.md) |
| `convertible_to`, concept | convertible\_to：可转换为指定类型的概念 | 190 | [第 14 章](14-ranges.md) |
| cooperative multitasking example | 协作式多任务示例 | 251 | [第 18 章](18-concurrency.md) |
| copy | 拷贝 | 74 | [第 6 章](06-essential-operations.md) |
| copy › assignment | 拷贝 › 赋值 | 72, 75 | [第 6 章](06-essential-operations.md) |
| copy › constructor | 拷贝 › 构造函数 | 72, 75 | [第 6 章](06-essential-operations.md) |
| copy › cost of | 拷贝 › 成本 | 76 | [第 6 章](06-essential-operations.md) |
| copy › elision | 拷贝 › 拷贝消除 | 40, 72 | [第 3 章](03-modularity.md)、[第 6 章](06-essential-operations.md) |
| copy › elision | 拷贝 › 拷贝消除 | 78 | [第 6 章](06-essential-operations.md) |
| copy › memberwise | 拷贝 › 逐成员 | 72 | [第 6 章](06-essential-operations.md) |
| `copy()` | 拷贝算法 | 182 | [第 13 章](13-algorithms.md) |
| `copy_constructible`, concept | copy\_constructible：可拷贝构造的概念 | 191 | [第 14 章](14-ranges.md) |
| `copy_if()` | copy\_if()：按条件复制 | 182 | [第 13 章](13-algorithms.md) |
| Core Guidelines, C++ | C++ 核心指南（Core Guidelines） | 262 | [第 19 章](19-history-and-compatibility.md) |
| core language, C++ | C++ 核心语言 | 2 | [第 1 章](01-the-basics.md) |
| `co_return` | co\_return：协程返回 | 250 | [第 18 章](18-concurrency.md) |
| coroutine | 协程 | 250, 259 | [第 18 章](18-concurrency.md)、[第 19 章](19-history-and-compatibility.md) |
| coroutine › generator | 协程 › 生成器 | 250 | [第 18 章](18-concurrency.md) |
| coroutine › `promise_type` | 协程 › promise\_type：协程承诺类型 | 253 | [第 18 章](18-concurrency.md) |
| `cos()` | 余弦 | 228 | [第 17 章](17-numerics.md) |
| `cosh()` | 双曲余弦 | 228 | [第 17 章](17-numerics.md) |
| cost | 成本 | — | [第 6 章](06-essential-operations.md)、[第 12 章](12-containers.md) |
| cost › of copy | 成本 › 拷贝成本 | 76 | [第 6 章](06-essential-operations.md) |
| cost › of range checking | 成本 › 范围检查成本 | 162 | [第 12 章](12-containers.md) |
| `count()` | 计数 | 182 | [第 13 章](13-algorithms.md) |
| `count_if()` | 按谓词计数 | 181–182 | [第 13 章](13-algorithms.md) |
| Courtney | Courtney（示例中的姓名） | 208 | [第 15 章](15-pointers-and-containers.md) |
| `cout` | 标准输出流 | 138 | [第 11 章](11-input-and-output.md) |
| `cout` › output | 标准输出流 › 输出 | 3 | [第 1 章](01-the-basics.md) |
| `co_yield` | co\_yield：协程产出值 | 250 | [第 18 章](18-concurrency.md) |
| `<cstdlib>` | C 标准通用工具头文件 | 123 | [第 9 章](09-library-overview.md) |
| C-style | C 风格 | — | [第 1 章](01-the-basics.md)、[第 11 章](11-input-and-output.md)、[第 17 章](17-numerics.md) |
| C-style › error handling | C 风格 › 错误处理 | 228 | [第 17 章](17-numerics.md) |
| C-style › I/O | C 风格 › 输入／输出 | 149 | [第 11 章](11-input-and-output.md) |
| C-style › string | C 风格 › 字符串 | 13 | [第 1 章](01-the-basics.md) |
| CTAD | 类模板实参推导（CTAD） | 93 | [第 7 章](07-templates.md) |

## D

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `:d`, `format()` | format() 的十进制整数格式（:d） | 145 | [第 11 章](11-input-and-output.md) |
| `\d`, `regex` | 数字字符（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\D`, `regex` | 非数字字符（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `d`, `regex` | 数字字符记法（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| dangling pointer | 悬空指针 | 196 | [第 15 章](15-pointers-and-containers.md) |
| data | 数据 | — | [第 2 章](02-user-defined-types.md)、[第 18 章](18-concurrency.md) |
| data › member | 数据 › 成员 | 23 | [第 2 章](02-user-defined-types.md) |
| data › race | 数据 › 数据竞争 | 239 | [第 18 章](18-concurrency.md) |
| `data()`, `array` | array 的底层数据指针 | 203 | [第 15 章](15-pointers-and-containers.md) |
| D&E | 《C++ 的设计与演化》 | 256 | [第 19 章](19-history-and-compatibility.md) |
| deadlock | 死锁 | 242 | [第 18 章](18-concurrency.md) |
| deallocation | 释放已分配的存储 | 57 | [第 5 章](05-classes.md) |
| debugging `template` | 模板调试 | 113 | [第 8 章](08-concepts-and-generic-programming.md) |
| declaration | 声明 | 6 | [第 1 章](01-the-basics.md) |
| declaration › function | 声明 › 函数 | 4 | [第 1 章](01-the-basics.md) |
| declaration › in condition | 声明 › 条件中的声明 | 67 | [第 5 章](05-classes.md) |
| declaration › interface | 声明 › 接口 | 29 | [第 3 章](03-modularity.md) |
| declaration › `using` | 声明 › using：别名、声明或指令 | 36 | [第 3 章](03-modularity.md) |
| declarator operator | 声明符中的运算符 | 12 | [第 1 章](01-the-basics.md) |
| `decltype` | 查询表达式类型 | 263 | [第 19 章](19-history-and-compatibility.md) |
| `decltype()` | decltype()：从表达式获取类型 | 218 | [第 16 章](16-utilities.md) |
| decrement operator `--` | 递减运算符（--） | 7 | [第 1 章](01-the-basics.md) |
| deduction | 推导 | — | [第 3 章](03-modularity.md)、[第 7 章](07-templates.md)、[第 15 章](15-pointers-and-containers.md) |
| deduction › guide | 推导 › 推导指引 | 210 | [第 15 章](15-pointers-and-containers.md) |
| deduction › guide | 推导 › 推导指引 | 92 | [第 7 章](07-templates.md) |
| deduction › `return` type | 推导 › 返回类型 | 40 | [第 3 章](03-modularity.md) |
| default | 默认 | — | [第 3 章](03-modularity.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 8 章](08-concepts-and-generic-programming.md) |
| default › `=` | 默认 › 赋值／初始化 | 56 | [第 5 章](05-classes.md) |
| default › constructor | 默认 › 构造函数 | 56 | [第 5 章](05-classes.md) |
| default › function argument | 默认 › 函数实参 | 38 | [第 3 章](03-modularity.md) |
| default › member initializer | 默认 › 默认成员初始化器 | 74 | [第 6 章](06-essential-operations.md) |
| default › operation | 默认 › 操作 | 72 | [第 6 章](06-essential-operations.md) |
| default › `template` argument | 默认 › 模板实参 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| `=default` | 显式默认定义 | 72 | [第 6 章](06-essential-operations.md) |
| `defaultfloat` | defaultfloat：默认浮点输出格式 | 143 | [第 11 章](11-input-and-output.md) |
| `default_initializable`, concept | default\_initializable：可默认初始化的概念 | 191 | [第 14 章](14-ranges.md) |
| definition | 定义 | — | [第 3 章](03-modularity.md)、[第 8 章](08-concepts-and-generic-programming.md) |
| definition › checking, `template` | 定义 › 模板定义检查 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| definition › implementation | 定义 › 实现 | 30 | [第 3 章](03-modularity.md) |
| definition › of `concept` | 定义 › 概念的定义 | 107 | [第 8 章](08-concepts-and-generic-programming.md) |
| delegating constructor | 委托构造函数 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `=delete` | 禁用函数 | 73 | [第 6 章](06-essential-operations.md) |
| `delete` | 删除／释放 | — | [第 5 章](05-classes.md) |
| `delete` › naked | 删除／释放 › 未由资源句柄管理的直接操作 | 58 | [第 5 章](05-classes.md) |
| `delete` › operator | 删除／释放 › 运算符 | 57 | [第 5 章](05-classes.md) |
| `delete[]`, operator | 数组删除运算符（delete\[\]） | 57 | [第 5 章](05-classes.md) |
| Dennis Ritchie | Dennis Ritchie（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| deprecated | 不再推荐／标准弃用（具体状态见说明） | — | [第 11 章](11-input-and-output.md)、[第 19 章](19-history-and-compatibility.md) |
| deprecated › feature | 不再推荐／标准弃用（具体状态见说明） › 特性 | 267 | [第 19 章](19-history-and-compatibility.md) |
| deprecated › `strstream` | 不再推荐／标准弃用（具体状态见说明） › strstream：旧式字符串流 | 148, 267 | [第 11 章](11-input-and-output.md)、[第 19 章](19-history-and-compatibility.md) |
| `[[deprecated]]` attribute | \[\[deprecated\]\] 属性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `deque` | 双端队列 | 168 | [第 12 章](12-containers.md) |
| derived `class`, base and | 基类与派生类 | 61 | [第 5 章](05-classes.md) |
| `derived_from`, concept | derived\_from：派生关系概念 | 190 | [第 14 章](14-ranges.md) |
| `destructible`, concept | destructible：析构不抛出异常的概念 | 191 | [第 14 章](14-ranges.md) |
| destruction, order of | 析构顺序 | 67 | [第 5 章](05-classes.md) |
| destructor | 析构函数 | 57, 72 | [第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md) |
| destructor › `˜` | 析构函数 › 析构函数标记 | 57 | [第 5 章](05-classes.md) |
| destructor › constructor and | 析构函数 › 与构造函数的关系 | 258 | [第 19 章](19-history-and-compatibility.md) |
| destructor › for base | 析构函数 › 基类的析构函数 | 65 | [第 5 章](05-classes.md) |
| destructor › for member | 析构函数 › 成员的析构函数 | 65 | [第 5 章](05-classes.md) |
| destructor › `virtual` | 析构函数 › 虚析构函数 | 65 | [第 5 章](05-classes.md) |
| dictionary – see `map` | 字典；参见 map | — | [第 12 章](12-containers.md) |
| difference from C | 与 C 的差异 | 268 | [第 19 章](19-history-and-compatibility.md) |
| digit | 数字 | — | [第 1 章](01-the-basics.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| digit › `[[:digit:]]` | 数字 › 数字字符类（\[\[:digit:\]\]） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| digit › separator `’` | 数字 › 数字分隔符（单引号） | 6 | [第 1 章](01-the-basics.md) |
| `digit`, `regex` | 数字字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `[[:digit:]]` digit | 数字字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| directive, `using` | using 指令 | 36 | [第 3 章](03-modularity.md) |
| `directory_iterator` | directory\_iterator：目录迭代器 | 151–152 | [第 11 章](11-input-and-output.md) |
| distribution, random | 随机分布 | 231 | [第 17 章](17-numerics.md) |
| divide operator `/` | 除法运算符（/） | 7 | [第 1 章](01-the-basics.md) |
| domain error | 定义域错误 | 228 | [第 17 章](17-numerics.md) |
| `double` | double：双精度浮点类型 | 6 | [第 1 章](01-the-basics.md) |
| double-checked locking | 双重检查锁定 | 243 | [第 18 章](18-concurrency.md) |
| Doug McIlroy | Doug McIlroy（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| `drop_view` | drop\_view：跳过前缀的视图 | 187 | [第 14 章](14-ranges.md) |
| duck typing | 鸭子类型 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |
| `duration` | 时长 | 214 | [第 16 章](16-utilities.md) |
| `duration_cast` | 时长单位转换 | 214 | [第 16 章](16-utilities.md) |
| dynamic memory | 动态内存 | 57 | [第 5 章](05-classes.md) |
| `dynamic_cast` | 运行时类型转换 | 67 | [第 5 章](05-classes.md) |
| `dynamic_cast` › is instance of | 运行时类型转换 › 判断是否为某类型的实例 | 67 | [第 5 章](05-classes.md) |
| `dynamic_cast` › is kind of | 运行时类型转换 › 判断是否属于某类型层次 | 67 | [第 5 章](05-classes.md) |

## E

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `e` | 自然对数底数 e | 234 | [第 17 章](17-numerics.md) |
| `EDOM` macro | EDOM 宏：定义域错误 | 228 | [第 17 章](17-numerics.md) |
| element requirements | 元素类型要求 | 160 | [第 12 章](12-containers.md) |
| elision, copy | 拷贝消除 | 40, 72 | [第 3 章](03-modularity.md)、[第 6 章](06-essential-operations.md) |
| `emplace_back()` | emplace\_back()：在末尾就地构造元素 | 169 | [第 12 章](12-containers.md) |
| `empty()` | empty()：判断是否为空 | 169 | [第 12 章](12-containers.md) |
| `enable_if` | enable\_if：条件类型选择 | 221 | [第 16 章](16-utilities.md) |
| `enable_if_t` | enable\_if\_t：条件类型选择别名 | 221 | [第 16 章](16-utilities.md) |
| encapsulation | 封装 | 72 | [第 6 章](06-essential-operations.md) |
| `end()` | 尾后迭代器 | 83, 163, 169, 175 | [第 6 章](06-essential-operations.md)、[第 12 章](12-containers.md)、[第 13 章](13-algorithms.md) |
| `endl` | endl：换行并刷新流 | 154 | [第 11 章](11-input-and-output.md) |
| engine, random | 随机数引擎 | 231 | [第 17 章](17-numerics.md) |
| `enum` | enum：枚举声明 | — | [第 2 章](02-user-defined-types.md)、[第 15 章](15-pointers-and-containers.md) |
| `enum` › `bitset` and | enum：枚举声明 › 与 bitset 的关系 | 204 | [第 15 章](15-pointers-and-containers.md) |
| `enum` › `class` enumeration | enum：枚举声明 › enum class：有作用域枚举 | 26 | [第 2 章](02-user-defined-types.md) |
| `enum` › enumeration | enum：枚举声明 › 枚举 | 25 | [第 2 章](02-user-defined-types.md) |
| `enum` › `using` | enum：枚举声明 › using：别名、声明或指令 | 26 | [第 2 章](02-user-defined-types.md) |
| enumeration | 枚举 | — | [第 2 章](02-user-defined-types.md) |
| enumeration › `enum` | 枚举 › enum：枚举声明 | 25 | [第 2 章](02-user-defined-types.md) |
| enumeration › `enum class` | 枚举 › enum class：有作用域枚举 | 26 | [第 2 章](02-user-defined-types.md) |
| equal operator `==` | 相等运算符（==） | 7 | [第 1 章](01-the-basics.md) |
| equality preserving | 保持相等性 | 192 | [第 14 章](14-ranges.md) |
| `Equality_comparable` example | Equality\_comparable 示例 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| `equality_comparable`, concept | equality\_comparable：支持相等比较的概念 | 190 | [第 14 章](14-ranges.md) |
| `equality_comparable_with`, concept | equality\_comparable\_with：跨类型相等比较概念 | 190 | [第 14 章](14-ranges.md) |
| `equal_range()` | 按比较关系与给定值等价的元素范围 | 182 | [第 13 章](13-algorithms.md) |
| `equivalence_relation`, concept | equivalence\_relation：等价关系概念 | 191 | [第 14 章](14-ranges.md) |
| `ERANGE` macro | ERANGE 宏：结果范围错误 | 228 | [第 17 章](17-numerics.md) |
| `erase()` | 删除元素 | 163, 169 | [第 12 章](12-containers.md) |
| `errno` | C 风格错误码 | 228 | [第 17 章](17-numerics.md) |
| error | 错误 | — | [第 4 章](04-error-handling.md)、[第 15 章](15-pointers-and-containers.md)、[第 17 章](17-numerics.md) |
| error › domain | 错误 › 定义域 | 228 | [第 17 章](17-numerics.md) |
| error › handling | 错误 › 处理 | 43 | [第 4 章](04-error-handling.md) |
| error › handling alternatives | 错误 › 错误处理的替代方式 | 47 | [第 4 章](04-error-handling.md) |
| error › handling, C-style | 错误 › C 风格错误处理 | 228 | [第 17 章](17-numerics.md) |
| error › range | 错误 › 范围 | 200, 228 | [第 15 章](15-pointers-and-containers.md)、[第 17 章](17-numerics.md) |
| error › recovery | 错误 › 错误恢复 | 47 | [第 4 章](04-error-handling.md) |
| error › run-time | 错误 › 运行时 | 44 | [第 4 章](04-error-handling.md) |
| error-code, exception vs | 错误码与异常的比较 | 47 | [第 4 章](04-error-handling.md) |
| `error_code` | error\_code：错误码 | 153 | [第 11 章](11-input-and-output.md) |
| essential operation | 基本操作 | 72 | [第 6 章](06-essential-operations.md) |
| evaluation | 求值 | — | [第 1 章](01-the-basics.md) |
| evaluation › compile-time | 求值 › 编译期 | 10 | [第 1 章](01-the-basics.md) |
| evaluation › order of | 求值 › 求值顺序 | 8 | [第 1 章](01-the-basics.md) |
| event driven simulation example | 事件驱动仿真示例 | 251 | [第 18 章](18-concurrency.md) |
| evolution, C++ | C++ 的演进 | 256 | [第 19 章](19-history-and-compatibility.md) |
| Example, `expect()` | expect() 的 Example 示例 | 48 | [第 4 章](04-error-handling.md) |
| example | 示例 | — | [第 1 章](01-the-basics.md)、[第 2 章](02-user-defined-types.md)、[第 3 章](03-modularity.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 7 章](07-templates.md)、[第 8 章](08-concepts-and-generic-programming.md)、[第 12 章](12-containers.md)、[第 13 章](13-algorithms.md)、[第 14 章](14-ranges.md)、[第 16 章](16-utilities.md)、[第 17 章](17-numerics.md)、[第 18 章](18-concurrency.md) |
| example › `Arithmetic` | 示例 › Arithmetic 示例类型 | 108, 219 | [第 8 章](08-concepts-and-generic-programming.md)、[第 16 章](16-utilities.md) |
| example › `Checked_iter` | 示例 › Checked\_iter 示例类型 | 174 | [第 13 章](13-algorithms.md) |
| example › cooperative multitasking | 示例 › 协作式多任务 | 251 | [第 18 章](18-concurrency.md) |
| example › `Equality_comparable` | 示例 › Equality\_comparable 示例概念 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| example › event driven simulation | 示例 › 事件驱动仿真 | 251 | [第 18 章](18-concurrency.md) |
| example › `finally()` | 示例 › finally()：书中作用域清理函数 | 98 | [第 7 章](07-templates.md) |
| example › `find_all()` | 示例 › 查找全部匹配项 | 176 | [第 13 章](13-algorithms.md) |
| example › `Hello, World!` | 示例 › Hello, World! 示例 | 2 | [第 1 章](01-the-basics.md) |
| example › `Number` | 示例 › Number 示例概念 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| example › `producer() consumer()` | 示例 › producer() 与 consumer() 示例 | 244 | [第 18 章](18-concurrency.md) |
| example › `Rand_int` | 示例 › 随机整数生成器示例 | 231 | [第 17 章](17-numerics.md) |
| example › `Sentinel` | 示例 › Sentinel 示例类型 | 193 | [第 14 章](14-ranges.md) |
| example › `Sequence` | 示例 › Sequence 示例概念 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| example › `sum()` | 示例 › sum() 示例函数 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| example › `task` | 示例 › 任务 | 253 | [第 18 章](18-concurrency.md) |
| example › `tau` | 示例 › tau 示例 | 235 | [第 17 章](17-numerics.md) |
| example › `Value_type` | 示例 › Value\_type 示例别名 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| example › `Vec` | 示例 › 带范围检查的向量示例 | 161 | [第 12 章](12-containers.md) |
| example › `Vector` | 示例 › Vector 示例类型 | 22–23, 29, 33–34, 57–58, 73, 75, 77, 88–89, 91–92, 100 | [第 2 章](02-user-defined-types.md)、[第 3 章](03-modularity.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 7 章](07-templates.md) |
| exception | 异常 | 44 | [第 4 章](04-error-handling.md) |
| exception › and `main()` | 异常 › 与程序入口的关系 | 161 | [第 12 章](12-containers.md) |
| exception › `catch` every | 异常 › 捕获所有异常 | 161 | [第 12 章](12-containers.md) |
| exception › specification, removed | 异常 › 异常说明：旧形式已移除 | 267 | [第 19 章](19-history-and-compatibility.md) |
| exception › vs error-code | 异常 › 与错误码的比较 | 47 | [第 4 章](04-error-handling.md) |
| `exclusive_scan()` | exclusive\_scan()：不含当前元素的前缀扫描 | 229 | [第 17 章](17-numerics.md) |
| execution policy | 执行策略 | 183 | [第 13 章](13-algorithms.md) |
| `exists()` | exists()：检查路径是否存在 | 150 | [第 11 章](11-input-and-output.md) |
| exit, program | 程序退出 | 225 | [第 16 章](16-utilities.md) |
| `exit()` termination | exit()：正常终止程序 | 225 | [第 16 章](16-utilities.md) |
| `exp()` | exp()：自然指数函数 | 228 | [第 17 章](17-numerics.md) |
| `exp2()` | exp2()：以 2 为底的指数函数 | 228 | [第 17 章](17-numerics.md) |
| `expect()` | expect()：书中断言示例函数 | — | [第 4 章](04-error-handling.md) |
| `expect()` › assertion | expect()：书中断言示例函数 › 断言 | 48 | [第 4 章](04-error-handling.md) |
| `expect()` › Example | expect()：书中断言示例函数 › Example 示例类型 | 48 | [第 4 章](04-error-handling.md) |
| explicit type conversion | 显式类型转换 | 59 | [第 5 章](05-classes.md) |
| `explicit` constructor | 显式构造函数 | 73 | [第 6 章](06-essential-operations.md) |
| `exponential_distribution` | 指数分布 | 231 | [第 17 章](17-numerics.md) |
| `export` | export：导出声明 | — | [第 3 章](03-modularity.md)、[第 19 章](19-history-and-compatibility.md) |
| `export` › `module` | export：导出声明 › 模块 | 33 | [第 3 章](03-modularity.md) |
| `export` › removed | export：导出声明 › 旧模板 export 机制已移除 | 267 | [第 19 章](19-history-and-compatibility.md) |
| expression | 表达式 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-templates.md)、[第 8 章](08-concepts-and-generic-programming.md) |
| expression › constant | 表达式 › 常量 | 10 | [第 1 章](01-the-basics.md) |
| expression › fold | 表达式 › 折叠 | 115 | [第 8 章](08-concepts-and-generic-programming.md) |
| expression › lambda | 表达式 › lambda 表达式 | 95 | [第 7 章](07-templates.md) |
| expression › `requires` | 表达式 › requires：约束关键字 | 106 | [第 8 章](08-concepts-and-generic-programming.md) |
| `extension()` | extension()：取得路径扩展名 | 152 | [第 11 章](11-input-and-output.md) |
| `extern template` | 显式实例化声明 | 264 | [第 19 章](19-history-and-compatibility.md) |

## F

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `fabs()` | 浮点绝对值 | 228 | [第 17 章](17-numerics.md) |
| facilities, standard library | 标准库设施 | 120 | [第 9 章](09-library-overview.md) |
| `[[fallthrough]]` attribute | \[\[fallthrough\]\] 属性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| feature | 特性 | — | [第 19 章](19-history-and-compatibility.md) |
| feature › deprecated | 特性 › 不再推荐／标准弃用（具体状态见说明） | 267 | [第 19 章](19-history-and-compatibility.md) |
| feature › removed | 特性 › 已从标准移除 | 267 | [第 19 章](19-history-and-compatibility.md) |
| features | 特性 | — | [第 19 章](19-history-and-compatibility.md) |
| features › C with Classes language | 特性 › 带类的 C 的语言特性 | 258 | [第 19 章](19-history-and-compatibility.md) |
| features › C++11 language | 特性 › C++11 语言特性 | 263 | [第 19 章](19-history-and-compatibility.md) |
| features › C++14 language | 特性 › C++14 语言特性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| features › C++17 language | 特性 › C++17 语言特性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| features › C++20 language | 特性 › C++20 语言特性 | 265 | [第 19 章](19-history-and-compatibility.md) |
| file | 文件 | — | [第 3 章](03-modularity.md)、[第 11 章](11-input-and-output.md) |
| file › header | 文件 › 头文件 | 31 | [第 3 章](03-modularity.md) |
| file › open a | 文件 › 打开文件 | 151 | [第 11 章](11-input-and-output.md) |
| file › system operation | 文件 › 文件系统操作 | 153 | [第 11 章](11-input-and-output.md) |
| file › type | 文件 › 类型 | 154 | [第 11 章](11-input-and-output.md) |
| `file_name()`, `source_location` | source\_location 的 file\_name() | 222 | [第 16 章](16-utilities.md) |
| &lt;filesystem&gt; | &lt;filesystem&gt; 头文件 | 150 | [第 11 章](11-input-and-output.md) |
| `filesystem_error` | filesystem\_error：文件系统异常 | 153 | [第 11 章](11-input-and-output.md) |
| `filter()` | filter()：过滤 | 189 | [第 14 章](14-ranges.md) |
| `filter_view` | filter\_view：按谓词过滤的视图 | 186 | [第 14 章](14-ranges.md) |
| `final` | 禁止进一步派生或覆盖 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `Final_action` | Final\_action：书中作用域清理类型 | 98 | [第 7 章](07-templates.md) |
| `finally()` example | finally() 示例 | 98 | [第 7 章](07-templates.md) |
| `find()` | 查找 | 175, 182 | [第 13 章](13-algorithms.md) |
| `find_all()` example | 查找全部匹配项示例 | 176 | [第 13 章](13-algorithms.md) |
| `find_if()` | 按谓词查找 | 181–182 | [第 13 章](13-algorithms.md) |
| `fixed` | fixed：浮点数的定点输出格式 | 143 | [第 11 章](11-input-and-output.md) |
| floating-point literal | 浮点字面量 | 6 | [第 1 章](01-the-basics.md) |
| `floating_point`, concept | floating\_point：浮点类型概念 | 190 | [第 14 章](14-ranges.md) |
| `floor()` | 向下取整 | 228 | [第 17 章](17-numerics.md) |
| fold expression | 折叠表达式 | 115 | [第 8 章](08-concepts-and-generic-programming.md) |
| `for` | for 循环 | — | [第 1 章](01-the-basics.md) |
| `for` › statement | for 循环 › 语句 | 12 | [第 1 章](01-the-basics.md) |
| `for` › statement, range | for 循环 › 范围 for 语句 | 12 | [第 1 章](01-the-basics.md) |
| format, output | 输出格式 | 143–144 | [第 11 章](11-input-and-output.md) |
| `format()` | format()：格式化字符串 | — | [第 11 章](11-input-and-output.md) |
| `format()` › `:%A` | format()：格式化字符串 › 星期全名格式（:%A） | 146 | [第 11 章](11-input-and-output.md) |
| `format()` › argument `{}` | format()：格式化字符串 › 参数的替换字段（{}） | 144 | [第 11 章](11-input-and-output.md) |
| `format()` › argument order | format()：格式化字符串 › 参数顺序 | 145 | [第 11 章](11-input-and-output.md) |
| `format()` › `:%B` | format()：格式化字符串 › 月份全名格式（:%B） | 146 | [第 11 章](11-input-and-output.md) |
| `format()` › `:b` | format()：格式化字符串 › 二进制整数格式（:b） | 145 | [第 11 章](11-input-and-output.md) |
| `format()` › `:d` | format()：格式化字符串 › 十进制整数格式（:d） | 145 | [第 11 章](11-input-and-output.md) |
| `format()` › `:o` | format()：格式化字符串 › 八进制整数格式（:o） | 145 | [第 11 章](11-input-and-output.md) |
| `format()` › precision | format()：格式化字符串 › 精度 | 145 | [第 11 章](11-input-and-output.md) |
| `format()` › `:x` | format()：格式化字符串 › 十六进制整数格式（:x） | 145 | [第 11 章](11-input-and-output.md) |
| `<format>` | &lt;format&gt; 头文件 | 123, 144 | [第 9 章](09-library-overview.md)、[第 11 章](11-input-and-output.md) |
| `forward()` | forward()：转发参数 | 116, 223 | [第 8 章](08-concepts-and-generic-programming.md)、[第 16 章](16-utilities.md) |
| forwarding, perfect | 完美转发 | 224 | [第 16 章](16-utilities.md) |
| `forward_iterator`, concept | forward\_iterator：前向迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| `forward_list` | 单向链表 | 168 | [第 12 章](12-containers.md) |
| `forward_list` › singly-linked list | 单向链表 › 单向链表 | 164 | [第 12 章](12-containers.md) |
| `<forward_list>` | 单向链表头文件 | 123 | [第 9 章](09-library-overview.md) |
| `forward_range`, concept | forward\_range：前向范围概念 | 193 | [第 14 章](14-ranges.md) |
| Fraser, Alexander | Fraser, Alexander（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| free store | 自由存储区 | 57 | [第 5 章](05-classes.md) |
| `friend` | friend：友元 | 193 | [第 14 章](14-ranges.md) |
| `<fstream>` | 文件流头文件 | 123, 147 | [第 9 章](09-library-overview.md)、[第 11 章](11-input-and-output.md) |
| `__func__` | 当前函数名 | 264 | [第 19 章](19-history-and-compatibility.md) |
| function | 函数 | 2 | [第 1 章](01-the-basics.md) |
| function › adaptor | 函数 › 适配器 | 216 | [第 16 章](16-utilities.md) |
| function › and code complexity | 函数 › 与代码复杂度的关系 | 5 | [第 1 章](01-the-basics.md) |
| function › argument | 函数 › 实参 | 37 | [第 3 章](03-modularity.md) |
| function › argument, default | 函数 › 默认实参 | 38 | [第 3 章](03-modularity.md) |
| function › argument passing | 函数 › 实参传递 | 72 | [第 6 章](06-essential-operations.md) |
| function › body | 函数 › 函数体 | 2 | [第 1 章](01-the-basics.md) |
| function › body, `try` block as | 函数 › 以 try 语句块作为函数体 | 161 | [第 12 章](12-containers.md) |
| function › `const` member | 函数 › const 成员函数 | 56 | [第 5 章](05-classes.md) |
| function › `constexpr` | 函数 › constexpr 函数 | 10 | [第 1 章](01-the-basics.md) |
| function › declaration | 函数 › 声明 | 4 | [第 1 章](01-the-basics.md) |
| function › implementation of `virtual` | 函数 › 虚函数的实现 | 62 | [第 5 章](05-classes.md) |
| function › mathematical | 函数 › 数学 | 228 | [第 17 章](17-numerics.md) |
| function › member | 函数 › 成员 | 23 | [第 2 章](02-user-defined-types.md) |
| function › name | 函数 › 函数名 | 5 | [第 1 章](01-the-basics.md) |
| function › object | 函数 › 对象 | 94 | [第 7 章](07-templates.md) |
| function › overloading | 函数 › 重载 | 5 | [第 1 章](01-the-basics.md) |
| function › `return` value | 函数 › 返回值 | 37 | [第 3 章](03-modularity.md) |
| function › `template` | 函数 › 模板 | 93 | [第 7 章](07-templates.md) |
| function › type | 函数 › 类型 | 217 | [第 16 章](16-utilities.md) |
| function › value `return` | 函数 › 按值返回 | 72 | [第 6 章](06-essential-operations.md) |
| `function` | std::function：可调用对象包装器 | 217 | [第 16 章](16-utilities.md) |
| `function` › and `nullptr` | std::function：可调用对象包装器 › 与空指针字面量的关系 | 217 | [第 16 章](16-utilities.md) |
| `<functional>` | &lt;functional&gt; 头文件 | 123 | [第 9 章](09-library-overview.md) |
| `function_name()`, `source_location` | source\_location 的 function\_name() | 222 | [第 16 章](16-utilities.md) |
| fundamental type | 基本类型 | 6 | [第 1 章](01-the-basics.md) |
| `future` | 异步结果 | — | [第 18 章](18-concurrency.md) |
| `future` › and `promise` | 异步结果 › 与 promise 的配合 | 245 | [第 18 章](18-concurrency.md) |
| `future` › member `get()` | 异步结果 › get() 取得结果 | 245 | [第 18 章](18-concurrency.md) |
| `<future>` | 异步任务结果头文件 | 123, 245 | [第 9 章](09-library-overview.md)、[第 18 章](18-concurrency.md) |

## G

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| garbage collection | 垃圾回收 | 79 | [第 6 章](06-essential-operations.md) |
| Gavin | Gavin（示例中的姓名） | 208 | [第 15 章](15-pointers-and-containers.md) |
| `gcd()` | gcd()：最大公约数 | 229 | [第 17 章](17-numerics.md) |
| generator | 生成器 | — | [第 16 章](16-utilities.md)、[第 18 章](18-concurrency.md) |
| generator › coroutine | 生成器 › 协程 | 250 | [第 18 章](18-concurrency.md) |
| generator › type | 生成器 › 类型 | 221 | [第 16 章](16-utilities.md) |
| generic programming | 泛型编程 | 103, 112, 258 | [第 8 章](08-concepts-and-generic-programming.md)、[第 19 章](19-history-and-compatibility.md) |
| `get<>()` | get&lt;&gt;()：按索引或类型获取值 | — | [第 15 章](15-pointers-and-containers.md) |
| `get<>()` › by index | get&lt;&gt;()：按索引或类型获取值 › 按索引获取 | 207 | [第 15 章](15-pointers-and-containers.md) |
| `get<>()` › by type | get&lt;&gt;()：按索引或类型获取值 › 按类型获取 | 207 | [第 15 章](15-pointers-and-containers.md) |
| `get()`, `future` member | future 的 get() 成员函数 | 245 | [第 18 章](18-concurrency.md) |
| `getline()` | getline()：读取一行 | 140 | [第 11 章](11-input-and-output.md) |
| `graph`, `regex` | 可见字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| greater-than operator `>` | 大于运算符（&gt;） | 7 | [第 1 章](01-the-basics.md) |
| greater-than-or-equal operator `>=` | 大于等于运算符（&gt;=） | 7 | [第 1 章](01-the-basics.md) |
| greedy match | 贪婪匹配 | 132, 135 | [第 10 章](10-strings-and-regular-expressions.md) |
| grouping, `{}` | 语句分组（{}） | 2 | [第 1 章](01-the-basics.md) |
| guide, deduction | 推导指引 | 92 | [第 7 章](07-templates.md) |
| Guidelines, C++ Core | C++ 核心指南（Core Guidelines） | 262 | [第 19 章](19-history-and-compatibility.md) |

## H

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| half-open sequence | 左闭右开序列 | 182 | [第 13 章](13-algorithms.md) |
| handle | 句柄 | 24, 58 | [第 2 章](02-user-defined-types.md)、[第 5 章](05-classes.md) |
| handle › resource | 句柄 › 资源 | 75, 198 | [第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md) |
| hardware, mapping to | 映射到硬件 | 16 | [第 1 章](01-the-basics.md) |
| hash table | 散列表 | 165 | [第 12 章](12-containers.md) |
| `hash<>`, `unordered_map` | unordered\_map 的 hash&lt;&gt; | 84 | [第 6 章](06-essential-operations.md) |
| header | 头文件 | — | [第 3 章](03-modularity.md)、[第 9 章](09-library-overview.md)、[附录 A](20-module-std.md) |
| header › C-library | 头文件 › C 标准库 | 123 | [第 9 章](09-library-overview.md) |
| header › file | 头文件 › 文件 | 31 | [第 3 章](03-modularity.md) |
| header › problems | 头文件 › 头文件问题 | 32 | [第 3 章](03-modularity.md) |
| header › standard library | 头文件 › 标准库 | 121, 123 | [第 9 章](09-library-overview.md) |
| header › unit | 头文件 › 头文件单元 | 279 | [附录 A](20-module-std.md) |
| heap | 堆 | 57 | [第 5 章](05-classes.md) |
| `Hello, World!` example | Hello, World! 示例 | 2 | [第 1 章](01-the-basics.md) |
| `hexfloat` | hexfloat：十六进制浮点格式 | 143 | [第 11 章](11-input-and-output.md) |
| hierarchy | 层次结构 | — | [第 5 章](05-classes.md) |
| hierarchy › `class` | 层次结构 › 类 | 63 | [第 5 章](05-classes.md) |
| hierarchy › navigation | 层次结构 › 导航 | 67 | [第 5 章](05-classes.md) |
| history, C++ | C++ 历史 | 255 | [第 19 章](19-history-and-compatibility.md) |
| HOPL | 编程语言历史会议 | 256 | [第 19 章](19-history-and-compatibility.md) |

## I

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `if` | if 条件语句 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-templates.md) |
| `if` › compile-time | if 条件语句 › 编译期条件判断 | 101 | [第 7 章](07-templates.md) |
| `if` › `constexpr` | if 条件语句 › if constexpr | 101 | [第 7 章](07-templates.md) |
| `if` › statement | if 条件语句 › 语句 | 14 | [第 1 章](01-the-basics.md) |
| `ifstream` | ifstream：文件输入流 | 147 | [第 11 章](11-input-and-output.md) |
| immutability | 不可变性 | — | [第 1 章](01-the-basics.md) |
| immutability › `const` | 不可变性 › 常量限定符 | 10 | [第 1 章](01-the-basics.md) |
| immutability › `consteval` | 不可变性 › consteval：立即函数 | 10 | [第 1 章](01-the-basics.md) |
| immutability › `constexpr` | 不可变性 › 常量表达式说明符 | 10 | [第 1 章](01-the-basics.md) |
| implementation | 实现 | — | [第 3 章](03-modularity.md)、[第 5 章](05-classes.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 12 章](12-containers.md)、[第 13 章](13-algorithms.md) |
| implementation › definition | 实现 › 定义 | 30 | [第 3 章](03-modularity.md) |
| implementation › inheritance | 实现 › 继承 | 66 | [第 5 章](05-classes.md) |
| implementation › iterator | 实现 › 迭代器 | 178 | [第 13 章](13-algorithms.md) |
| implementation › of `virtual` function | 实现 › 虚函数的实现 | 62 | [第 5 章](05-classes.md) |
| implementation › `push_back()` | 实现 › 在尾部添加元素 | 159 | [第 12 章](12-containers.md) |
| implementation › `string` | 实现 › std::string：字符串类型 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| `import` | import：导入 | 3 | [第 1 章](01-the-basics.md) |
| `import` › and `#include` | import：导入 › import 与 #include | 277 | [附录 A](20-module-std.md) |
| `import` › `#include` and | import：导入 › #include 与 import | 34 | [第 3 章](03-modularity.md) |
| `import` › `module` | import：导入 › 模块 | 33 | [第 3 章](03-modularity.md) |
| in-class member initialization | 类内成员初始化 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `#include` | 包含头文件指令 | 3, 31 | [第 1 章](01-the-basics.md)、[第 3 章](03-modularity.md) |
| `#include` › and `import` | 包含头文件指令 › #include 与 import | 34 | [第 3 章](03-modularity.md) |
| `#include` › `import` and | 包含头文件指令 › import 与 #include | 277 | [附录 A](20-module-std.md) |
| `inclusive_scan()` | inclusive\_scan()：包含当前元素的前缀扫描 | 229 | [第 17 章](17-numerics.md) |
| incompatibility, `void∗` | void\* 的兼容性差异 | 270 | [第 19 章](19-history-and-compatibility.md) |
| increment operator `++` | 递增运算符（++） | 7 | [第 1 章](01-the-basics.md) |
| index, `get<>()` by | get&lt;&gt;() 按索引获取 | 207 | [第 15 章](15-pointers-and-containers.md) |
| infinite `range` | 无限范围 | 185 | [第 14 章](14-ranges.md) |
| inheritance | 继承 | 61 | [第 5 章](05-classes.md) |
| inheritance › implementation | 继承 › 实现 | 66 | [第 5 章](05-classes.md) |
| inheritance › interface | 继承 › 接口 | 65 | [第 5 章](05-classes.md) |
| inheritance › multiple | 继承 › 多重继承 | 259 | [第 19 章](19-history-and-compatibility.md) |
| inherited constructor | 继承构造函数 | 161 | [第 12 章](12-containers.md) |
| inheriting constructor | 继承构造函数 | 264 | [第 19 章](19-history-and-compatibility.md) |
| initialization | 初始化 | — | [第 1 章](01-the-basics.md)、[第 19 章](19-history-and-compatibility.md) |
| initialization › and assignment | 初始化 › 初始化与赋值 | 18 | [第 1 章](01-the-basics.md) |
| initialization › in-class member | 初始化 › 类内成员初始化 | 264 | [第 19 章](19-history-and-compatibility.md) |
| initialize | 初始化 | 58 | [第 5 章](05-classes.md) |
| initialize › `array` | 初始化 › std::array：定长数组容器 | 202 | [第 15 章](15-pointers-and-containers.md) |
| initializer | 初始化器 | — | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md)、[第 7 章](07-templates.md) |
| initializer › `=` | 初始化器 › 赋值／初始化 | 7 | [第 1 章](01-the-basics.md) |
| initializer › `{}` | 初始化器 › 语句分组／列表初始化 | 8 | [第 1 章](01-the-basics.md) |
| initializer › default member | 初始化器 › 默认成员初始化器 | 74 | [第 6 章](06-essential-operations.md) |
| initializer › lambda as | 初始化器 › lambda 用作初始化器 | 97–98 | [第 7 章](07-templates.md) |
| initializer › narrowing, `=` | 初始化器 › 使用 = 初始化时的窄化转换 | 8 | [第 1 章](01-the-basics.md) |
| initializer-list constructor | 初始化列表构造函数 | 58 | [第 5 章](05-classes.md) |
| `initializer_list` | 初始化列表类型 | 58 | [第 5 章](05-classes.md) |
| `inline` | 内联说明符 | 55 | [第 5 章](05-classes.md) |
| `inline` › `namespace` | 内联说明符 › 内联命名空间 | 264 | [第 19 章](19-history-and-compatibility.md) |
| inlining | 内联展开 | 55 | [第 5 章](05-classes.md) |
| `inner_product()` | 内积 | 229 | [第 17 章](17-numerics.md) |
| input | 输入 | — | [第 6 章](06-essential-operations.md)、[第 11 章](11-input-and-output.md) |
| input › `istream >>` | 输入 › istream 的输入运算符（&gt;&gt;） | 139 | [第 11 章](11-input-and-output.md) |
| input › of user-defined type | 输入 › 用户自定义类型的输入 | 141 | [第 11 章](11-input-and-output.md) |
| input › operator `>>` | 输入 › 输入运算符（&gt;&gt;） | 84 | [第 6 章](06-essential-operations.md) |
| input › `string` | 输入 › std::string：字符串类型 | 140 | [第 11 章](11-input-and-output.md) |
| `input_iterator`, concept | input\_iterator：输入迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| `input_or_output_iterator`, concept | input\_or\_output\_iterator：输入或输出迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| `input_range`, concept | input\_range：输入范围概念 | 193 | [第 14 章](14-ranges.md) |
| `insert()` | 插入 | 163, 169 | [第 12 章](12-containers.md) |
| instantiation | 实例化 | 89 | [第 7 章](07-templates.md) |
| instantiation time, `template` | 模板实例化时间 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |
| instruction, machine | 机器指令 | 16 | [第 1 章](01-the-basics.md) |
| `int` | int：整数类型 | 6 | [第 1 章](01-the-basics.md) |
| `int` › output bits of | int：整数类型 › 输出二进制位 | 204 | [第 15 章](15-pointers-and-containers.md) |
| `int32_t` | int32\_t：32 位整数类型 | 234 | [第 17 章](17-numerics.md) |
| integer literal | 整数字面量 | 6 | [第 1 章](01-the-basics.md) |
| `integral`, concept | integral：整数类型概念 | 190 | [第 14 章](14-ranges.md) |
| interface | 接口 | — | [第 2 章](02-user-defined-types.md)、[第 3 章](03-modularity.md)、[第 5 章](05-classes.md) |
| interface › `class` | 接口 › 类 | 23 | [第 2 章](02-user-defined-types.md) |
| interface › declaration | 接口 › 声明 | 29 | [第 3 章](03-modularity.md) |
| interface › inheritance | 接口 › 继承 | 65 | [第 5 章](05-classes.md) |
| invalidation | 失效 | 159 | [第 12 章](12-containers.md) |
| invariant | 不变式 | 45 | [第 4 章](04-error-handling.md) |
| invariant › and constructor | 不变式 › 与构造函数的关系 | 45 | [第 4 章](04-error-handling.md) |
| `invocable`, concept | invocable：可调用概念 | 191 | [第 14 章](14-ranges.md) |
| `invoke_result_t` | invoke\_result\_t：调用结果类型 | 221 | [第 16 章](16-utilities.md) |
| I/O | 输入／输出 | 138 | [第 11 章](11-input-and-output.md) |
| I/O › C-style | 输入／输出 › C 风格 | 149 | [第 11 章](11-input-and-output.md) |
| I/O › iterator and | 输入／输出 › 与迭代器的关系 | 179 | [第 13 章](13-algorithms.md) |
| I/O › state | 输入／输出 › 状态 | 141 | [第 11 章](11-input-and-output.md) |
| `<iomanip>` | &lt;iomanip&gt; 头文件 | 143 | [第 11 章](11-input-and-output.md) |
| `<ios>` | 流基类头文件 | 123, 143 | [第 9 章](09-library-overview.md)、[第 11 章](11-input-and-output.md) |
| `iostream` | 输入／输出流 | — | [第 11 章](11-input-and-output.md) |
| `iostream` › `clear()` | 输入／输出流 › clear()：清除流状态 | 141 | [第 11 章](11-input-and-output.md) |
| `iostream` › kinds of | 输入／输出流 › 流的种类 | 146 | [第 11 章](11-input-and-output.md) |
| `iostream` › `setstate()` | 输入／输出流 › setstate()：设置流状态 | 141 | [第 11 章](11-input-and-output.md) |
| `iostream` › `unget()` | 输入／输出流 › unget()：退回上一个输入字符 | 141 | [第 11 章](11-input-and-output.md) |
| `<iostream>` | 标准输入输出流头文件 | 3, 123 | [第 1 章](01-the-basics.md)、[第 9 章](09-library-overview.md) |
| `iota()` | 连续值填充 | 229 | [第 17 章](17-numerics.md) |
| is | 类型判断 | — | [第 5 章](05-classes.md) |
| is › instance of, `dynamic_cast` | 类型判断 › 用 dynamic\_cast 判断是否为某类型的实例 | 67 | [第 5 章](05-classes.md) |
| is › kind of, `dynamic_cast` | 类型判断 › 用 dynamic\_cast 判断是否属于某类型层次 | 67 | [第 5 章](05-classes.md) |
| `is_arithmetic_v` | is\_arithmetic\_v：算术类型特征 | 218 | [第 16 章](16-utilities.md) |
| `is_base_of_v` | is\_base\_of\_v：基类关系特征 | 218 | [第 16 章](16-utilities.md) |
| `is_constructible_v` | is\_constructible\_v：可构造性特征 | 218 | [第 16 章](16-utilities.md) |
| `is_directory()` | is\_directory()：判断是否为目录 | 151 | [第 11 章](11-input-and-output.md) |
| `is_integral_v` | is\_integral\_v：整数类型特征 | 218 | [第 16 章](16-utilities.md) |
| ISO | 国际标准化组织 | — | [第 1 章](01-the-basics.md)、[第 19 章](19-history-and-compatibility.md) |
| ISO › C++ | 国际标准化组织 › C++ 语言 | 260 | [第 19 章](19-history-and-compatibility.md) |
| ISO › C++ standard | 国际标准化组织 › C++ 标准 | 2 | [第 1 章](01-the-basics.md) |
| ISO-14882 | C++ 国际标准编号 | 260 | [第 19 章](19-history-and-compatibility.md) |
| `is_same_of_v` | is\_same\_of\_v：原索引拼写；参见 is\_same\_v | 218 | [第 16 章](16-utilities.md) |
| `istream` | istream：输入流 | 138 | [第 11 章](11-input-and-output.md) |
| `istream` › `>>`, input | istream：输入流 › 输入运算符（&gt;&gt;） | 139 | [第 11 章](11-input-and-output.md) |
| `<istream>` | &lt;istream&gt; 头文件 | 139 | [第 11 章](11-input-and-output.md) |
| `istream_iterator` | 输入流迭代器 | 179 | [第 13 章](13-algorithms.md) |
| `istringstream` | istringstream：字符串输入流 | 147 | [第 11 章](11-input-and-output.md) |
| iterator | 迭代器 | 83–84, 175 | [第 6 章](06-essential-operations.md)、[第 13 章](13-algorithms.md) |
| iterator › `==` | 迭代器 › 相等比较 | 192 | [第 14 章](14-ranges.md) |
| iterator › `+` | 迭代器 › 加号：加法或重复 | 192 | [第 14 章](14-ranges.md) |
| iterator › `--` | 迭代器 › 递减（--） | 192 | [第 14 章](14-ranges.md) |
| iterator › `+=` | 迭代器 › 加法／追加赋值 | 192 | [第 14 章](14-ranges.md) |
| iterator › `-=` | 迭代器 › 减法赋值（-=） | 192 | [第 14 章](14-ranges.md) |
| iterator › `-` | 迭代器 › 减号 | 192 | [第 14 章](14-ranges.md) |
| iterator › `++` | 迭代器 › 递增（++） | 179, 192 | [第 13 章](13-algorithms.md)、[第 14 章](14-ranges.md) |
| iterator › `∗` | 迭代器 › 星号：乘法、解引用或重复 | 179 | [第 13 章](13-algorithms.md) |
| iterator › `[]` | 迭代器 › 下标／数组声明 | 192 | [第 14 章](14-ranges.md) |
| iterator › and I/O | 迭代器 › 与输入输出的关系 | 179 | [第 13 章](13-algorithms.md) |
| iterator › concepts | 迭代器 › 概念 | 192 | [第 14 章](14-ranges.md) |
| iterator › implementation | 迭代器 › 实现 | 178 | [第 13 章](13-algorithms.md) |
| `iterator` | 迭代器 | 163, 179 | [第 12 章](12-containers.md)、[第 13 章](13-algorithms.md) |
| `<iterator>`, `concept` in | &lt;iterator&gt; 中的概念 | 190 | [第 14 章](14-ranges.md) |
| `iterator_t` | iterator\_t：范围的迭代器类型 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| `iter_value_t` | iter\_value\_t：迭代器的值类型 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |

## J

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `join()`, `thread` | 等待线程结束（join()） | 238 | [第 18 章](18-concurrency.md) |
| `join_view` | join\_view：展平嵌套范围的视图 | 187 | [第 14 章](14-ranges.md) |

## K

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| Kernighan, Brian | Kernighan, Brian（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| key and value | 键与值 | 164 | [第 12 章](12-containers.md) |
| kinds of `iostream` | 输入／输出流的种类 | 146 | [第 11 章](11-input-and-output.md) |
| K&R C | Kernighan 与 Ritchie 的 C | 269 | [第 19 章](19-history-and-compatibility.md) |

## L

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\l`, `regex` | 小写字母（正则表达式，保留原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\L`, `regex` | 非小写字母（正则表达式，保留原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| lambda | lambda 表达式 | — | [第 7 章](07-templates.md)、[第 16 章](16-utilities.md) |
| lambda › as adaptor | lambda 表达式 › 用作适配器 | 216 | [第 16 章](16-utilities.md) |
| lambda › as argument | lambda 表达式 › 用作实参 | 96 | [第 7 章](07-templates.md) |
| lambda › as initializer | lambda 表达式 › 用作初始化器 | 97–98 | [第 7 章](07-templates.md) |
| lambda › expression | lambda 表达式 › 表达式 | 95 | [第 7 章](07-templates.md) |
| language | 语言 | — | [第 9 章](09-library-overview.md)、[第 19 章](19-history-and-compatibility.md) |
| language › and library | 语言 › 与库的关系 | 119 | [第 9 章](09-library-overview.md) |
| language › features, C with Classes | 语言 › 带类的 C 的语言特性 | 258 | [第 19 章](19-history-and-compatibility.md) |
| language › features, C++11 | 语言 › C++11 语言特性 | 263 | [第 19 章](19-history-and-compatibility.md) |
| language › features, C++14 | 语言 › C++14 语言特性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| language › features, C++17 | 语言 › C++17 语言特性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| language › features, C++20 | 语言 › C++20 语言特性 | 265 | [第 19 章](19-history-and-compatibility.md) |
| launch, `async()` | async() 启动 | 247 | [第 18 章](18-concurrency.md) |
| lazy | 非贪婪 | — | [第 10 章](10-strings-and-regular-expressions.md) |
| lazy › `+?` | 非贪婪 › 非贪婪的一次或多次重复 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| lazy › `{}?` | 非贪婪 › 非贪婪的指定次数重复 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| lazy › `??` | 非贪婪 › 非贪婪的可选匹配 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| lazy › `∗?` | 非贪婪 › 非贪婪的零次或多次重复 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| lazy › match | 非贪婪 › 匹配 | 132, 135 | [第 10 章](10-strings-and-regular-expressions.md) |
| `lcm()` | lcm()：最小公倍数 | 229 | [第 17 章](17-numerics.md) |
| leak, resource | 资源泄漏 | 67, 78, 197 | [第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md) |
| less-than operator `<` | 小于运算符（&lt;） | 7 | [第 1 章](01-the-basics.md) |
| less-than-or-equal operator `<=` | 小于等于运算符（&lt;=） | 7 | [第 1 章](01-the-basics.md) |
| letter, `[[:alpha:]]` | 字母字符类（\[\[:alpha:\]\]） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| library | 库 | — | [第 9 章](09-library-overview.md)、[第 12 章](12-containers.md)、[第 13 章](13-algorithms.md)、[第 19 章](19-history-and-compatibility.md) |
| library › algorithm, standard | 库 › 标准算法 | 181 | [第 13 章](13-algorithms.md) |
| library › C with Classes standard | 库 › 带类的 C 的标准库 | 259 | [第 19 章](19-history-and-compatibility.md) |
| library › C++98 standard | 库 › C++98 标准库 | 259 | [第 19 章](19-history-and-compatibility.md) |
| library › components, C++11 | 库 › C++11 标准库组件 | 265 | [第 19 章](19-history-and-compatibility.md) |
| library › components, C++14 | 库 › C++14 标准库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| library › components, C++17 | 库 › C++17 标准库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| library › components, C++20 | 库 › C++20 标准库组件 | 266 | [第 19 章](19-history-and-compatibility.md) |
| library › container, standard | 库 › 标准容器 | 168 | [第 12 章](12-containers.md) |
| library › facilities, standard | 库 › 标准库设施 | 120 | [第 9 章](09-library-overview.md) |
| library › language and | 库 › 与语言的关系 | 119 | [第 9 章](09-library-overview.md) |
| library › non-standard | 库 › 非标准 | 119 | [第 9 章](09-library-overview.md) |
| library › standard | 库 › 标准 | 119 | [第 9 章](09-library-overview.md) |
| lifetime, scope and | 作用域与生命周期 | 9 | [第 1 章](01-the-basics.md) |
| lifting algorithm | 提升算法的抽象层次 | 113 | [第 8 章](08-concepts-and-generic-programming.md) |
| `[[likely]]` attribute | \[\[likely\]\] 属性 | 265 | [第 19 章](19-history-and-compatibility.md) |
| `<limits>` | 数值极限头文件 | 217, 234 | [第 16 章](16-utilities.md)、[第 17 章](17-numerics.md) |
| `line()`, `source_location` | source\_location 的 line() | 222 | [第 16 章](16-utilities.md) |
| linker | 链接器 | 2 | [第 1 章](01-the-basics.md) |
| list | 列表 | — | [第 7 章](07-templates.md)、[第 12 章](12-containers.md) |
| list › capture | 列表 › 捕获列表 | 95 | [第 7 章](07-templates.md) |
| list › `forward_list` singly-linked | 列表 › forward\_list 单向链表 | 164 | [第 12 章](12-containers.md) |
| `list` | std::list：双向链表容器 | 162, 168 | [第 12 章](12-containers.md) |
| literal | 字面量 | — | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 19 章](19-history-and-compatibility.md) |
| literal › `"`, string | 字面量 › 字符串字面量 | 3 | [第 1 章](01-the-basics.md) |
| literal › floating-point | 字面量 › 浮点字面量 | 6 | [第 1 章](01-the-basics.md) |
| literal › integer | 字面量 › 整数字面量 | 6 | [第 1 章](01-the-basics.md) |
| literal › operator `"` | 字面量 › 双引号字面量运算符 | 85 | [第 6 章](06-essential-operations.md) |
| literal › raw string | 字面量 › 原始字符串 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| literal › suffix, `s` | 字面量 › 字符串后缀 s | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| literal › suffix, `sv` | 字面量 › 字符串视图后缀 sv | 129 | [第 10 章](10-strings-and-regular-expressions.md) |
| literal › type of string | 字面量 › 字符串字面量的类型 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| literal › UDL, user-defined | 字面量 › 用户自定义字面量（UDL） | 84 | [第 6 章](06-essential-operations.md) |
| literal › user-defined | 字面量 › 用户定义 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `literals` | 字面量相关命名空间 | — | [第 10 章](10-strings-and-regular-expressions.md) |
| `literals` › `string_literals` | 字面量相关命名空间 › string\_literals 命名空间 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| `literals` › `string_view_literals` | 字面量相关命名空间 › string\_view\_literals 命名空间 | 129 | [第 10 章](10-strings-and-regular-expressions.md) |
| `ln10` | ln10：10 的自然对数 | 234 | [第 17 章](17-numerics.md) |
| `ln2` | ln2：2 的自然对数 | 234 | [第 17 章](17-numerics.md) |
| local scope | 局部作用域 | 9 | [第 1 章](01-the-basics.md) |
| lock, reader-writer | 读写锁 | 242 | [第 18 章](18-concurrency.md) |
| locking, double-checked | 双重检查锁定 | 243 | [第 18 章](18-concurrency.md) |
| `log()` | 自然对数 | 228 | [第 17 章](17-numerics.md) |
| `log10()` | 常用对数 | 228 | [第 17 章](17-numerics.md) |
| `log2()` | log2()：以 2 为底的对数 | 228 | [第 17 章](17-numerics.md) |
| `log2e` | log2e：e 的对数（以 2 为底） | 234 | [第 17 章](17-numerics.md) |
| `long long` | long long 整数类型 | 263 | [第 19 章](19-history-and-compatibility.md) |
| `lower`, `regex` | 小写字母字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |

## M

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| machine instruction | 机器指令 | 16 | [第 1 章](01-the-basics.md) |
| macro | 宏 | — | [第 17 章](17-numerics.md) |
| macro › `EDOM` | 宏 › 定义域错误码 | 228 | [第 17 章](17-numerics.md) |
| macro › `ERANGE` | 宏 › 范围错误码 | 228 | [第 17 章](17-numerics.md) |
| `main()` | 程序入口 | 2 | [第 1 章](01-the-basics.md) |
| `main()` › exception and | 程序入口 › 与异常的关系 | 161 | [第 12 章](12-containers.md) |
| `make_pair()` | 构造 pair | 207 | [第 15 章](15-pointers-and-containers.md) |
| `make_shared()` | 创建对象并返回共享所有权智能指针 | 199 | [第 15 章](15-pointers-and-containers.md) |
| `make_unique()` | 创建对象并返回独占所有权智能指针 | 199 | [第 15 章](15-pointers-and-containers.md) |
| management, resource | 资源管理 | 78, 197 | [第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md) |
| manipulation, bit | 位操作 | 224 | [第 16 章](16-utilities.md) |
| manipulator | 流操纵器 | 143 | [第 11 章](11-input-and-output.md) |
| `map` | 有序键值映射 | 164, 168 | [第 12 章](12-containers.md) |
| `map` › and `unordered_map` | 有序键值映射 › 与 unordered\_map 的关系 | 166 | [第 12 章](12-containers.md) |
| `<map>` | 有序映射头文件 | 123 | [第 9 章](09-library-overview.md) |
| mapped type, value | 映射值类型 | 164 | [第 12 章](12-containers.md) |
| mapping to hardware | 映射到硬件 | 16 | [第 1 章](01-the-basics.md) |
| match | 匹配 | — | [第 10 章](10-strings-and-regular-expressions.md) |
| match › greedy | 匹配 › 贪婪 | 132, 135 | [第 10 章](10-strings-and-regular-expressions.md) |
| match › lazy | 匹配 › 非贪婪 | 132, 135 | [第 10 章](10-strings-and-regular-expressions.md) |
| mathematical | 数学 | — | [第 17 章](17-numerics.md) |
| mathematical › constant | 数学 › 常量 | 234 | [第 17 章](17-numerics.md) |
| mathematical › function | 数学 › 函数 | 228 | [第 17 章](17-numerics.md) |
| mathematical › function, standard | 数学 › 标准数学函数 | 228 | [第 17 章](17-numerics.md) |
| mathematical › functions, special | 数学 › 特殊数学函数 | 228 | [第 17 章](17-numerics.md) |
| `<math.h>` | C 数学头文件 | 228 | [第 17 章](17-numerics.md) |
| Max Munch rule | 最长匹配规则（Max Munch） | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| `[[maybe_unused]]` attribute | \[\[maybe\_unused\]\] 属性 | 264 | [第 19 章](19-history-and-compatibility.md) |
| McIlroy, Doug | McIlroy, Doug（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| meaning, C++ | C++ 名称的含义 | 257 | [第 19 章](19-history-and-compatibility.md) |
| member | 成员 | — | [第 2 章](02-user-defined-types.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 19 章](19-history-and-compatibility.md) |
| member › access `.` | 成员 › 使用点号访问（.） | 23 | [第 2 章](02-user-defined-types.md) |
| member › access `->` | 成员 › 使用箭头访问（-&gt;） | 23 | [第 2 章](02-user-defined-types.md) |
| member › `class` | 成员 › 类 | 23 | [第 2 章](02-user-defined-types.md) |
| member › data | 成员 › 数据 | 23 | [第 2 章](02-user-defined-types.md) |
| member › destructor for | 成员 › 成员的析构函数 | 65 | [第 5 章](05-classes.md) |
| member › function | 成员 › 函数 | 23 | [第 2 章](02-user-defined-types.md) |
| member › function, `const` | 成员 › const 成员函数 | 56 | [第 5 章](05-classes.md) |
| member › initialization, in-class | 成员 › 类内成员初始化 | 264 | [第 19 章](19-history-and-compatibility.md) |
| member › initializer, default | 成员 › 默认成员初始化器 | 74 | [第 6 章](06-essential-operations.md) |
| memberwise copy | 逐成员拷贝 | 72 | [第 6 章](06-essential-operations.md) |
| `mem_fn()` | 成员函数适配器 | 217 | [第 16 章](16-utilities.md) |
| memory | 内存 | 79 | [第 6 章](06-essential-operations.md) |
| memory › address | 内存 › 地址 | 16 | [第 1 章](01-the-basics.md) |
| memory › dynamic | 内存 › 动态 | 57 | [第 5 章](05-classes.md) |
| memory › resource, polymorphic | 内存 › 多态内存资源 | 167 | [第 12 章](12-containers.md) |
| memory › safety | 内存 › 安全 | 196 | [第 15 章](15-pointers-and-containers.md) |
| `<memory>` | 内存与智能指针头文件 | 123, 197, 199 | [第 9 章](09-library-overview.md)、[第 15 章](15-pointers-and-containers.md) |
| `merge()` | 合并有序序列 | 182 | [第 13 章](13-algorithms.md) |
| `mergeable`, concept | mergeable：可合并概念 | 192 | [第 14 章](14-ranges.md) |
| `midpoint()` | midpoint()：中点计算 | 229 | [第 17 章](17-numerics.md) |
| minus operator `-` | 减法运算符（-） | 7 | [第 1 章](01-the-basics.md) |
| model | 模型 | — | [第 8 章](08-concepts-and-generic-programming.md)、[第 19 章](19-history-and-compatibility.md) |
| model › C++ | 模型 › C++ 语言 | 262 | [第 19 章](19-history-and-compatibility.md) |
| model › `template` compilation | 模型 › 模板编译模型 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |
| modern C++ | 现代 C++ | 262 | [第 19 章](19-history-and-compatibility.md) |
| modularity | 模块化 | 29 | [第 3 章](03-modularity.md) |
| `module` | 模块 | — | [第 3 章](03-modularity.md)、[第 9 章](09-library-overview.md)、[附录 A](20-module-std.md) |
| `module` › C++20 | 模块 › C++20 标准 | 33 | [第 3 章](03-modularity.md) |
| `module` › `export` | 模块 › export：导出声明 | 33 | [第 3 章](03-modularity.md) |
| `module` › `import` | 模块 › import：导入 | 33 | [第 3 章](03-modularity.md) |
| `module` › standard library | 模块 › 标准库 | 123 | [第 9 章](09-library-overview.md) |
| `module` › `std` | 模块 › std 标准库模块 | 34, 277 | [第 3 章](03-modularity.md)、[附录 A](20-module-std.md) |
| `module` › `std.compat` | 模块 › std.compat 模块 | 277 | [附录 A](20-module-std.md) |
| modulus operator `%` | 取模运算符（%） | 7 | [第 1 章](01-the-basics.md) |
| `month` | month：月份类型 | 214 | [第 16 章](16-utilities.md) |
| `mopyable`, concept | mopyable：原索引拼写；参见 copyable | 191 | [第 14 章](14-ranges.md) |
| `movable`, concept | movable：可移动概念 | 191 | [第 14 章](14-ranges.md) |
| move | 移动 | 72, 77 | [第 6 章](06-essential-operations.md) |
| move › assignment | 移动 › 赋值 | 72, 78 | [第 6 章](06-essential-operations.md) |
| move › constructor | 移动 › 构造函数 | 72, 77 | [第 6 章](06-essential-operations.md) |
| `move()` | 转换为右值引用（std::move） | 78, 182, 223 | [第 6 章](06-essential-operations.md)、[第 13 章](13-algorithms.md)、[第 16 章](16-utilities.md) |
| `move_constructible`, concept | move\_constructible：可移动构造的概念 | 191 | [第 14 章](14-ranges.md) |
| moved-from | 移动操作后的源对象 | — | [第 6 章](06-essential-operations.md)、[第 16 章](16-utilities.md) |
| moved-from › object | 移动操作后的源对象 › 对象 | 78 | [第 6 章](06-essential-operations.md) |
| moved-from › state | 移动操作后的源对象 › 状态 | 224 | [第 16 章](16-utilities.md) |
| move-only type | 仅可移动类型 | 223 | [第 16 章](16-utilities.md) |
| multi-line pattern | 多行模式 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `multimap` | 允许重复键的有序映射 | 168 | [第 12 章](12-containers.md) |
| multiple | 多个／多重 | — | [第 3 章](03-modularity.md)、[第 10 章](10-strings-and-regular-expressions.md)、[第 19 章](19-history-and-compatibility.md) |
| multiple › character sets | 多个／多重 › 多个字符集 | 128 | [第 10 章](10-strings-and-regular-expressions.md) |
| multiple › inheritance | 多个／多重 › 多重继承 | 259 | [第 19 章](19-history-and-compatibility.md) |
| multiple › `return` values | 多个／多重 › 多个返回值 | 41 | [第 3 章](03-modularity.md) |
| multiply operator `∗` | 乘法运算符（∗） | 7 | [第 1 章](01-the-basics.md) |
| `multiset` | 允许重复值的有序集合 | 168 | [第 12 章](12-containers.md) |
| `mutex` | 互斥量 | 241 | [第 18 章](18-concurrency.md) |
| `<mutex>` | 互斥量头文件 | 241 | [第 18 章](18-concurrency.md) |

## N

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\n`, newline | 换行转义（\\n） | 3 | [第 1 章](01-the-basics.md) |
| naked | 未由资源句柄管理的直接操作 | — | [第 5 章](05-classes.md) |
| naked › `delete` | 未由资源句柄管理的直接操作 › 删除／释放 | 58 | [第 5 章](05-classes.md) |
| naked › `new` | 未由资源句柄管理的直接操作 › 动态分配 | 58 | [第 5 章](05-classes.md) |
| name, function | 函数名 | 5 | [第 1 章](01-the-basics.md) |
| namespace scope | 命名空间作用域 | 9 | [第 1 章](01-the-basics.md) |
| `namespace` | 命名空间 | 35 | [第 3 章](03-modularity.md) |
| `namespace` › `chrono` | 命名空间 › chrono：时间设施命名空间 | 214 | [第 16 章](16-utilities.md) |
| `namespace` › `inline` | 命名空间 › 内联命名空间 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `namespace` › `pmr` | 命名空间 › pmr 命名空间 | 167 | [第 12 章](12-containers.md) |
| `namespace` › `std` | 命名空间 › std 标准库命名空间 | 3, 36, 121 | [第 1 章](01-the-basics.md)、[第 3 章](03-modularity.md)、[第 9 章](09-library-overview.md) |
| `namespace` › `views` | 命名空间 › views 命名空间 | 188 | [第 14 章](14-ranges.md) |
| narrowing | 窄化 | — | [第 1 章](01-the-basics.md) |
| narrowing › `=` initializer | 窄化 › = 初始化器 | 8 | [第 1 章](01-the-basics.md) |
| narrowing › conversion | 窄化 › 转换 | 8 | [第 1 章](01-the-basics.md) |
| navigation, hierarchy | 类层次导航 | 67 | [第 5 章](05-classes.md) |
| `new` | 动态分配 | — | [第 5 章](05-classes.md)、[第 12 章](12-containers.md) |
| `new` › container allocator | 动态分配 › 容器的分配器 | 167 | [第 12 章](12-containers.md) |
| `new` › naked | 动态分配 › 未由资源句柄管理的直接操作 | 58 | [第 5 章](05-classes.md) |
| `new` › operator | 动态分配 › 运算符 | 57 | [第 5 章](05-classes.md) |
| newline `\n` | 换行转义（\\n） | 3 | [第 1 章](01-the-basics.md) |
| Nicholas | Nicholas（示例中的姓名） | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `[[nodiscard]]` attribute | \[\[nodiscard\]\] 属性 | 98, 264 | [第 7 章](07-templates.md)、[第 19 章](19-history-and-compatibility.md) |
| `noexcept` | 说明函数不向外传播异常 | 50 | [第 4 章](04-error-handling.md) |
| `noexcept()` | 查询表达式是否不抛出异常 | 263 | [第 19 章](19-history-and-compatibility.md) |
| nonhomogeneous operation | 不同类型间的操作 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| non-memory resource | 非内存资源 | 79 | [第 6 章](06-essential-operations.md) |
| non-standard library | 非标准库 | 119 | [第 9 章](09-library-overview.md) |
| Norah | Norah（示例中的姓名） | 208 | [第 15 章](15-pointers-and-containers.md) |
| `[[noreturn]]` attribute | \[\[noreturn\]\] 属性 | 263 | [第 19 章](19-history-and-compatibility.md) |
| `normal_distribution` | 正态分布 | 231 | [第 17 章](17-numerics.md) |
| notation | 表示法 | — | [第 8 章](08-concepts-and-generic-programming.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| notation › regular expression | 表示法 › 正则表达式 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| notation › `template` | 表示法 › 模板 | 105 | [第 8 章](08-concepts-and-generic-programming.md) |
| not-equal operator `!=` | 不等运算符（!=） | 7 | [第 1 章](01-the-basics.md) |
| `notify_one()`, `condition_variable` | condition\_variable 的 notify\_one() 成员函数 | 245 | [第 18 章](18-concurrency.md) |
| `[[no_unique_address]]` attribute | \[\[no\_unique\_address\]\] 属性 | 265 | [第 19 章](19-history-and-compatibility.md) |
| `now()` | now()：取得当前时间点 | 214 | [第 16 章](16-utilities.md) |
| `NULL 0`, `nullptr` | NULL、0 与 nullptr | 14 | [第 1 章](01-the-basics.md) |
| `nullptr` | 空指针字面量 | 13 | [第 1 章](01-the-basics.md) |
| `nullptr` › `function` and | 空指针字面量 › 与 std::function 的关系 | 217 | [第 16 章](16-utilities.md) |
| `nullptr` › `NULL 0` | 空指针字面量 › NULL 与 0 | 14 | [第 1 章](01-the-basics.md) |
| number | 数字／数量 | — | [第 17 章](17-numerics.md)、[第 19 章](19-history-and-compatibility.md) |
| number › of C++ users | 数字／数量 › C++ 用户数量 | 262 | [第 19 章](19-history-and-compatibility.md) |
| number › random | 数字／数量 › 随机 | 231 | [第 17 章](17-numerics.md) |
| `Number` | Number 示例概念 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| `Number` › example | Number 示例概念 › 示例 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| `<numbers>` | &lt;numbers&gt; 头文件 | 234 | [第 17 章](17-numerics.md) |
| `<numeric>` | 数值算法头文件 | 229 | [第 17 章](17-numerics.md) |
| numerical algorithm | 数值算法 | 229 | [第 17 章](17-numerics.md) |
| `numeric_limits` | 数值极限 | 234 | [第 17 章](17-numerics.md) |

## O

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `:o`, `format()` | format() 的八进制整数格式（:o） | 145 | [第 11 章](11-input-and-output.md) |
| object | 对象 | 6 | [第 1 章](01-the-basics.md) |
| object › function | 对象 › 函数对象 | 94 | [第 7 章](07-templates.md) |
| object › in container | 对象 › 在容器中 | 160 | [第 12 章](12-containers.md) |
| object › moved-from | 对象 › 移动操作后的源对象 | 78 | [第 6 章](06-essential-operations.md) |
| object-oriented programming | 面向对象编程 | 63, 258 | [第 5 章](05-classes.md)、[第 19 章](19-history-and-compatibility.md) |
| `ofstream` | ofstream：文件输出流 | 147 | [第 11 章](11-input-and-output.md) |
| open a file | 打开文件 | 151 | [第 11 章](11-input-and-output.md) |
| operation | 操作 | — | [第 6 章](06-essential-operations.md)、[第 8 章](08-concepts-and-generic-programming.md)、[第 11 章](11-input-and-output.md) |
| operation › container | 操作 › 容器 | 83 | [第 6 章](06-essential-operations.md) |
| operation › conventional | 操作 › 常规操作 | 81 | [第 6 章](06-essential-operations.md) |
| operation › default | 操作 › 默认 | 72 | [第 6 章](06-essential-operations.md) |
| operation › essential | 操作 › 基本操作 | 72 | [第 6 章](06-essential-operations.md) |
| operation › file system | 操作 › 文件系统操作 | 153 | [第 11 章](11-input-and-output.md) |
| operation › nonhomogeneous | 操作 › 不同类型间的操作 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| operation › `path` | 操作 › 路径操作 | 152 | [第 11 章](11-input-and-output.md) |
| operator | 运算符 | — | [第 1 章](01-the-basics.md)、[第 2 章](02-user-defined-types.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 7 章](07-templates.md)、[第 16 章](16-utilities.md) |
| operator › `->` | 运算符 › 箭头符号（-&gt;） | 220 | [第 16 章](16-utilities.md) |
| operator › `+=` | 运算符 › 加法／追加赋值 | 7 | [第 1 章](01-the-basics.md) |
| operator › `%=` | 运算符 › 求余赋值 | 7 | [第 1 章](01-the-basics.md) |
| operator › `∗` | 运算符 › 星号：乘法、解引用或重复 | 220 | [第 16 章](16-utilities.md) |
| operator › `?:` | 运算符 › 条件运算符（?:） | 82 | [第 6 章](06-essential-operations.md) |
| operator › `&`, address-of | 运算符 › 取地址（&） | 11 | [第 1 章](01-the-basics.md) |
| operator › `()`, call | 运算符 › 调用（()） | 94 | [第 7 章](07-templates.md) |
| operator › `∗`, contents-of | 运算符 › 解引用（∗） | 11 | [第 1 章](01-the-basics.md) |
| operator › `--`, decrement | 运算符 › 递减（--） | 7 | [第 1 章](01-the-basics.md) |
| operator › `/`, divide | 运算符 › 除法（/） | 7 | [第 1 章](01-the-basics.md) |
| operator › `==`, equal | 运算符 › 相等（==） | 7 | [第 1 章](01-the-basics.md) |
| operator › `>`, greater-than | 运算符 › 大于（&gt;） | 7 | [第 1 章](01-the-basics.md) |
| operator › `>=`, greater-than-or-equal | 运算符 › 大于等于（&gt;=） | 7 | [第 1 章](01-the-basics.md) |
| operator › `++`, increment | 运算符 › 递增（++） | 7 | [第 1 章](01-the-basics.md) |
| operator › `>>`, input | 运算符 › 输入运算符（&gt;&gt;） | 84 | [第 6 章](06-essential-operations.md) |
| operator › `<`, less-than | 运算符 › 小于（&lt;） | 7 | [第 1 章](01-the-basics.md) |
| operator › `<=`, less-than-or-equal | 运算符 › 小于等于（&lt;=） | 7 | [第 1 章](01-the-basics.md) |
| operator › `"`, literal | 运算符 › 双引号字面量运算符 | 85 | [第 6 章](06-essential-operations.md) |
| operator › `-`, minus | 运算符 › 减法（-） | 7 | [第 1 章](01-the-basics.md) |
| operator › `%`, modulus | 运算符 › 取模（%） | 7 | [第 1 章](01-the-basics.md) |
| operator › `∗`, multiply | 运算符 › 乘法（∗） | 7 | [第 1 章](01-the-basics.md) |
| operator › `!=`, not-equal | 运算符 › 不等（!=） | 7 | [第 1 章](01-the-basics.md) |
| operator › `<<`, output | 运算符 › 输出（&lt;&lt;） | 3, 84 | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md) |
| operator › `+`, plus | 运算符 › 加法（+） | 7 | [第 1 章](01-the-basics.md) |
| operator › `%`, remainder | 运算符 › 求余（%） | 7 | [第 1 章](01-the-basics.md) |
| operator › `∗=`, scaling | 运算符 › 乘法赋值 | 7 | [第 1 章](01-the-basics.md) |
| operator › `/=`, scaling | 运算符 › 除法赋值 | 7 | [第 1 章](01-the-basics.md) |
| operator › `<=>`, spaceship | 运算符 › 三路比较运算符（&lt;=&gt;） | 81 | [第 6 章](06-essential-operations.md) |
| operator › `[]`, subscript | 运算符 › 下标运算符（\[\]） | 25 | [第 2 章](02-user-defined-types.md) |
| operator › arithmetic | 运算符 › 算术 | 7 | [第 1 章](01-the-basics.md) |
| operator › comparison | 运算符 › 比较 | 7, 81 | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md) |
| operator › declarator | 运算符 › 声明符 | 12 | [第 1 章](01-the-basics.md) |
| operator › `delete[]` | 运算符 › 数组删除运算符（delete\[\]） | 57 | [第 5 章](05-classes.md) |
| operator › `delete` | 运算符 › 删除／释放 | 57 | [第 5 章](05-classes.md) |
| operator › `new` | 运算符 › 动态分配 | 57 | [第 5 章](05-classes.md) |
| operator › overloaded | 运算符 › 重载 | 57 | [第 5 章](05-classes.md) |
| operator › overloading | 运算符 › 重载 | 80 | [第 6 章](06-essential-operations.md) |
| operator › relational | 运算符 › 关系运算 | 81 | [第 6 章](06-essential-operations.md) |
| operator › user-defined | 运算符 › 用户定义 | 57 | [第 5 章](05-classes.md) |
| optimization, short-string | 短字符串优化 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| `optional` | optional：可选值 | 210 | [第 15 章](15-pointers-and-containers.md) |
| order | 顺序 | — | [第 1 章](01-the-basics.md)、[第 2 章](02-user-defined-types.md)、[第 5 章](05-classes.md)、[第 11 章](11-input-and-output.md) |
| order › `format()` argument | 顺序 › format() 的参数顺序 | 145 | [第 11 章](11-input-and-output.md) |
| order › of construction | 顺序 › 构造顺序 | 67 | [第 5 章](05-classes.md) |
| order › of destruction | 顺序 › 析构顺序 | 67 | [第 5 章](05-classes.md) |
| order › of evaluation | 顺序 › 求值顺序 | 8 | [第 1 章](01-the-basics.md) |
| order › of, `public private` | 顺序 › public 与 private 的声明顺序 | 23 | [第 2 章](02-user-defined-types.md) |
| `ostream` | ostream：输出流 | 138 | [第 11 章](11-input-and-output.md) |
| `ostream` › `<<`, output | ostream：输出流 › 输出（&lt;&lt;） | 138 | [第 11 章](11-input-and-output.md) |
| `<ostream>` | &lt;ostream&gt; 头文件 | 138 | [第 11 章](11-input-and-output.md) |
| `ostream_iterator` | 输出流迭代器 | 179 | [第 13 章](13-algorithms.md) |
| `ostringstream` | ostringstream：字符串输出流 | 147 | [第 11 章](11-input-and-output.md) |
| `out_of_range` | 越界异常 | 161 | [第 12 章](12-containers.md) |
| output | 输出 | 138 | [第 11 章](11-input-and-output.md) |
| output › bits of `int` | 输出 › int 的二进制位 | 204 | [第 15 章](15-pointers-and-containers.md) |
| output › `cout` | 输出 › 标准输出流 | 3 | [第 1 章](01-the-basics.md) |
| output › format | 输出 › 输出格式 | 143–144 | [第 11 章](11-input-and-output.md) |
| output › of user-defined type | 输出 › 用户自定义类型的输出 | 141 | [第 11 章](11-input-and-output.md) |
| output › operator `<<` | 输出 › 输出运算符（&lt;&lt;） | 3, 84 | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md) |
| output › `ostream <<` | 输出 › ostream 的输出运算符（&lt;&lt;） | 138 | [第 11 章](11-input-and-output.md) |
| output › `string` | 输出 › std::string：字符串类型 | 140 | [第 11 章](11-input-and-output.md) |
| `output_iterator`, concept | output\_iterator：输出迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| `output_range`, concept | output\_range：输出范围概念 | 193 | [第 14 章](14-ranges.md) |
| overloaded operator | 重载运算符 | 57 | [第 5 章](05-classes.md) |
| `overloaded()` | overloaded()：书中的重载组合示例 | 210 | [第 15 章](15-pointers-and-containers.md) |
| overloading | 重载 | — | [第 1 章](01-the-basics.md)、[第 6 章](06-essential-operations.md)、[第 8 章](08-concepts-and-generic-programming.md) |
| overloading › `concept` based | 重载 › 基于概念的重载 | 106 | [第 8 章](08-concepts-and-generic-programming.md) |
| overloading › function | 重载 › 函数 | 5 | [第 1 章](01-the-basics.md) |
| overloading › operator | 重载 › 运算符 | 80 | [第 6 章](06-essential-operations.md) |
| `override` | 覆盖虚函数 | 61 | [第 5 章](05-classes.md) |
| overrun, buffer | 缓冲区越界 | 200 | [第 15 章](15-pointers-and-containers.md) |
| overview, container | 容器概览 | 168 | [第 12 章](12-containers.md) |
| ownership | 所有权 | 197 | [第 15 章](15-pointers-and-containers.md) |
| owning | 所有权 | 196 | [第 15 章](15-pointers-and-containers.md) |

## P

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `packaged_task thread` | 封装任务与线程 | 247 | [第 18 章](18-concurrency.md) |
| `par` | par：并行执行策略 | 183 | [第 13 章](13-algorithms.md) |
| parallel algorithm | 并行算法 | 183 | [第 13 章](13-algorithms.md) |
| parameterized type | 参数化类型 | 88 | [第 7 章](07-templates.md) |
| `partial_sum()` | 部分和 | 229 | [第 17 章](17-numerics.md) |
| `par_unseq` | par\_unseq：并行且非顺序执行策略 | 183 | [第 13 章](13-algorithms.md) |
| passing data to task | 向任务传入数据 | 239 | [第 18 章](18-concurrency.md) |
| `path` | path：文件系统路径 | 151 | [第 11 章](11-input-and-output.md) |
| `path` › operation | path：文件系统路径 › 操作 | 152 | [第 11 章](11-input-and-output.md) |
| pattern | 模式 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| pattern › `(?:` | 模式 › 非捕获分组（?:） | 134 | [第 10 章](10-strings-and-regular-expressions.md) |
| pattern › multi-line | 模式 › 多行模式 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| perfect forwarding | 完美转发 | 224 | [第 16 章](16-utilities.md) |
| `permutable`, concept | permutable：可重排概念 | 192 | [第 14 章](14-ranges.md) |
| `phone_book` example | 电话簿示例 | 158 | [第 12 章](12-containers.md) |
| `pi` | 圆周率 pi | 234 | [第 17 章](17-numerics.md) |
| pipeline `\|` | 管道运算符（\|） | 188 | [第 14 章](14-ranges.md) |
| plus operator `+` | 加法运算符（+） | 7 | [第 1 章](01-the-basics.md) |
| `pmr`, `namespace` | pmr 命名空间 | 167 | [第 12 章](12-containers.md) |
| pointer | 指针 | 17 | [第 1 章](01-the-basics.md) |
| pointer › `&` | 指针 › 取地址／左值引用 | 11 | [第 1 章](01-the-basics.md) |
| pointer › `∗` | 指针 › 星号：乘法、解引用或重复 | 11 | [第 1 章](01-the-basics.md) |
| pointer › dangling | 指针 › 悬空指针 | 196 | [第 15 章](15-pointers-and-containers.md) |
| pointer › smart | 指针 › 智能 | 84, 197, 220 | [第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md)、[第 16 章](16-utilities.md) |
| policy, execution | 执行策略 | 183 | [第 13 章](13-algorithms.md) |
| polymorphic | 多态 | — | [第 5 章](05-classes.md)、[第 12 章](12-containers.md) |
| polymorphic › memory resource | 多态 › 内存资源 | 167 | [第 12 章](12-containers.md) |
| polymorphic › type | 多态 › 类型 | 60 | [第 5 章](05-classes.md) |
| `pow()` | 幂函数 | 228 | [第 17 章](17-numerics.md) |
| precision, `format()` | format() 的精度 | 145 | [第 11 章](11-input-and-output.md) |
| `precison()` | precison()：原索引拼写；参见 precision() | 143 | [第 11 章](11-input-and-output.md) |
| precondition | 前置条件 | 45 | [第 4 章](04-error-handling.md) |
| predicate | 谓词 | 94, 181 | [第 7 章](07-templates.md)、[第 13 章](13-algorithms.md) |
| predicate › type | 谓词 › 类型 | 218 | [第 16 章](16-utilities.md) |
| `predicate`, concept | predicate：谓词概念 | 191 | [第 14 章](14-ranges.md) |
| `print`, `regex` | 可打印字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `printf()` | printf()：格式化输出 | 149 | [第 11 章](11-input-and-output.md) |
| `private` order of, `public` | public 与 private 的声明顺序 | 23 | [第 2 章](02-user-defined-types.md) |
| problems, header | 头文件问题 | 32 | [第 3 章](03-modularity.md) |
| procedural programming | 过程式编程 | 2 | [第 1 章](01-the-basics.md) |
| `producer() consumer()` example | producer()／consumer() 示例 | 244 | [第 18 章](18-concurrency.md) |
| program | 程序 | 2 | [第 1 章](01-the-basics.md) |
| program › exit | 程序 › 程序退出 | 225 | [第 16 章](16-utilities.md) |
| programming | 编程 | — | [第 1 章](01-the-basics.md)、[第 5 章](05-classes.md)、[第 8 章](08-concepts-and-generic-programming.md)、[第 19 章](19-history-and-compatibility.md) |
| programming › generic | 编程 › 泛型 | 103, 112, 258 | [第 8 章](08-concepts-and-generic-programming.md)、[第 19 章](19-history-and-compatibility.md) |
| programming › object-oriented | 编程 › 面向对象 | 63, 258 | [第 5 章](05-classes.md)、[第 19 章](19-history-and-compatibility.md) |
| programming › procedural | 编程 › 过程式编程 | 2 | [第 1 章](01-the-basics.md) |
| `promise` | promise：异步结果提供端 | — | [第 18 章](18-concurrency.md) |
| `promise` › `future` and | promise：异步结果提供端 › 与 future 的配合 | 245 | [第 18 章](18-concurrency.md) |
| `promise` › member `set_exception()` | promise：异步结果提供端 › set\_exception() 保存异常 | 245 | [第 18 章](18-concurrency.md) |
| `promise` › member `set_value()` | promise：异步结果提供端 › set\_value() 保存值 | 245 | [第 18 章](18-concurrency.md) |
| `promise_type`, coroutine | 协程的 promise\_type | 253 | [第 18 章](18-concurrency.md) |
| pronunciation, C++ | C++ 的读法 | 257 | [第 19 章](19-history-and-compatibility.md) |
| `ptrdiff_t` | ptrdiff\_t：指针差值类型 | 234 | [第 17 章](17-numerics.md) |
| `public private` order of | public 与 private 的声明顺序 | 23 | [第 2 章](02-user-defined-types.md) |
| `punct`, `regex` | 标点字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| pure `virtual` | 纯虚函数 | 60 | [第 5 章](05-classes.md) |
| purpose, `template` | 模板的用途 | 103 | [第 8 章](08-concepts-and-generic-programming.md) |
| `push_back()` | 在尾部添加元素 | 58, 163, 169 | [第 5 章](05-classes.md)、[第 12 章](12-containers.md) |
| `push_back()` › implementation | 在尾部添加元素 › 实现 | 159 | [第 12 章](12-containers.md) |
| `push_front()` | 在首部添加元素 | 163 | [第 12 章](12-containers.md) |

## Q

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `quick_exit()` termination | quick\_exit()：快速终止程序 | 225 | [第 16 章](16-utilities.md) |

## R

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `R"` | 原始字符串前缀 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| race, data | 数据竞争 | 239 | [第 18 章](18-concurrency.md) |
| RAII | 资源获取即初始化 | 58, 98, 259 | [第 5 章](05-classes.md)、[第 7 章](07-templates.md)、[第 19 章](19-history-and-compatibility.md) |
| RAII › and resource management | 资源获取即初始化 › RAII 与资源管理 | 45 | [第 4 章](04-error-handling.md) |
| RAII › and `try`-block | 资源获取即初始化 › RAII 与 try 块 | 48 | [第 4 章](04-error-handling.md) |
| RAII › and `try`-statement | 资源获取即初始化 › RAII 与 try 语句 | 45 | [第 4 章](04-error-handling.md) |
| RAII › resource acquisition | 资源获取即初始化 › 资源获取 | 197 | [第 15 章](15-pointers-and-containers.md) |
| RAII › `scoped_lock` and | 资源获取即初始化 › RAII 与 scoped\_lock | 241–242 | [第 18 章](18-concurrency.md) |
| `Rand_int` example | 随机整数生成器示例 | 231 | [第 17 章](17-numerics.md) |
| random | 随机 | — | [第 17 章](17-numerics.md) |
| random › distribution | 随机 › 分布 | 231 | [第 17 章](17-numerics.md) |
| random › engine | 随机 › 引擎 | 231 | [第 17 章](17-numerics.md) |
| random › number | 随机 › 随机数 | 231 | [第 17 章](17-numerics.md) |
| `<random>` | 随机数头文件 | 123, 231 | [第 9 章](09-library-overview.md)、[第 17 章](17-numerics.md) |
| `random_access_iterator`, concept | random\_access\_iterator：随机访问迭代器概念 | 192 | [第 14 章](14-ranges.md) |
| `random_access_range`, concept | random\_access\_range：随机访问范围概念 | 193 | [第 14 章](14-ranges.md) |
| `random_device` | random\_device：非确定性随机数源 | 233 | [第 17 章](17-numerics.md) |
| `random_engine seed()` | random\_engine 的 seed() | — | — |
| range | 范围 | — | [第 1 章](01-the-basics.md)、[第 12 章](12-containers.md)、[第 14 章](14-ranges.md)、[第 15 章](15-pointers-and-containers.md)、[第 17 章](17-numerics.md) |
| range › checking, cost of | 范围 › 范围检查的成本 | 162 | [第 12 章](12-containers.md) |
| range › checking `Vec` | 范围 › Vec 的范围检查 | 161 | [第 12 章](12-containers.md) |
| range › concepts | 范围 › 概念 | 193 | [第 14 章](14-ranges.md) |
| range › error | 范围 › 错误 | 200, 228 | [第 15 章](15-pointers-and-containers.md)、[第 17 章](17-numerics.md) |
| range › `for` statement | 范围 › for 语句 | 12 | [第 1 章](01-the-basics.md) |
| `range` | range：范围 | — | [第 14 章](14-ranges.md) |
| `range` › adaptor | range：范围 › 适配器 | 187 | [第 14 章](14-ranges.md) |
| `range` › concept | range：范围 › 概念 | 193 | [第 14 章](14-ranges.md) |
| `range` › concept | range：范围 › 概念 | 185 | [第 14 章](14-ranges.md) |
| `range` › infinite | range：范围 › 无限范围 | 185 | [第 14 章](14-ranges.md) |
| range-checking, `span` | span 的范围检查 | 200 | [第 15 章](15-pointers-and-containers.md) |
| range-`for`, `span` and | span 与范围 for | 200 | [第 15 章](15-pointers-and-containers.md) |
| `<ranges>` | &lt;ranges&gt; 头文件 | 123, 185 | [第 9 章](09-library-overview.md)、[第 14 章](14-ranges.md) |
| `<ranges>` › `concept` in | &lt;ranges&gt; 头文件 › 其中的概念 | 190 | [第 14 章](14-ranges.md) |
| `range_value_t` | range\_value\_t：范围的值类型 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| raw string literal | 原始字符串字面量 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| reader-writer lock | 读写锁 | 242 | [第 18 章](18-concurrency.md) |
| recovery, error | 错误恢复 | 47 | [第 4 章](04-error-handling.md) |
| `recursive_directory_iterator` | recursive\_directory\_iterator：递归目录迭代器 | 152 | [第 11 章](11-input-and-output.md) |
| `reduce()` | reduce()：归约 | 229 | [第 17 章](17-numerics.md) |
| reference | 引用 | 18 | [第 1 章](01-the-basics.md) |
| reference › `&&`, rvalue | 引用 › 右值引用（&&） | 77 | [第 6 章](06-essential-operations.md) |
| reference › rvalue | 引用 › 右值 | 78 | [第 6 章](06-essential-operations.md) |
| reference › to `&` | 引用 › 引用声明（&） | 12 | [第 1 章](01-the-basics.md) |
| `regex` | 正则表达式 | — | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `∗` | 正则表达式 › 零次或多次重复 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `[` | 正则表达式 › 字符集合起始 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `+` | 正则表达式 › 一次或多次重复 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `.` | 正则表达式 › 非行终止字符（默认语法） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `?` | 正则表达式 › 零次或一次匹配 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `ˆ` | 正则表达式 › 起始位置 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `]` | 正则表达式 › 字符集合结束 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `)` | 正则表达式 › 分组结束 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `(` | 正则表达式 › 分组起始 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `$` | 正则表达式 › 结束位置 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `{` | 正则表达式 › 重复次数起始 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `}` | 正则表达式 › 重复次数结束 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\|` | 正则表达式 › 正则选择分支（\|） | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `alnum` | 正则表达式 › 字母或数字字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `alpha` | 正则表达式 › 字母字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `blank` | 正则表达式 › 水平空白字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `cntrl` | 正则表达式 › 控制字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\D` | 正则表达式 › 非数字字符 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\d` | 正则表达式 › 数字字符 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `d` | 正则表达式 › 数字字符记法 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `digit` | 正则表达式 › 数字字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `graph` | 正则表达式 › 可见字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\L` | 正则表达式 › 非小写字母（原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\l` | 正则表达式 › 小写字母（原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `lower` | 正则表达式 › 小写字母字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `print` | 正则表达式 › 可打印字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `punct` | 正则表达式 › 标点字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › regular expression | 正则表达式 › 正则表达式 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › repetition | 正则表达式 › 重复 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `s` | 正则表达式 › 空白字符记法 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\s` | 正则表达式 › 空白字符 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\S` | 正则表达式 › 非空白字符 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `space` | 正则表达式 › 空白字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\u` | 正则表达式 › 大写字母（原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\U` | 正则表达式 › 非大写字母（原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `upper` | 正则表达式 › 大写字母字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\W` | 正则表达式 › 非单词字符 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `\w` | 正则表达式 › 单词字符 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `w` | 正则表达式 › 单词字符记法 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex` › `xdigit` | 正则表达式 › 十六进制数字字符类 | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `<regex>` | 正则表达式头文件 | 123, 130 | [第 9 章](09-library-overview.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| `<regex>` › regular expression | 正则表达式头文件 › 正则表达式 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex_iterator` | 正则匹配迭代器 | 135 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regex_search` | 搜索正则表达式的匹配项 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| `register`, removed | register：已移除的存储类说明符 | 267 | [第 19 章](19-history-and-compatibility.md) |
| regular | 正则 | — | [第 10 章](10-strings-and-regular-expressions.md) |
| regular › expression notation | 正则 › 正则表达式记法 | 131 | [第 10 章](10-strings-and-regular-expressions.md) |
| regular › expression `regex` | 正则 › regex 正则表达式类型 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| regular › expression `<regex>` | 正则 › 正则表达式头文件 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| `regular`, concept | regular：常规类型概念 | 191 | [第 14 章](14-ranges.md) |
| `regular_invocable`, concept | regular\_invocable：保持常规语义的可调用对象概念 | 191 | [第 14 章](14-ranges.md) |
| `reinterpret_cast` | 重新解释类型的显式转换 | 59 | [第 5 章](05-classes.md) |
| `relation`, concept | relation：关系概念 | 191 | [第 14 章](14-ranges.md) |
| relational operator | 关系运算符 | 81 | [第 6 章](06-essential-operations.md) |
| remainder operator `%` | 求余运算符（%） | 7 | [第 1 章](01-the-basics.md) |
| `remove_const_t` | remove\_const\_t：移除 const 的类型别名 | 221 | [第 16 章](16-utilities.md) |
| removed | 已从标准移除 | — | [第 19 章](19-history-and-compatibility.md) |
| removed › assignment-to-string-literal | 已从标准移除 › 字符串字面量到 char* 的隐式转换 | 267 | [第 19 章](19-history-and-compatibility.md) |
| removed › `auto_ptr` | 已从标准移除 › 旧式独占所有权智能指针 | 267 | [第 19 章](19-history-and-compatibility.md) |
| removed › exception specification | 已从标准移除 › 异常说明 | 267 | [第 19 章](19-history-and-compatibility.md) |
| removed › `export` | 已从标准移除 › 旧模板 export 机制 | 267 | [第 19 章](19-history-and-compatibility.md) |
| removed › feature | 已从标准移除 › 特性 | 267 | [第 19 章](19-history-and-compatibility.md) |
| removed › `register` | 已从标准移除 › register 存储类说明符 | 267 | [第 19 章](19-history-and-compatibility.md) |
| repetition, `regex` | 正则表达式的重复匹配 | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| `replace()` | 替换 | 182 | [第 13 章](13-algorithms.md) |
| `replace()` › `string` | 替换 › std::string：字符串类型 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `replace_if()` | 按谓词替换 | 182 | [第 13 章](13-algorithms.md) |
| `request_stop()` | request\_stop()：发出停止请求 | 249 | [第 18 章](18-concurrency.md) |
| requirement, `template` | 模板要求 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| requirements | 要求 | 105 | [第 8 章](08-concepts-and-generic-programming.md) |
| requirements › element | 要求 › 元素类型要求 | 160 | [第 12 章](12-containers.md) |
| `requires` | requires：约束关键字 | — | [第 8 章](08-concepts-and-generic-programming.md) |
| `requires` › clause | requires：约束关键字 › 子句 | 105 | [第 8 章](08-concepts-and-generic-programming.md) |
| `requires` › expression | requires：约束关键字 › 表达式 | 106 | [第 8 章](08-concepts-and-generic-programming.md) |
| `reserve()` | 预留容量 | 159, 169 | [第 12 章](12-containers.md) |
| `resize()` | resize()：调整元素数量 | 169 | [第 12 章](12-containers.md) |
| resource | 资源 | — | [第 4 章](04-error-handling.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md)、[第 19 章](19-history-and-compatibility.md) |
| resource › acquisition RAII | 资源 › 资源获取即初始化（RAII） | 197 | [第 15 章](15-pointers-and-containers.md) |
| resource › handle | 资源 › 句柄 | 75, 198 | [第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md) |
| resource › leak | 资源 › 泄漏 | 67, 78, 197 | [第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md) |
| resource › management | 资源 › 管理 | 78, 197 | [第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md) |
| resource › management, RAII and | 资源 › 资源管理与 RAII | 45 | [第 4 章](04-error-handling.md) |
| resource › non-memory | 资源 › 非内存资源 | 79 | [第 6 章](06-essential-operations.md) |
| resource › retention | 资源 › 保留资源 | 79 | [第 6 章](06-essential-operations.md) |
| resource › safe | 资源 › 安全 | 262 | [第 19 章](19-history-and-compatibility.md) |
| resource › safety | 资源 › 安全 | 78 | [第 6 章](06-essential-operations.md) |
| rethrow | 重新抛出异常 | 46 | [第 4 章](04-error-handling.md) |
| `return` | 返回 | — | [第 1 章](01-the-basics.md)、[第 3 章](03-modularity.md)、[第 6 章](06-essential-operations.md)、[第 13 章](13-algorithms.md)、[第 19 章](19-history-and-compatibility.md) |
| `return` › container | 返回 › 容器 | 176 | [第 13 章](13-algorithms.md) |
| `return` › function value | 返回 › 函数按值返回 | 72 | [第 6 章](06-essential-operations.md) |
| `return` › type `->` | 返回 › 后置返回类型（-&gt;） | 40 | [第 3 章](03-modularity.md) |
| `return` › type `auto` | 返回 › auto 返回类型 | 40 | [第 3 章](03-modularity.md) |
| `return` › type deduction | 返回 › 返回类型推导 | 40 | [第 3 章](03-modularity.md) |
| `return` › type, suffix | 返回 › 后置返回类型 | 263 | [第 19 章](19-history-and-compatibility.md) |
| `return` › type suffix | 返回 › 后置返回类型 | 40 | [第 3 章](03-modularity.md) |
| `return` › type, `void` | 返回 › void 返回类型 | 4 | [第 1 章](01-the-basics.md) |
| `return` › value, function | 返回 › 函数返回值 | 37 | [第 3 章](03-modularity.md) |
| `return` › values, multiple | 返回 › 多个返回值 | 41 | [第 3 章](03-modularity.md) |
| returning results from task | 从任务返回结果 | 240 | [第 18 章](18-concurrency.md) |
| `reverse_view` | reverse\_view：反向视图 | 187 | [第 14 章](14-ranges.md) |
| `rieman_zeta()` | rieman\_zeta()：原索引拼写；黎曼 ζ 函数 | 228 | [第 17 章](17-numerics.md) |
| Ritchie, Dennis | Ritchie, Dennis（人名） | 259 | [第 19 章](19-history-and-compatibility.md) |
| rule | 规则 | — | [第 6 章](06-essential-operations.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| rule › Max Munch | 规则 › 最长匹配规则（Max Munch） | 132 | [第 10 章](10-strings-and-regular-expressions.md) |
| rule › of zero | 规则 › 零规则 | 73 | [第 6 章](06-essential-operations.md) |
| run-time | 运行时 | — | [第 4 章](04-error-handling.md) |
| run-time › check | 运行时 › 检查 | 48 | [第 4 章](04-error-handling.md) |
| run-time › error | 运行时 › 错误 | 44 | [第 4 章](04-error-handling.md) |
| rvalue | 右值 | — | [第 6 章](06-essential-operations.md) |
| rvalue › reference | 右值 › 引用 | 78 | [第 6 章](06-essential-operations.md) |
| rvalue › reference `&&` | 右值 › 右值引用（&&） | 77 | [第 6 章](06-essential-operations.md) |

## S

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `s` literal suffix | 字符串字面量后缀 s | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\S`, `regex` | 非空白字符（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\s`, `regex` | 空白字符（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `s`, `regex` | 空白字符记法（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| safe | 安全 | — | [第 19 章](19-history-and-compatibility.md) |
| safe › resource | 安全 › 资源 | 262 | [第 19 章](19-history-and-compatibility.md) |
| safe › type | 安全 › 类型 | 262 | [第 19 章](19-history-and-compatibility.md) |
| safety | 安全 | — | [第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md) |
| safety › memory | 安全 › 内存 | 196 | [第 15 章](15-pointers-and-containers.md) |
| safety › resource | 安全 › 资源 | 78 | [第 6 章](06-essential-operations.md) |
| `same_as`, concept | same\_as：相同类型概念 | 190 | [第 14 章](14-ranges.md) |
| saving space | 节省空间 | 27 | [第 2 章](02-user-defined-types.md) |
| scaling | 缩放 | — | [第 1 章](01-the-basics.md) |
| scaling › operator `/=` | 缩放 › 除法赋值运算符 | 7 | [第 1 章](01-the-basics.md) |
| scaling › operator `∗=` | 缩放 › 乘法赋值运算符 | 7 | [第 1 章](01-the-basics.md) |
| `scanf()` | scanf()：格式化输入 | 149 | [第 11 章](11-input-and-output.md) |
| `scientific` | scientific：科学计数输出格式 | 143 | [第 11 章](11-input-and-output.md) |
| scope | 作用域 | — | [第 1 章](01-the-basics.md) |
| scope › and lifetime | 作用域 › 与生命周期的关系 | 9 | [第 1 章](01-the-basics.md) |
| scope › `class` | 作用域 › 类 | 9 | [第 1 章](01-the-basics.md) |
| scope › local | 作用域 › 局部 | 9 | [第 1 章](01-the-basics.md) |
| scope › namespace | 作用域 › 命名空间 | 9 | [第 1 章](01-the-basics.md) |
| `scoped_lock` | scoped\_lock：作用域锁 | 197 | [第 15 章](15-pointers-and-containers.md) |
| `scoped_lock` › and RAII | scoped\_lock：作用域锁 › 与资源获取即初始化的关系 | 241–242 | [第 18 章](18-concurrency.md) |
| `scoped_lock` › `unique_lock` and | scoped\_lock：作用域锁 › 与 unique\_lock 的关系 | 245 | [第 18 章](18-concurrency.md) |
| `scoped_lock()` | scoped\_lock()：构造作用域锁 | 242 | [第 18 章](18-concurrency.md) |
| `scope_exit` | scope\_exit：作用域退出时执行清理 | 98 | [第 7 章](07-templates.md) |
| search, binary | 二分查找 | 182 | [第 13 章](13-algorithms.md) |
| `seed()`, `random_engine` | 随机数引擎的 seed() | — | — |
| `semiregular`, concept | semiregular：半常规类型概念 | 191 | [第 14 章](14-ranges.md) |
| `Sentinel` example | Sentinel 示例 | 193 | [第 14 章](14-ranges.md) |
| `sentinel_for`, concept | sentinel\_for：适配指定迭代器的哨兵概念 | 192 | [第 14 章](14-ranges.md) |
| separate compilation | 分离编译 | 30 | [第 3 章](03-modularity.md) |
| sequence | 序列 | 174 | [第 13 章](13-algorithms.md) |
| sequence › half-open | 序列 › 左闭右开 | 182 | [第 13 章](13-algorithms.md) |
| `Sequence` example | Sequence 示例 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| `set` | 有序集合 | 168 | [第 12 章](12-containers.md) |
| `<set>` | 有序集合头文件 | 123 | [第 9 章](09-library-overview.md) |
| `set_exception()`, `promise` member | promise 的 set\_exception() 成员函数 | 245 | [第 18 章](18-concurrency.md) |
| `setstate()`, `iostream` | setstate()：设置流状态 | 141 | [第 11 章](11-input-and-output.md) |
| `set_value()`, `promise` member | promise 的 set\_value() 成员函数 | 245 | [第 18 章](18-concurrency.md) |
| SFINAE | 替换失败并非错误（SFINAE） | 221 | [第 16 章](16-utilities.md) |
| `shared_lock` | shared\_lock：共享锁 | 242 | [第 18 章](18-concurrency.md) |
| `shared_mutex` | shared\_mutex：共享互斥量 | 242 | [第 18 章](18-concurrency.md) |
| `shared_ptr` | 共享所有权智能指针 | 197 | [第 15 章](15-pointers-and-containers.md) |
| sharing data task | 任务间共享数据 | 241 | [第 18 章](18-concurrency.md) |
| short-string optimization | 短字符串优化 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| sightseeing tour | 原书前言的游览说明 | — | [前言](00-preface.md) |
| `signed_integral`, concept | signed\_integral：有符号整数类型概念 | 190 | [第 14 章](14-ranges.md) |
| SIMD | 单指令多数据（SIMD） | 183 | [第 13 章](13-algorithms.md) |
| Simula | Simula 语言 | 251, 255 | [第 18 章](18-concurrency.md)、[第 19 章](19-history-and-compatibility.md) |
| `sin()` | 正弦 | 228 | [第 17 章](17-numerics.md) |
| singly-linked list, `forward_list` | forward\_list 单向链表 | 164 | [第 12 章](12-containers.md) |
| `sinh()` | 双曲正弦 | 228 | [第 17 章](17-numerics.md) |
| size of type | 类型大小 | 6 | [第 1 章](01-the-basics.md) |
| `size()` | 元素数量 | 83, 169 | [第 6 章](06-essential-operations.md)、[第 12 章](12-containers.md) |
| `size()` › `array` | 元素数量 › std::array：定长数组容器 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `sized_range`, concept | sized\_range：可取得大小的范围概念 | 193 | [第 14 章](14-ranges.md) |
| `sized_sentinel_for`, concept | sized\_sentinel\_for：可计算距离的哨兵概念 | 192 | [第 14 章](14-ranges.md) |
| `sizeof` | 对象或类型的字节数 | 6 | [第 1 章](01-the-basics.md) |
| `sizeof()` | 查询类型大小 | 217 | [第 16 章](16-utilities.md) |
| `size_t` | 大小类型 | 100, 234 | [第 7 章](07-templates.md)、[第 17 章](17-numerics.md) |
| smart pointer | 智能指针 | 84, 197, 220 | [第 6 章](06-essential-operations.md)、[第 15 章](15-pointers-and-containers.md)、[第 16 章](16-utilities.md) |
| `smatch` | smatch：字符串正则匹配结果 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| `sort()` | 排序 | 173, 182 | [第 13 章](13-algorithms.md) |
| `sortable`, concept | sortable：可排序概念 | 192 | [第 14 章](14-ranges.md) |
| `source_location` | source\_location：源代码位置 | — | [第 16 章](16-utilities.md) |
| `source_location` › `file_name()` | source\_location：源代码位置 › file\_name()：文件名 | 222 | [第 16 章](16-utilities.md) |
| `source_location` › `function_name()` | source\_location：源代码位置 › function\_name()：函数名 | 222 | [第 16 章](16-utilities.md) |
| `source_location` › `line()` | source\_location：源代码位置 › line()：行号 | 222 | [第 16 章](16-utilities.md) |
| space, saving | 节省空间 | 27 | [第 2 章](02-user-defined-types.md) |
| `space`, `regex` | 空白字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| spaceship operator `<=>` | 三路比较运算符（&lt;=&gt;） | 81 | [第 6 章](06-essential-operations.md) |
| `span` | span：连续元素的非拥有视图 | — | [第 15 章](15-pointers-and-containers.md) |
| `span` › and range-`for` | span：连续元素的非拥有视图 › 与范围 for 的关系 | 200 | [第 15 章](15-pointers-and-containers.md) |
| `span` › range-checking | span：连续元素的非拥有视图 › 范围检查 | 200 | [第 15 章](15-pointers-and-containers.md) |
| `span` › `string_view` and | span：连续元素的非拥有视图 › 与 string\_view 的关系 | 200 | [第 15 章](15-pointers-and-containers.md) |
| `spanstream` C+23 | spanstream 与 C++23（原文 C+23） | 149 | [第 11 章](11-input-and-output.md) |
| special mathematical functions | 特殊数学函数 | 228 | [第 17 章](17-numerics.md) |
| specialization | 特化 | 89 | [第 7 章](07-templates.md) |
| specialized container | 专用容器 | 201 | [第 15 章](15-pointers-and-containers.md) |
| `sph_bessel()` | sph\_bessel()：球贝塞尔函数 | 228 | [第 17 章](17-numerics.md) |
| `split_view` | split\_view：按分隔符拆分的视图 | 187 | [第 14 章](14-ranges.md) |
| `sqrt()` | 平方根 | 228 | [第 17 章](17-numerics.md) |
| `<sstream>` | 字符串流头文件 | 123, 147 | [第 9 章](09-library-overview.md)、[第 11 章](11-input-and-output.md) |
| standard | 标准 | — | [第 1 章](01-the-basics.md)、[第 9 章](09-library-overview.md)、[第 12 章](12-containers.md)、[第 13 章](13-algorithms.md)、[第 17 章](17-numerics.md)、[第 19 章](19-history-and-compatibility.md) |
| standard › ISO C++ | 标准 › ISO C++ 标准 | 2 | [第 1 章](01-the-basics.md) |
| standard › library | 标准 › 库 | 119 | [第 9 章](09-library-overview.md) |
| standard › library algorithm | 标准 › 库算法 | 181 | [第 13 章](13-algorithms.md) |
| standard › library, C++ | 标准 › C++ 库 | 2 | [第 1 章](01-the-basics.md) |
| standard › library, C with Classes | 标准 › 带类的 C 的库 | 259 | [第 19 章](19-history-and-compatibility.md) |
| standard › library, C++98 | 标准 › C++98 库 | 259 | [第 19 章](19-history-and-compatibility.md) |
| standard › library container | 标准 › 库容器 | 168 | [第 12 章](12-containers.md) |
| standard › library facilities | 标准 › 库设施 | 120 | [第 9 章](09-library-overview.md) |
| standard › library header | 标准 › 库头文件 | 121, 123 | [第 9 章](09-library-overview.md) |
| standard › library `module` | 标准 › 标准库模块 | 123 | [第 9 章](09-library-overview.md) |
| standard › library `std` | 标准 › std 标准库 | 121 | [第 9 章](09-library-overview.md) |
| standard › library suffix | 标准 › 标准库字面量后缀 | 121 | [第 9 章](09-library-overview.md) |
| standard › mathematical function | 标准 › 标准数学函数 | 228 | [第 17 章](17-numerics.md) |
| standardization, C++ | C++ 标准化 | 260 | [第 19 章](19-history-and-compatibility.md) |
| state | 状态 | — | [第 11 章](11-input-and-output.md)、[第 16 章](16-utilities.md) |
| state › I/O | 状态 › 输入／输出 | 141 | [第 11 章](11-input-and-output.md) |
| state › moved-from | 状态 › 移动操作后的源对象状态 | 224 | [第 16 章](16-utilities.md) |
| statement | 语句 | — | [第 1 章](01-the-basics.md) |
| statement › `for` | 语句 › for 循环 | 12 | [第 1 章](01-the-basics.md) |
| statement › `if` | 语句 › if 条件语句 | 14 | [第 1 章](01-the-basics.md) |
| statement › range `for` | 语句 › 范围 for 循环 | 12 | [第 1 章](01-the-basics.md) |
| statement › `switch` | 语句 › switch 分支语句 | 15 | [第 1 章](01-the-basics.md) |
| statement › `while` | 语句 › while 循环 | 14 | [第 1 章](01-the-basics.md) |
| `static_assert` | 静态断言 | 234 | [第 17 章](17-numerics.md) |
| `static_assert` › and `concept` | 静态断言 › 与概念的关系 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| `static_assert` › assertion | 静态断言 › 断言 | 50 | [第 4 章](04-error-handling.md) |
| `static_cast` | 静态类型转换 | 59 | [第 5 章](05-classes.md) |
| `std` | std：标准库命名空间／模块 | — | [第 1 章](01-the-basics.md)、[第 3 章](03-modularity.md)、[第 9 章](09-library-overview.md)、[附录 A](20-module-std.md) |
| `std` › `module` | std：标准库命名空间／模块 › 模块 | 34, 277 | [第 3 章](03-modularity.md)、[附录 A](20-module-std.md) |
| `std` › `namespace` | std：标准库命名空间／模块 › 命名空间 | 3, 36, 121 | [第 1 章](01-the-basics.md)、[第 3 章](03-modularity.md)、[第 9 章](09-library-overview.md) |
| `std` › standard library | std：标准库命名空间／模块 › 标准库 | 121 | [第 9 章](09-library-overview.md) |
| `std` › sub-namespaces | std：标准库命名空间／模块 › 子命名空间 | 121 | [第 9 章](09-library-overview.md) |
| `std::byte` byte | 字节类型 std::byte | 224 | [第 16 章](16-utilities.md) |
| `std.compat`, `module` | std.compat 模块 | 277 | [附录 A](20-module-std.md) |
| `<stdexcept>` | 标准异常头文件 | 123 | [第 9 章](09-library-overview.md) |
| `std.h` | std.h：原书自定义兼容头文件 | 278 | [附录 A](20-module-std.md) |
| `stem()` | stem()：取得路径主文件名 | 152 | [第 11 章](11-input-and-output.md) |
| STL | 标准模板库 | 259 | [第 19 章](19-history-and-compatibility.md) |
| stopping `thread` | 停止线程 | 248 | [第 18 章](18-concurrency.md) |
| `stop_requested()` | stop\_requested()：查询停止请求 | 249 | [第 18 章](18-concurrency.md) |
| `stop_source` | stop\_source：停止请求源 | 249 | [第 18 章](18-concurrency.md) |
| `stop_token` | stop\_token：停止令牌 | 248 | [第 18 章](18-concurrency.md) |
| store, free | 自由存储区 | 57 | [第 5 章](05-classes.md) |
| `strict_weak_order`, concept | strict\_weak\_order：严格弱序概念 | 191 | [第 14 章](14-ranges.md) |
| string | 字符串 | — | [第 1 章](01-the-basics.md)、[第 7 章](07-templates.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| string › C-style | 字符串 › C 风格 | 13 | [第 1 章](01-the-basics.md) |
| string › literal `"` | 字符串 › 字符串字面量（双引号） | 3 | [第 1 章](01-the-basics.md) |
| string › literal, raw | 字符串 › 原始字面量 | 130 | [第 10 章](10-strings-and-regular-expressions.md) |
| string › literal template argument | 字符串 › 字符串字面量模板实参 | 91 | [第 7 章](07-templates.md) |
| string › literal, type of | 字符串 › 字面量的类型 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| string › Unicode | 字符串 › 统一码 | 128 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` | std::string：字符串类型 | 125 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › `[]` | std::string：字符串类型 › 下标／数组声明 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › `==` | std::string：字符串类型 › 相等比较 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › append `+=` | std::string：字符串类型 › 追加（+=） | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › assignment `=` | std::string：字符串类型 › 赋值（=） | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › concatenation `+` | std::string：字符串类型 › 拼接（+） | 125 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › implementation | std::string：字符串类型 › 实现 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › input | std::string：字符串类型 › 输入 | 140 | [第 11 章](11-input-and-output.md) |
| `string` › output | std::string：字符串类型 › 输出 | 140 | [第 11 章](11-input-and-output.md) |
| `string` › `replace()` | std::string：字符串类型 › 替换 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string` › `substr()` | std::string：字符串类型 › 子串 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| `<string>` | 字符串头文件 | 123, 125 | [第 9 章](09-library-overview.md)、[第 10 章](10-strings-and-regular-expressions.md) |
| `string_literals`, `literals` | string\_literals 命名空间 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| `stringstream` | stringstream：字符串输入／输出流 | 147 | [第 11 章](11-input-and-output.md) |
| `string_view` | string\_view：字符串的非拥有视图 | 128 | [第 10 章](10-strings-and-regular-expressions.md) |
| `string_view` › and `span` | string\_view：字符串的非拥有视图 › 与 span 的关系 | 200 | [第 15 章](15-pointers-and-containers.md) |
| `string_view_literals`, `literals` | string\_view\_literals 命名空间 | 129 | [第 10 章](10-strings-and-regular-expressions.md) |
| `strstream` deprecated | strstream：标准中已弃用的旧字符串流 | 148, 267 | [第 11 章](11-input-and-output.md)、[第 19 章](19-history-and-compatibility.md) |
| `struct` | struct：结构体声明 | 22 | [第 2 章](02-user-defined-types.md) |
| `struct` › `class` and | struct：结构体声明 › class 与 struct | 25 | [第 2 章](02-user-defined-types.md) |
| `struct` › `union` and | struct：结构体声明 › union 与 struct | 27 | [第 2 章](02-user-defined-types.md) |
| structured binding | 结构化绑定 | 41 | [第 3 章](03-modularity.md) |
| style | 风格 | — | [第 19 章](19-history-and-compatibility.md) |
| style › C++ | 风格 › C++ 语言 | 269 | [第 19 章](19-history-and-compatibility.md) |
| style › C | 风格 › C 语言 | 269 | [第 19 章](19-history-and-compatibility.md) |
| subclass, superclass and | 父类与子类 | 61 | [第 5 章](05-classes.md) |
| sub-namespaces, `std` | std 的子命名空间 | 121 | [第 9 章](09-library-overview.md) |
| subscript operator `[]` | 下标运算符（\[\]） | 25 | [第 2 章](02-user-defined-types.md) |
| subscripting, `[]` | 下标访问（\[\]） | 169 | [第 12 章](12-containers.md) |
| `substr()`, `string` | string 的子串操作 | 126 | [第 10 章](10-strings-and-regular-expressions.md) |
| suffix | 后缀 | 84 | [第 6 章](06-essential-operations.md) |
| suffix › `return` type | 后缀 › 返回类型 | 263 | [第 19 章](19-history-and-compatibility.md) |
| suffix › `return` type | 后缀 › 返回类型 | 40 | [第 3 章](03-modularity.md) |
| suffix › `s` literal | 后缀 › 字符串字面量后缀 s | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| suffix › standard library | 后缀 › 标准库 | 121 | [第 9 章](09-library-overview.md) |
| suffix › `sv` literal | 后缀 › 字符串视图字面量后缀 sv | 129 | [第 10 章](10-strings-and-regular-expressions.md) |
| suffix › time | 后缀 › 时间 | 214 | [第 16 章](16-utilities.md) |
| `sum()` example | sum() 示例 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| superclass and subclass | 父类与子类 | 61 | [第 5 章](05-classes.md) |
| `sv` literal suffix | 字符串视图字面量后缀 sv | 129 | [第 10 章](10-strings-and-regular-expressions.md) |
| `swap()` | swap()：交换 | 84 | [第 6 章](06-essential-operations.md) |
| `swappable`, concept | swappable：可交换概念 | 190 | [第 14 章](14-ranges.md) |
| `swappable_with`, concept | swappable\_with：跨类型可交换概念 | 190 | [第 14 章](14-ranges.md) |
| `switch` statement | switch 语句 | 15 | [第 1 章](01-the-basics.md) |
| `synchronized_pool_resource` | synchronized\_pool\_resource：同步内存池资源 | 167 | [第 12 章](12-containers.md) |
| `syncstream` | 同步流设施（正文使用 std::osyncstream） | 149 | [第 11 章](11-input-and-output.md) |
| `sync_with_stdio()` | sync\_with\_stdio()：设置与 C 标准流的同步关系 | 149 | [第 11 章](11-input-and-output.md) |
| syntax, `[[]]` attribute | 属性语法（\[\[...\]\]） | 263 | [第 19 章](19-history-and-compatibility.md) |
| `system_clock` | system\_clock：系统时钟 | 214 | [第 16 章](16-utilities.md) |

## T

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| table, hash | 散列表 | 165 | [第 12 章](12-containers.md) |
| tagged `union` | 带标签的联合体 | 28 | [第 2 章](02-user-defined-types.md) |
| `take()` | take()：选取范围前缀 | 189 | [第 14 章](14-ranges.md) |
| `take_view` | take\_view：选取前缀的视图 | 186–187 | [第 14 章](14-ranges.md) |
| `tanh()` | 双曲正切 | 228 | [第 17 章](17-numerics.md) |
| task | 任务 | — | [第 18 章](18-concurrency.md) |
| task › and `thread` | 任务 › 与线程的关系 | 238 | [第 18 章](18-concurrency.md) |
| task › communication | 任务 › 通信 | 245 | [第 18 章](18-concurrency.md) |
| task › passing data to | 任务 › 传入数据 | 239 | [第 18 章](18-concurrency.md) |
| task › returning results from | 任务 › 返回结果 | 240 | [第 18 章](18-concurrency.md) |
| task › sharing data | 任务 › 共享数据 | 241 | [第 18 章](18-concurrency.md) |
| `task` example | task 示例 | 253 | [第 18 章](18-concurrency.md) |
| `tau` example | tau 示例 | 235 | [第 17 章](17-numerics.md) |
| TC++PL | 《C++ 程序设计语言》 | 256 | [第 19 章](19-history-and-compatibility.md) |
| template | 模板 | — | [第 7 章](07-templates.md) |
| template › argument, string literal | 模板 › 字符串字面量模板实参 | 91 | [第 7 章](07-templates.md) |
| template › type safty | 模板 › 类型安全（原文 type safty） | 90 | [第 7 章](07-templates.md) |
| `template` | 模板 | 87 | [第 7 章](07-templates.md) |
| `template` › `...`, variadic | 模板 › 可变参数模板（...） | 114 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › alias | 模板 › 别名 | 100 | [第 7 章](07-templates.md) |
| `template` › argument, constrained | 模板 › 受约束的模板实参 | 90 | [第 7 章](07-templates.md) |
| `template` › argument, default | 模板 › 默认实参 | 108 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › `class` | 模板 › 类 | 88 | [第 7 章](07-templates.md) |
| `template` › compilation model | 模板 › 编译模型 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › constrained | 模板 › 受约束 | 90 | [第 7 章](07-templates.md) |
| `template` › debugging | 模板 › 模板调试 | 113 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › definition checking | 模板 › 模板定义检查 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › `extern` | 模板 › 显式实例化声明 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `template` › function | 模板 › 函数 | 93 | [第 7 章](07-templates.md) |
| `template` › instantiation time | 模板 › 模板实例化时间 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › notation | 模板 › 表示法 | 105 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › purpose | 模板 › 用途 | 103 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › requirement | 模板 › 要求 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| `template` › variable | 模板 › 变量 | 99 | [第 7 章](07-templates.md) |
| `template` › `virtual` | 模板 › virtual：虚函数说明符 | 94 | [第 7 章](07-templates.md) |
| `terminate()` termination | terminate()：调用终止处理器以终止程序 | 225 | [第 16 章](16-utilities.md) |
| termination | 终止 | 48 | [第 4 章](04-error-handling.md) |
| termination › `exit()` | 终止 › exit()：正常终止 | 225 | [第 16 章](16-utilities.md) |
| termination › `quick_exit()` | 终止 › quick\_exit()：快速终止 | 225 | [第 16 章](16-utilities.md) |
| termination › `terminate()` | 终止 › terminate()：调用终止处理器以终止程序 | 225 | [第 16 章](16-utilities.md) |
| `this` | this：当前对象指针 | 76 | [第 6 章](06-essential-operations.md) |
| `[this]` and `[∗this]` | \[this\] 与 \[\*this\] 捕获 | 95 | [第 7 章](07-templates.md) |
| `thread` | 线程 | — | [第 18 章](18-concurrency.md) |
| `thread` › `join()` | 线程 › 等待线程结束 | 238 | [第 18 章](18-concurrency.md) |
| `thread` › `packaged_task` | 线程 › 封装任务 | 247 | [第 18 章](18-concurrency.md) |
| `thread` › stopping | 线程 › 停止线程 | 248 | [第 18 章](18-concurrency.md) |
| `thread` › task and | 线程 › 与任务的关系 | 238 | [第 18 章](18-concurrency.md) |
| `<thread>` | 线程头文件 | 123, 238 | [第 9 章](09-library-overview.md)、[第 18 章](18-concurrency.md) |
| `thread_local` | 线程存储期说明符 | 264 | [第 19 章](19-history-and-compatibility.md) |
| `three_way_comparable`, concept | three\_way\_comparable：支持三路比较的概念 | 190 | [第 14 章](14-ranges.md) |
| `three_way_comparable_with`, concept | three\_way\_comparable\_with：跨类型三路比较概念 | 190 | [第 14 章](14-ranges.md) |
| time | 时间 | 214 | [第 16 章](16-utilities.md) |
| time › suffix | 时间 › 后缀 | 214 | [第 16 章](16-utilities.md) |
| time › `template` instantiation | 时间 › 模板实例化 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |
| timeline, C++ | C++ 时间线 | 256 | [第 19 章](19-history-and-compatibility.md) |
| `time_point` | 时间点 | 214 | [第 16 章](16-utilities.md) |
| `time_zone` | time\_zone：时区 | 216 | [第 16 章](16-utilities.md) |
| timing, `clock` | 时钟计时 | 243 | [第 18 章](18-concurrency.md) |
| to hardware, mapping | 映射到硬件 | 16 | [第 1 章](01-the-basics.md) |
| `totally_ordered`, concept | totally\_ordered：全序概念 | 190 | [第 14 章](14-ranges.md) |
| `totally_ordered_with`, concept | totally\_ordered\_with：跨类型全序概念 | 190 | [第 14 章](14-ranges.md) |
| tour, sightseeing | 原书前言的游览说明 | — | [前言](00-preface.md) |
| `transform_reduce()` | transform\_reduce()：变换后归约 | 229 | [第 17 章](17-numerics.md) |
| `transform_view` | transform\_view：逐项变换的视图 | 187 | [第 14 章](14-ranges.md) |
| translation unit | 翻译单元 | 32 | [第 3 章](03-modularity.md) |
| `try` | 异常处理语句块 | — | [第 4 章](04-error-handling.md)、[第 12 章](12-containers.md) |
| `try` › block | 异常处理语句块 › 语句块 | 44 | [第 4 章](04-error-handling.md) |
| `try` › block as function body | 异常处理语句块 › 以 try 语句块作为函数体 | 161 | [第 12 章](12-containers.md) |
| `try`-block, RAII and | RAII 与 try 块 | 48 | [第 4 章](04-error-handling.md) |
| `try`-statement, RAII and | RAII 与 try 语句 | 45 | [第 4 章](04-error-handling.md) |
| type | 类型 | 6 | [第 1 章](01-the-basics.md) |
| type › alias | 类型 › 别名 | 234 | [第 17 章](17-numerics.md) |
| type › argument | 类型 › 实参 | 90 | [第 7 章](07-templates.md) |
| type › associate | 类型 › 关联类型 | 222 | [第 16 章](16-utilities.md) |
| type › built-in | 类型 › 内建类型 | 21 | [第 2 章](02-user-defined-types.md) |
| type › `concept` and | 类型 › 与概念的关系 | 111 | [第 8 章](08-concepts-and-generic-programming.md) |
| type › concepts | 类型 › 概念 | 190 | [第 14 章](14-ranges.md) |
| type › concrete | 类型 › 具体 | 54 | [第 5 章](05-classes.md) |
| type › conversion, explicit | 类型 › 显式转换 | 59 | [第 5 章](05-classes.md) |
| type › file | 类型 › 文件 | 154 | [第 11 章](11-input-and-output.md) |
| type › function | 类型 › 类型函数 | 217 | [第 16 章](16-utilities.md) |
| type › fundamental | 类型 › 基本 | 6 | [第 1 章](01-the-basics.md) |
| type › generator | 类型 › 生成器 | 221 | [第 16 章](16-utilities.md) |
| type › `get<>()` by | 类型 › get&lt;&gt;() 按类型获取 | 207 | [第 15 章](15-pointers-and-containers.md) |
| type › input of user-defined | 类型 › 用户自定义类型的输入 | 141 | [第 11 章](11-input-and-output.md) |
| type › move-only | 类型 › 仅可移动类型 | 223 | [第 16 章](16-utilities.md) |
| type › of string literal | 类型 › 字符串字面量的类型 | 127 | [第 10 章](10-strings-and-regular-expressions.md) |
| type › output of user-defined | 类型 › 用户自定义类型的输出 | 141 | [第 11 章](11-input-and-output.md) |
| type › parameterized | 类型 › 参数化 | 88 | [第 7 章](07-templates.md) |
| type › polymorphic | 类型 › 多态 | 60 | [第 5 章](05-classes.md) |
| type › predicate | 类型 › 谓词 | 218 | [第 16 章](16-utilities.md) |
| type › safe | 类型 › 安全 | 262 | [第 19 章](19-history-and-compatibility.md) |
| type › safty template | 类型 › 模板类型安全（原文 safty template） | 90 | [第 7 章](07-templates.md) |
| type › size of | 类型 › 大小 | 6 | [第 1 章](01-the-basics.md) |
| type › user-defined | 类型 › 用户定义 | 21 | [第 2 章](02-user-defined-types.md) |
| `typename` | 类型名说明符 | 88, 177 | [第 7 章](07-templates.md)、[第 13 章](13-algorithms.md) |
| `<type_traits>` | 类型特征头文件 | 218 | [第 16 章](16-utilities.md) |
| typing, duck | 鸭子类型 | 117 | [第 8 章](08-concepts-and-generic-programming.md) |

## U

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `\U`, `regex` | 非大写字母（正则表达式，保留原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\u`, `regex` | 大写字母（正则表达式，保留原书记法） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| UDL, user-defined literal | 用户自定义字面量（UDL） | 84 | [第 6 章](06-essential-operations.md) |
| `uint_least64_t` | uint\_least64\_t：至少 64 位无符号整数 | 234 | [第 17 章](17-numerics.md) |
| `unget()`, `iostream` | unget()：退回输入字符 | 141 | [第 11 章](11-input-and-output.md) |
| Unicode string | 统一码字符串 | 128 | [第 10 章](10-strings-and-regular-expressions.md) |
| `uniform_int_distribution` | 均匀整数分布 | 231 | [第 17 章](17-numerics.md) |
| uninitialized | 未初始化 | 8 | [第 1 章](01-the-basics.md) |
| `union` | union：联合体声明 | 27 | [第 2 章](02-user-defined-types.md) |
| `union` › and `struct` | union：联合体声明 › 与 struct 的关系 | 27 | [第 2 章](02-user-defined-types.md) |
| `union` › and `variant` | union：联合体声明 › 与 variant 的关系 | 28 | [第 2 章](02-user-defined-types.md) |
| `union` › tagged | union：联合体声明 › 带标签的联合体 | 28 | [第 2 章](02-user-defined-types.md) |
| `unique_copy()` | 去除相邻重复项并拷贝 | 173, 182 | [第 13 章](13-algorithms.md) |
| `unique_lock` | 可控制的独占锁 | 242, 244 | [第 18 章](18-concurrency.md) |
| `unique_lock` › and `scoped_lock` | 可控制的独占锁 › 与 scoped\_lock 的关系 | 245 | [第 18 章](18-concurrency.md) |
| `unique_ptr` | 独占所有权智能指针 | 68, 197 | [第 5 章](05-classes.md)、[第 15 章](15-pointers-and-containers.md) |
| `[[unlikely]]` attribute | \[\[unlikely\]\] 属性 | 265 | [第 19 章](19-history-and-compatibility.md) |
| `unordered_map` | 无序键值映射 | 165, 168 | [第 12 章](12-containers.md) |
| `unordered_map` › `hash<>` | 无序键值映射 › hash&lt;&gt;：哈希函数对象 | 84 | [第 6 章](06-essential-operations.md) |
| `unordered_map` › `map` and | 无序键值映射 › 与 map 的关系 | 166 | [第 12 章](12-containers.md) |
| `<unordered_map>` | 无序映射头文件 | 123 | [第 9 章](09-library-overview.md) |
| `unordered_multimap` | 允许重复键的无序映射 | 168 | [第 12 章](12-containers.md) |
| `unordered_multiset` | 允许重复值的无序集合 | 168 | [第 12 章](12-containers.md) |
| `unordered_set` | 无序集合 | 168 | [第 12 章](12-containers.md) |
| `unsigned` | 无符号类型 | 6 | [第 1 章](01-the-basics.md) |
| `unsigned_integral`, concept | unsigned\_integral：无符号整数类型概念 | 190 | [第 14 章](14-ranges.md) |
| `upper`, `regex` | 大写字母字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| use | 使用 | — | [第 8 章](08-concepts-and-generic-programming.md)、[第 19 章](19-history-and-compatibility.md) |
| use › C++ | 使用 › C++ 语言 | 262 | [第 19 章](19-history-and-compatibility.md) |
| use › `concept` | 使用 › 概念 | 104 | [第 8 章](08-concepts-and-generic-programming.md) |
| user-defined | 用户定义 | — | [第 2 章](02-user-defined-types.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 11 章](11-input-and-output.md)、[第 19 章](19-history-and-compatibility.md) |
| user-defined › literal | 用户定义 › 字面量 | 264 | [第 19 章](19-history-and-compatibility.md) |
| user-defined › literal UDL | 用户定义 › 用户自定义字面量（UDL） | 84 | [第 6 章](06-essential-operations.md) |
| user-defined › operator | 用户定义 › 运算符 | 57 | [第 5 章](05-classes.md) |
| user-defined › type | 用户定义 › 类型 | 21 | [第 2 章](02-user-defined-types.md) |
| user-defined › type, input of | 用户定义 › 用户自定义类型的输入 | 141 | [第 11 章](11-input-and-output.md) |
| user-defined › type, output of | 用户定义 › 用户自定义类型的输出 | 141 | [第 11 章](11-input-and-output.md) |
| `using` | using：别名、声明或指令 | — | [第 2 章](02-user-defined-types.md)、[第 3 章](03-modularity.md)、[第 7 章](07-templates.md) |
| `using` › alias | using：别名、声明或指令 › 别名 | 100 | [第 7 章](07-templates.md) |
| `using` › declaration | using：别名、声明或指令 › 声明 | 36 | [第 3 章](03-modularity.md) |
| `using` › directive | using：别名、声明或指令 › using 指令 | 36 | [第 3 章](03-modularity.md) |
| `using` › `enum` | using：别名、声明或指令 › enum：枚举声明 | 26 | [第 2 章](02-user-defined-types.md) |
| usual arithmetic conversions | 通常算术转换 | 7 | [第 1 章](01-the-basics.md) |
| `<utility>` | 通用工具头文件 | 123, 206 | [第 9 章](09-library-overview.md)、[第 15 章](15-pointers-and-containers.md) |

## V

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `valarray` | 数值数组 | 233 | [第 17 章](17-numerics.md) |
| `<valarray>` | 数值数组头文件 | 233 | [第 17 章](17-numerics.md) |
| value | 值 | 6 | [第 1 章](01-the-basics.md) |
| value › argument | 值 › 实参 | 90 | [第 7 章](07-templates.md) |
| value › key and | 值 › 与键的关系 | 164 | [第 12 章](12-containers.md) |
| value › mapped type | 值 › 映射值类型 | 164 | [第 12 章](12-containers.md) |
| value › `return`, function | 值 › 函数按值返回 | 72 | [第 6 章](06-essential-operations.md) |
| values, multiple `return` | 多个返回值 | 41 | [第 3 章](03-modularity.md) |
| `Value_type` example | Value\_type 示例 | 109 | [第 8 章](08-concepts-and-generic-programming.md) |
| `value_type` | 元素值类型 | 100, 169 | [第 7 章](07-templates.md)、[第 12 章](12-containers.md) |
| variable | 变量 | 5–6 | [第 1 章](01-the-basics.md) |
| variable › `concept` and | 变量 › 与概念的关系 | 111 | [第 8 章](08-concepts-and-generic-programming.md) |
| variable › `template` | 变量 › 模板 | 99 | [第 7 章](07-templates.md) |
| variadic `template ...` | 可变参数模板（...） | 114 | [第 8 章](08-concepts-and-generic-programming.md) |
| `variant` | variant：类型安全的联合体 | 209 | [第 15 章](15-pointers-and-containers.md) |
| `variant` › `union` and | variant：类型安全的联合体 › 与 union 的关系 | 28 | [第 2 章](02-user-defined-types.md) |
| `Vec` | 带范围检查的向量示例 | — | [第 12 章](12-containers.md) |
| `Vec` › example | 带范围检查的向量示例 › 示例 | 161 | [第 12 章](12-containers.md) |
| `Vec` › range checking | 带范围检查的向量示例 › 范围检查 | 161 | [第 12 章](12-containers.md) |
| vector arithmetic | 向量算术 | 233 | [第 17 章](17-numerics.md) |
| `Vector` example | Vector 示例 | 22–23, 29, 33–34, 57–58, 73, 75, 77, 88–89, 91–92, 100 | [第 2 章](02-user-defined-types.md)、[第 3 章](03-modularity.md)、[第 5 章](05-classes.md)、[第 6 章](06-essential-operations.md)、[第 7 章](07-templates.md) |
| `vector` | std::vector：动态数组容器 | 158, 168 | [第 12 章](12-containers.md) |
| `vector` › `array` vs. | std::vector：动态数组容器 › 与 std::array 的比较 | 203 | [第 15 章](15-pointers-and-containers.md) |
| `<vector>` | 动态数组容器头文件 | 123 | [第 9 章](09-library-overview.md) |
| `vector<bool>` | 布尔向量特化 | 201 | [第 15 章](15-pointers-and-containers.md) |
| vectorized | 向量化执行 | 183 | [第 13 章](13-algorithms.md) |
| `vformat()` | vformat()：运行时格式化接口 | 146 | [第 11 章](11-input-and-output.md) |
| view | view：视图 | 186 | [第 14 章](14-ranges.md) |
| `view`, concept | view：视图概念 | 193 | [第 14 章](14-ranges.md) |
| `views`, `namespace` | views 命名空间 | 188 | [第 14 章](14-ranges.md) |
| `virtual` | virtual：虚函数说明符 | 60 | [第 5 章](05-classes.md) |
| `virtual` › destructor | virtual：虚函数说明符 › 虚析构函数 | 65 | [第 5 章](05-classes.md) |
| `virtual` › function, implementation of | virtual：虚函数说明符 › 虚函数的实现 | 62 | [第 5 章](05-classes.md) |
| `virtual` › function table `vtbl` | virtual：虚函数说明符 › 虚函数表（vtbl） | 62 | [第 5 章](05-classes.md) |
| `virtual` › pure | virtual：虚函数说明符 › 纯虚 | 60 | [第 5 章](05-classes.md) |
| `virtual` › `template` | virtual：虚函数说明符 › 模板 | 94 | [第 7 章](07-templates.md) |
| `void∗`incompatibility | void\* 的兼容性差异 | 270 | [第 19 章](19-history-and-compatibility.md) |
| `void return` type | void 返回类型 | 4 | [第 1 章](01-the-basics.md) |
| `vtbl`, `virtual` function table | 虚函数表（vtbl） | 62 | [第 5 章](05-classes.md) |

## W

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `w`, `regex` | 单词字符记法（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\W`, `regex` | 非单词字符（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `\w`, `regex` | 单词字符（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |
| `wait()`, `condition_variable` | condition\_variable 的 wait() 成员函数 | 244 | [第 18 章](18-concurrency.md) |
| `weekday` | weekday：星期类型 | 214 | [第 16 章](16-utilities.md) |
| WG21 | ISO C++ 标准化工作组 | 256 | [第 19 章](19-history-and-compatibility.md) |
| `while` statement | while 语句 | 14 | [第 1 章](01-the-basics.md) |
| whitespace | 空白字符 | 139 | [第 11 章](11-input-and-output.md) |

## X

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| `:x`, `format()` | format() 的十六进制整数格式（:x） | 145 | [第 11 章](11-input-and-output.md) |
| X3J16 | ANSI C++ 标准化委员会 | 260 | [第 19 章](19-history-and-compatibility.md) |
| `xdigit`, `regex` | 十六进制数字字符类（正则表达式） | 133 | [第 10 章](10-strings-and-regular-expressions.md) |

## Y

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| year | year：年份类型 | 214 | [第 16 章](16-utilities.md) |

## Z

| 原英文词条及层级 | 中文 | 原书页码 | 笔记章节 |
|---|---|---|---|
| zero, rule of | 零规则 | 73 | [第 6 章](06-essential-operations.md) |
| `zoned_time` | zoned\_time：带时区的时间点 | 216 | [第 16 章](16-utilities.md) |

## 原书索引说明

下面这些拼写已与 PDF 核对。英文列保留原书写法；继续查资料时，请使用列出的正确名称。

| 原索引词条 | 说明 |
|---|---|
| C+23, spanstream；spanstream C+23 | 应为 C++23；字符串缓冲区流在 C++23 标准库中引入 |
| mopyable；mopyable, concept | 正文 191 页使用 copyable；正确标准概念为 std::copyable |
| bounded_range；bounded_range, concept | 正文 193 页使用 common_range；对应标准概念为 std::ranges::common_range |
| is_same_of_v | 正文 218 页使用 is_same_v；正确类型特征为 std::is_same_v |
| precison() | 正确拼写为 precision()，用于设置或查询流精度 |
| rieman_zeta() | 正文 228 页使用 riemann_zeta()；正确函数为 std::riemann_zeta() |
| type safty；safty template | safty 应为 safety，表示类型安全 |
| syncstream | 正文 149 页使用 osyncstream；实际标准类型为 std::osyncstream，头文件为 <syncstream> |
| `\l`、`\L`、`\u`、`\U` | 保留原书记法；这些写法不是默认 ECMAScript 正则语法的标准字符类，小写和大写类别可用 `[[:lower:]]`、`[[:upper:]]` 表示 |
| random_engine seed()；seed(), random_engine | 原索引未列页码，也没有子项；此处保留 — |
| sightseeing tour；tour, sightseeing | 原索引未列页码，也没有子项；笔记链接指向前言 |
| associative array – see map；dictionary – see map | 原索引要求参见 map；保留交叉引用，不添加原书页码 |

名称相似，也可能指不同内容。例如，`Boolean` 是作者定义的概念，`Vector` 是教学示例中的类型。
标准库提供的是 `std::vector`、`std::array` 和 `std::string` 等类型。查找时要连同命名空间一起看。

`deprecated` 要结合正文理解：它可能在说“不推荐使用”，也可能在说标准已正式弃用。
`[[deprecated]]` 则是一个属性，可以写在自己定义的函数、类等声明上，提醒使用者少用它。给自己的声明加这个属性，并不表示标准库也弃用了某项功能。

`strstream` 是 C++20、C++23 中已正式弃用的旧库组件。
原书说“不推荐 C 风格写法”，并不是说标准弃用了所有 C 接口。
`removed` 讨论的是标准已删除的具体写法，例如旧的 export 模板语法。

现在模块中的 `export` 与旧的 export 模板语法是两种用法，不能混在一起理解。
C++20 加入模块语法；标准库模块 `std`、`std.compat` 到 C++23 才加入。
标准库中的 `std::scope_exit` 也是 C++23 加入的。

## 来源与验证

原书索引有 19 页，每页按先左栏、后右栏的顺序核对。
原排版有 1933 行，其中两处只是页码换行；合并后共有 1931 个词条。
每一行的英文、中文、页码和细分关系都已检查，表格格式也用 Markdown 解析器复核过。

索引用来查名称，其中没有需要运行的程序。
查原书正文或索引时，PDF 页码等于印刷页码加 13；前言使用罗马数字页码，要另外对照。
