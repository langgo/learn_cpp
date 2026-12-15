# 分文件构建的 RTTI 选项

用 macOS Clang 从教程目录执行。两份翻译单元各自编译成功，`event.cpp` 禁用了 RTTI。

```bash
mkdir -p .agents/clang-rtti/build
clang++ -std=c++11 -Wall -Wextra -pedantic -c examples/clang-rtti/main.cpp \
  -o .agents/clang-rtti/build/main.o
clang++ -std=c++11 -Wall -Wextra -pedantic -fno-rtti -c examples/clang-rtti/event.cpp \
  -o .agents/clang-rtti/build/event.o
clang++ .agents/clang-rtti/build/{main,event}.o -o .agents/clang-rtti/build/check
```

链接时报告缺少 `typeinfo for Event`。用同一编译器重新生成提供类型信息的目标文件。

```bash
clang++ -std=c++11 -Wall -Wextra -pedantic -c examples/clang-rtti/event.cpp \
  -o .agents/clang-rtti/build/event.o
clang++ .agents/clang-rtti/build/{main,event}.o -o .agents/clang-rtti/build/check
.agents/clang-rtti/build/check
```

```text
7 19
```

这个向下转换需要运行时类型信息。这里由定义了基类虚析构的翻译单元提供相应符号。统一选项后只需重编这一份发生选项变化的源码。

## 关闭 RTTI 后取得最派生对象的地址

[complete_address.cpp](complete_address.cpp) 中，`dynamic_cast<void*>(session)` 仍能取得最派生对象的地址。对比同一份代码中的 `dynamic_cast<Remote*>(session)`。

```bash
mkdir -p .agents/clang-rtti/build
clang++ -std=c++23 -Wall -Wextra -pedantic -fno-rtti \
  examples/clang-rtti/complete_address.cpp -o .agents/clang-rtti/build/address
.agents/clang-rtti/build/address
clang++ -std=c++23 -Wall -Wextra -pedantic -fno-rtti -DCOURSE_CHECK_TYPE \
  examples/clang-rtti/complete_address.cpp -o .agents/clang-rtti/build/downcast
```

Clang 20.1.8 的第一条路径输出 `1`。第二条在编译阶段报告 `use of dynamic_cast requires -frtti`。
