# 03 Make：用依赖规则完成增量构建

Make 读取 `Makefile`，根据目标、依赖和修改时间执行命令。
源码改变后，只重建受影响的目标。
本篇使用 GNU Make；本机版本为 3.81。

## 1. 最小完整 Makefile

从仓库根目录进入公共练习，`hello.cpp` 已存在。
先用一个源码、一个程序理解目标和命令；以下完整文件保存为 `Makefile.single`。

```makefile
CXX := clang++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic -g -O0

.PHONY: all run clean
all: build/make-single/hello

build/make-single/hello: hello.cpp
	mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -o $@

run: build/make-single/hello
	./build/make-single/hello

clean:
	$(RM) build/make-single/hello
```

```bash
cd examples/toolchain-basics
make -f Makefile.single run
```

```text
hello
```

`-f` 选择 Makefile，`run` 是其中声明的伪目标。
`$<` 是输入文件，`$@` 是输出文件，`$(@D)` 是输出目录。
命令配方以 Tab 开头。`CXX := clang++` 给出本例默认驱动，仍可用 `make -f Makefile.single CXX=g++ run` 覆盖。

下一节解释规则格式，随后扩展到多文件和头文件依赖。

## 2. 一条规则

```makefile
目标: 普通依赖 | 顺序依赖
	命令
```

配方行以 **Tab** 开头；不要改成空格。
普通依赖更新会触发重建。顺序依赖只保证先准备好，不以其修改时间触发目标重建。

## 3. 公共练习的 Makefile

[完整文件](../../examples/toolchain-basics/Makefile)位于公共练习目录。
完整内容如下；先保留全部规则，再阅读各字段的作用。

```makefile
CXXFLAGS += -std=c++23 -Wall -Wextra -Wpedantic -g -O0
CPPFLAGS += -Iinclude
out := build/make
objects := $(out)/main.o $(out)/math.o

$(out)/hello: $(objects)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(out)/%.o: src/%.cpp | $(out)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(out):
	mkdir -p $@

-include $(objects:.o=.d)

.PHONY: run clean
run: $(out)/hello
	./$(out)/hello

clean:
	$(RM) $(out)/hello $(objects) $(objects:.o=.d)
```

| 名称 | 含义 |
|---|---|
| `CXX` | C++ 驱动；用命令行显式选择 |
| `CPPFLAGS` | 预处理相关参数，例如 `-I`、`-D` |
| `CXXFLAGS` | C++ 编译参数 |
| `LDFLAGS` | 链接器参数与库搜索路径 |
| `LDLIBS` | 库参数，例如 `-lm` |
| `$@` | 当前目标 |
| `$<` | 第一个依赖 |
| `$^` | 去重后的普通依赖列表 |
| `%` | 模式规则中的匹配部分 |
| `:=` | 立即展开赋值 |

`-MMD` 随编译生成用户头文件依赖；`-MP` 为头文件补充空目标。
`-include` 在首次构建时允许 `.d` 文件尚不存在。

## 4. 构建、运行、查看命令

在[公共练习目录](../../examples/toolchain-basics/README.md)执行：

```bash
make CXX=clang++ run
make CXX=clang++ -j4
make CXX=clang++ -n
```

第一条最终的程序输出：

```text
answer = 42
```

`-j4` 最多并行执行四个任务。`-n` 打印准备执行的命令。
对于包含递归 Make 等特殊配方的工程，`-n` 不是通用的无副作用保证。

## 5. 增量构建为什么生效

```text
src/main.cpp + include/math.hpp → main.o
src/math.cpp + include/math.hpp → math.o
main.o + math.o → hello
```

第二次运行 `make CXX=clang++ run`，不修改文件就只运行程序。
改 `math.cpp` 会重编 `math.o` 并重链接；改公共头文件会重编两个对象文件。

`run` 不生成名为 `run` 的文件，应声明为伪目标：

```makefile
.PHONY: run clean
run: $(out)/hello
	./$(out)/hello

clean:
	$(RM) $(out)/hello $(objects) $(objects:.o=.d)
```

该 `clean` 只清理此 Makefile 的文件。
运行其他工程的 `make clean` 前，先阅读其清理规则。

## 6. 边界

这份最小 Makefile **不跟踪编译器和选项变化**。
把 `-O0` 改为 `-O2` 后，旧对象文件可能仍被视为最新。
可清理后重建，或用 `make out=build/make-release ...` 选择新目录。

旧 Make 的时间精度可能较低。同一秒内反复修改文件，不适合用来证明增量规则。
源文件列表显式列出，新增 `.cpp` 时需同步修改。

## 本项目中的位置

两版示例使用 CMake 生成构建规则。当前构建目录使用 Unix Makefiles。
通常执行 `cmake --build <目录>` 即可，由 CMake 调用 Make；不直接编辑生成的 Makefile。

参考：[GNU Make 手册](https://www.gnu.org/software/make/manual/make.html) · [自动变量](https://www.gnu.org/software/make/manual/html_node/Automatic-Variables.html)。
