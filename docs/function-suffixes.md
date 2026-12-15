# C++ 函数末尾的关键字：从调用方式看含义

先看最常用的五项，再看它们怎样组合。
每个完整程序独立保存为 `.cpp` 编译，默认按 C++23 验证。
需要查完整语法、版本和边界时，阅读[完整参考](function-suffixes-reference.md)。

| 写法 | 先回答这个问题 |
|---|---|
| `const` | 这个函数能不能通过只读对象调用？ |
| `noexcept` | 异常能不能从这个函数传出去？ |
| `&`、`&&` | 当前对象表达式是左值还是右值，应该调用哪一个版本？ |
| `override` | 我写的函数，真的覆盖了基类虚函数吗？ |
| `final` | 后面的派生类，还能覆盖这个虚函数吗？ |

## 1. const：让只读对象也能调用这个成员函数

先写一个保存整数的类：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

class Counter {
public:
    int value() const { return value_; }
    void reset(int value) { value_ = value; }

private:
    int value_{7};
};

int main()
{
    const Counter counter;
    std::cout << counter.value() << '\n';
    // 编译错误：counter 是 const，不能调用非 const 的 reset。
    // counter.reset(9);
}
```

输出：

```text
7
```

`counter` 是只读对象。
`value()` 末尾有 const，允许通过它调用；`reset()` 没有 const，不能通过它调用。
如果 value 也不写末尾 const，即使函数体只是读取，调用仍会被拒绝。

末尾 const 是函数接口的一部分。编译器会检查通过对象访问普通成员时是否违反这个约束。
它不等于“返回值必须是 const”，也不保证所有间接数据或副作用都被禁止。
mutable、指针所指对象等细节见[完整参考](function-suffixes-reference.md#2-const限定对象访问不限定返回值)。

### 你之前看到的两个 const

```cpp
// 类内声明片段，需 <cstddef>；最低标准 C++11。
const double& operator[](std::size_t index) const;
```

可以分开读：

| 位置 | 含义 |
|---|---|
| 前面的 `const double&` | 返回的元素引用只读 |
| 末尾的 `const` | 这个成员函数允许通过只读对象调用 |

因此，`int value() const` 完全合法：函数通过只读对象调用，但返回一个普通 int 值。
非成员函数和静态成员函数不能这样加末尾 const，详见参考页的[适用范围](function-suffixes-reference.md#14-普通函数静态成员与错误顺序)。

## 2. noexcept：异常不能逃出这个函数

把前面 Counter 的 value 定义替换为：

```cpp
// 替换前例的 value 定义，不是新增重载；最低标准 C++11。
int value() const noexcept { return value_; }
```

读取这个整数仍然得到 7，调用方式没有改变。
增加的是异常契约：异常不能从 value 函数传到调用方。
这里函数只读取一个 int，适合做这样的承诺。

| 情况 | 会发生什么 |
|---|---|
| 没写 noexcept，函数抛出异常 | 调用方可以按正常异常规则捕获 |
| 写了 noexcept，异常逃出函数 | 调用 std::terminate，调用方的普通 catch 不能恢复 |
| noexcept 函数内部捕获并处理异常 | 可以，只要异常不逃出函数边界 |

noexcept 不表示“编译器替你捕获异常”，也不保证自动变快。
不知道函数会不会让异常传播时，不要为了写满声明而加上它。
例如项目的下标函数调用 `array::at()`，越界可能抛出异常，因此不应盲目标成 noexcept。

模板中的条件 noexcept、函数指针类型等，放在参考页的[异常规范](function-suffixes-reference.md#5-noexcept约束异常能否逃出函数)和[函数类型](function-suffixes-reference.md#6-noexcept-与函数类型成员函数指针)中。

## 3. &、&&：根据对象表达式选择函数版本

这两个符号放在参数列表后面时，不是说“返回引用”。
先看一个只打印调用版本的例子：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>
#include <utility>

struct Value {
    void read() & { std::cout << "left\n"; }
    void read() && { std::cout << "right\n"; }
};

int main()
{
    Value value;
    value.read();
    Value{}.read();
    std::move(value).read();
}
```

输出：

```text
left
right
right
```

逐个对应：

| 调用 | 对象表达式 | 选择的版本 |
|---|---|---|
| `value.read()` | 变量名 value 是左值表达式 | `read() &` |
| `Value{}.read()` | 临时构造的对象是右值表达式 | `read() &&` |
| `std::move(value).read()` | std::move 把表达式转换成右值 | `read() &&` |

看的是表达式类别，不是“这个对象有没有名字”。
std::move 本身不搬运数据，实际效果取决于之后调用的函数。

### 为什么要提供这两种版本

例如，类里保存了一段字符串：

- 对仍要继续使用的对象，可以借用内部字符串。
- 对准备交出内容的右值对象，可以返回独立的字符串值。

