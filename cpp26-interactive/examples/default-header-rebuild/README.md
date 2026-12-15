# 公共头默认实参与全量重编

`main.cpp` 与 `shipping.cpp` 都包含同一份 `shipping.hpp`。
调用 `shipping()` 时，调用处从可见声明选择默认表达式；函数体接收到实参后再乘十。
本课跨翻译单元默认实参的 ODR 规则从 C++20 起，下面按 C++23 构建。

## 一致的默认实参 2

[shipping.hpp](shipping.hpp) 提供调用处可见的默认实参。

```cpp
#ifndef CPP_INTERACTIVE_DEFAULT_HEADER_REBUILD_SHIPPING_HPP
#define CPP_INTERACTIVE_DEFAULT_HEADER_REBUILD_SHIPPING_HPP

// 所有依赖这个公共声明的翻译单元必须看到一致的默认实参定义。
int shipping(int units = 2);

#endif
```

[shipping.cpp](shipping.cpp) 不重复指定默认实参。

```cpp
#include "shipping.hpp"

int shipping(int units) {
    // 函数体只使用调用者已经传入的实参，不再指定默认值。
    return units * 10;
}
```

[main.cpp](main.cpp) 省略实参时使用当前可见声明。

```cpp
#include "shipping.hpp"
#include <iostream>

int main() {
    // 这里按当前编译时可见的公共声明补入默认表达式。
    std::cout << shipping() << '\n';
}
```

在互动教程目录执行，两份对象都重新生成。

```bash
mkdir -p .agents/default-header-rebuild/build
clang++ -std=c++23 -Wall -Wextra -pedantic \
    -c examples/default-header-rebuild/main.cpp \
    -o .agents/default-header-rebuild/build/main.o
clang++ -std=c++23 -Wall -Wextra -pedantic \
    -c examples/default-header-rebuild/shipping.cpp \
    -o .agents/default-header-rebuild/build/shipping.o
clang++ .agents/default-header-rebuild/build/main.o \
    .agents/default-header-rebuild/build/shipping.o \
    -o .agents/default-header-rebuild/build/example
.agents/default-header-rebuild/build/example
```

```text
20
```

## 默认实参改为 5 后重编全部依赖者

只把公共头的 `units = 2` 改成 `units = 5`，再完整执行上面的两次编译、链接与运行。
调用处这次选择 5，两份翻译单元也采用相同的默认实参定义，合法输出为：

```text
50
```

最低验收标准为 C++20。用 `-std=c++20` 完整重编时，两组合法输出相同。
网页单文件的默认实参实验同样从 20 改为 50；跨文件规则还需要检查这两份对象的实际来源。

## 混合版本属于 IFNDR，不运行

如果保留旧的 `main.o`，只按新头重编 `shipping.cpp`，旧调用者仍对应默认实参 2，实现翻译单元却看到默认实参定义 5。
这组对象只编译和链接，不执行，也不把机器可能输出的 20 当成标准保证。

C++20 起，某函数在给定作用域中的参数默认实参自身是可定义项。
同函数、同作用域在不同翻译单元采用不同默认实参，会违反相应 ODR 条件，属于非良构且不要求诊断（IFNDR）。
这个要求不限于 inline 函数；链接成功也不能证明默认实参定义一致。

修复方式是把公共声明统一为同一版本，重编所有依赖公共头的翻译单元，再重新链接。
本例需要同时重编 `main.cpp` 和 `shipping.cpp`。

## 表达式选择与求值分开

调用处确定所用默认表达式，不表示所有默认值都在编译期固定。
若默认实参是 `current_units()`，它仍可在每次省略实参的调用时求值，并读取当时的运行期配置。
显式传入参数的调用不执行该默认表达式。

这与混合两份不同默认定义的对象文件是不同问题。
本例的字面量 2、5 只用于观察公共声明版本与构建关系。

依据：[C++23 N4950 · basic.def.odr (1.6)](https://timsong-cpp.github.io/cppwp/n4950/basic.def.odr)，[相对 C++17 的变化](https://timsong-cpp.github.io/cppwp/n4950/diff.cpp17)，[当前 ODR](https://eel.is/c++draft/basic.def.odr)，[默认实参](https://eel.is/c++draft/dcl.fct.default)。
