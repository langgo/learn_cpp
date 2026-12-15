# 公共类与宏配置的一致性

`config.hpp` 定义公共 `Config` 类。`main.cpp` 构造对象，`library.cpp` 按引用读取。
`FEATURE_EXTRA` 为 0 时只含 `value`；为 1 时还含 `extra`。

在互动教程目录执行。每组都重新编译两份源文件，使用同一个宏值。

```bash
mkdir -p .agents/macro-class-odr/build
for feature in 0 1; do
    clang++ -std=c++23 -Wall -Wextra -pedantic -DFEATURE_EXTRA=$feature \
        -c examples/macro-class-odr/main.cpp \
        -o .agents/macro-class-odr/build/main-$feature.o
    clang++ -std=c++23 -Wall -Wextra -pedantic -DFEATURE_EXTRA=$feature \
        -c examples/macro-class-odr/library.cpp \
        -o .agents/macro-class-odr/build/library-$feature.o
    clang++ .agents/macro-class-odr/build/main-$feature.o \
        .agents/macro-class-odr/build/library-$feature.o \
        -o .agents/macro-class-odr/build/example-$feature
    .agents/macro-class-odr/build/example-$feature
done
```

```text
extra 0 7
extra 1 9
```

完整代码最低需要 C++11。使用 `-std=c++11` 时，其余命令和两组输出相同。

普通跨翻译单元的公共类多份定义，需要满足 ODR 的条件，包括相同的预处理后记号序列以及相应一致的名字查找。
保护宏防止同一翻译单元重复包含；它不在不同编译命令之间同步 `FEATURE_EXTRA`。

**非良构且不要求诊断（IFNDR）**：一份目标文件按 `FEATURE_EXTRA=0` 编译，另一份按 `FEATURE_EXTRA=1` 编译，却共同使用这个公共类。
编译和链接可能成功；这些结果不能证明程序有效。该混合配置不运行，不根据它的输出推导语言规则。

修正配置后，应重编本例的两个目标文件，再重新链接。
实际工程中，所有依赖这个公共定义的翻译单元都要按新配置重编；只替换一份对象仍可能保留旧定义。

网页课节的单文件程序只展示一致配置下的读取结果。
跨文件条件以两份源文件的实际预处理定义、编译配置和构建结果核对。

依据：[C++ 标准草案 · ODR](https://eel.is/c++draft/basic.def.odr)。


## 把公共宏写进目标的使用要求

用 CMake 构建时，库目标通过 `target_compile_definitions(config PUBLIC ...)` 同时给自己和客户提供 `FEATURE_EXTRA`。在同一个构建目录切换配置，检查 `compile_commands.json` 中的两条编译命令是否都使用新值。

```bash
lesson_build=.agents/macro-class-odr/cmake
for feature in OFF ON; do
    cmake -S examples/macro-class-odr -B "$lesson_build" \
        -DCONFIG_EXTRA=$feature -DCMAKE_CXX_COMPILER=clang++ \
        -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic' \
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
    cmake --build "$lesson_build" --verbose
    "$lesson_build/app"
done
```

两次运行分别输出 `extra 0 7` 和 `extra 1 9`。将 `PUBLIC` 改成 `PRIVATE` 的对照只配置并查看编译命令。开启配置时，库会定义 `FEATURE_EXTRA=1`，客户未收到定义而使用头文件里的默认 0。此对照不链接或运行。