这时两个版本可以采用不同的返回方式。
完整实现和引用生命周期检查见参考页的[访问器示例](function-suffixes-reference.md#4-限定调用对象的表达式类别)。

注意：`const &` 可以绑定右值，不能把它简单记成“只允许有名字的对象”。
如果暂时不需要区分这两种调用方式，可以先不写引用限定符。

## 4. override：让编译器检查基类与派生类是否对应

先让基类提供一个虚函数，再在派生类中实现：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

struct Base {
    virtual int value() const { return 1; }
    virtual ~Base() = default;
};

struct Child : Base {
    int value() const override { return 2; }
};

int main()
{
    Child child;
    const Base& view = child;
    std::cout << view.value() << '\n';
}
```

输出：

```text
2
```

`view` 的静态类型是 Base 引用，但它实际引用 Child 对象。
基类函数是 virtual，因此调用派生实现。
override 要求编译器确认：Child 的这个函数确实覆盖了基类虚函数。

如果把 Child 的 value 改为没有末尾 const，override 检查就会失败。
名称、参数、const、引用资格等需要满足覆盖规则，不能只看函数名相同。

不写 override，匹配正确的函数仍会覆盖。
推荐写它，是为了让“我打算覆盖”变成编译器必须检查的要求。
详细规则见参考页的[虚函数关系](function-suffixes-reference.md#7-override-与-final检查虚函数关系)。

## 5. final：禁止后续派生类再次覆盖

把前面 Child 的 value 定义替换为：

```cpp
// 替换前例的 Child::value 定义；最低标准 C++11。
int value() const override final { return 2; }
```

现有调用仍然得到 2。
改变的是继承规则：后续派生类不能再覆盖这个 value。

| 写法 | 作用 |
|---|---|
| `int value() const override final` | 禁止进一步覆盖这个虚函数 |
| `struct Child final : Base` | 禁止继续继承整个 Child 类 |

函数 final 不等于整个类 final。
对普通非虚函数，不能把 final 当作“让函数固定”的通用标记。

## 6. 组合声明：逐项读，不一起背

现在看这条声明：

```cpp
// 类内声明片段：用于覆盖相应基类虚函数；最低标准 C++11。
int value() const & noexcept override final;
```

| 部分 | 含义 |
|---|---|
| `int` | 返回一个 int |
| `value()` | 函数名 value，没有普通参数 |
| `const &` | 按相应只读引用规则约束调用对象 |
| `noexcept` | 异常不能逃出函数 |
| `override` | 必须覆盖相应基类虚函数 |
| `final` | 后续派生类不能再覆盖它 |

顺序先记成：**对象限定 → 异常规范 → 覆盖检查**。
const & 的右值绑定细节仍按前面的说明处理。

下面是另一个独立完整程序。基类和派生类都写了相应的 const、&、noexcept：

```cpp
// 完整程序；最低标准 C++11。
#include <iostream>

struct Base {
    virtual int value() const & noexcept { return 1; }
    virtual ~Base() = default;
};

struct Child : Base {
    int value() const & noexcept override final { return 2; }
};

int main()
{
    Child child;
    const Base& view = child;
    std::cout << view.value() << '\n';
}
```

输出：

```text
2
```

不是给函数随意加上所有关键字。
如果基类只有 `value() const`，派生类改成 `value() const &` 就不满足对应的覆盖要求。
函数末尾也不能写成 `noexcept const`；对象限定要在 noexcept 前面。

## 7. 其他尾部语法：需要时再查

下面这些同样重要，但不必与最常用的五项同时学习。
完整参考页保留了所有示例、错误组合和标准版本。

| 写法 | 先知道它解决什么问题 | 完整参考 |
|---|---|---|
| `auto read() -> int` | 把返回类型 int 写到后面 | [尾置返回类型](function-suffixes-reference.md#8-尾置返回类型与类外定义) |
| `requires 条件` | 在编译期限制模板函数的可用条件 | [约束](function-suffixes-reference.md#9-requires编译期约束) |
| `virtual int read() const = 0` | 声明纯虚接口，具体派生类需实现 | [纯虚说明](function-suffixes-reference.md#10--0-default-delete) |
| `Type() = default` | 请求编译器生成合适的默认实现 | [默认定义](function-suffixes-reference.md#10--0-default-delete) |
| `Type(const Type&) = delete` | 禁止相应调用，例如复制 | [删除定义](function-suffixes-reference.md#10--0-default-delete) |
| `volatile` | 与 volatile 对象访问相关，不是线程同步 | [volatile](function-suffixes-reference.md#3-volatile允许通过-volatile-对象调用) |
| `[[nodiscard]]` | 提醒不要忽略返回值，常放在声明前 | [属性位置](function-suffixes-reference.md#11-属性不能把任意--都放在末尾) |
| lambda 的 mutable 等 | lambda 有自己的尾部语法 | [lambda](function-suffixes-reference.md#12-lambda-尾部有自己的语法) |
| `read(this const Type& self)` | C++23 显式写出对象参数 | [显式对象参数](function-suffixes-reference.md#13-c23-显式对象参数另一种对象限定方式) |

这些语法不都能组合在同一个函数上。
例如 requires 不能加在虚函数上，nodiscard 也不能任意移到函数末尾。
完整顺序和限制见参考页的[组合说明](function-suffixes-reference.md#1-先看位置与顺序)。

## 8. 编译、验证与阅读顺序

先读第 1～6 节，能够解释 const、noexcept、&/&&、override/final 后，
再按实际遇到的声明跳到参考页。

把第 1 节完整程序保存为 `demo.cpp`，在该文件所在目录运行：

```bash
mkdir -p .agents/function-suffixes/build
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
  demo.cpp -o .agents/function-suffixes/build/demo
./.agents/function-suffixes/build/demo
```

本页完整程序均按 C++11、C++23 编译运行，替换定义和调用限制也已检查。
只声明的片段补齐类与依赖后检查语法。
参考页保留之前验证的完整规则与代码，覆盖条件 noexcept、函数指针、约束、属性和 C++23 扩展。
异常传播与终止规则另见[异常处理专题](exception-handling.md)。
