# Clang 的头文件诊断与文件名记录

## 普通头与系统头的诊断

从教程目录运行。第一次把 vendor 当成普通头文件目录。第二次只把搜索参数改成 `-isystem`。两条命令使用同一个 C++23 文件及 `-Werror`。

```bash
mkdir -p .agents/clang-diagnostics/build
clang++ -std=c++23 -Wall -Wextra -pedantic -Werror \
  -I examples/clang-diagnostics/vendor examples/clang-diagnostics/check.cpp \
  -o .agents/clang-diagnostics/build/check
clang++ -std=c++23 -Wall -Wextra -pedantic -Werror \
  -isystem examples/clang-diagnostics/vendor examples/clang-diagnostics/check.cpp \
  -o .agents/clang-diagnostics/build/check
.agents/clang-diagnostics/build/check
```

Clang 20.1.8 的第一条编译命令因头内 `unused parameter 'unused_mode'` 停止。第二条将该目录按系统头处理，默认抑制这类警告。生成的程序输出 `48`。

## 统一编译时记录的文件名

把同一个文件复制到两个目录，并分别从绝对路径编译。示例只用 C++98 语法。

```bash
for checkout in first second; do
  root="$PWD/.agents/clang-diagnostics/$checkout"
  mkdir -p "$root/src"
  cp examples/clang-diagnostics/file_name.cpp "$root/src/check.cpp"
  clang++ -std=c++98 -Wall -Wextra -pedantic "$root/src/check.cpp" -o "$root/raw"
  "$root/raw"
  clang++ -std=c++98 -Wall -Wextra -pedantic "-fmacro-prefix-map=$root=." \
    "$root/src/check.cpp" -o "$root/mapped"
  "$root/mapped"
done
```

两次未映射的输出是各自的绝对文件名。Clang 20.1.8 映射源目录后，两次均打印 `src/check.cpp`。程序启动时的工作目录不会改变已经生成的字符串。

## 保留枚举的默认分支并检查漏项

```bash
mkdir -p .agents/clang-diagnostics/build
clang++ -std=c++11 -Wall -Wextra -pedantic -Werror=switch-enum \
  examples/clang-diagnostics/switch_status.cpp -o .agents/clang-diagnostics/build/status
clang++ -std=c++11 -Wall -Wextra -pedantic -Werror=switch-enum -DHANDLE_BLOCKED \
  examples/clang-diagnostics/switch_status.cpp -o .agents/clang-diagnostics/build/status
.agents/clang-diagnostics/build/status
```

第一条命令报告缺少名为 `blocked` 的分支，虽然已有 `default`。第二条编译命令加入该分支。程序输出 `9 -1`，未知底层值 `255` 仍从默认分支退出。

## 检查头文件是否恢复打包设置

[packed_header.hpp](packed_header.hpp) 用 `#pragma pack(push, 1)` 限制报文结构的成员对齐，用 `pop` 恢复旧设置。实验宏 `COURSE_OMIT_PACK_POP` 模拟漏写 `pop`。[packed_header.cpp](packed_header.cpp) 在包含头文件之后定义自己的 `JobHeader`，只查询它的对齐。

```bash
mkdir -p .agents/clang-diagnostics/build
clang++ -std=c++23 -Wall -Wextra -pedantic -DCOURSE_OMIT_PACK_POP \
  examples/clang-diagnostics/packed_header.cpp -o .agents/clang-diagnostics/build/pack-leaked
.agents/clang-diagnostics/build/pack-leaked
clang++ -std=c++23 -Wall -Wextra -pedantic -Werror=pragma-pack -DCOURSE_OMIT_PACK_POP \
  examples/clang-diagnostics/packed_header.cpp -o .agents/clang-diagnostics/build/pack-strict
clang++ -std=c++23 -Wall -Wextra -pedantic -Werror=pragma-pack \
  examples/clang-diagnostics/packed_header.cpp -o .agents/clang-diagnostics/build/pack-fixed
.agents/clang-diagnostics/build/pack-fixed
```

macOS arm64 的 Clang 20.1.8 首次报告打包警告，运行输出 `1`。第二次在包含处与未配对的 `push` 处报告错误。第三次恢复原设置，构建通过并输出 `4`。这个指令是工具链扩展，数值随实现和目标平台而定。

## 检查跨文件日志包装器的格式参数

[format_log.hpp](format_log.hpp) 的格式属性通过公共声明进入调用者的翻译单元。三个命令分别检查没有属性、启用属性但写错格式、启用属性并改对格式的情况。

```bash
mkdir -p .agents/clang-diagnostics/build
clang++ -std=c++23 -Wall -Wextra -pedantic -Werror=format -DCOURSE_BAD_LOG_FORMAT \
  examples/clang-diagnostics/format_log.cpp examples/clang-diagnostics/format_log_main.cpp \
  -o .agents/clang-diagnostics/build/unchecked-log
clang++ -std=c++23 -Wall -Wextra -pedantic -Werror=format \
  -DCOURSE_BAD_LOG_FORMAT -DCOURSE_CHECK_LOG_FORMAT \
  examples/clang-diagnostics/format_log.cpp examples/clang-diagnostics/format_log_main.cpp \
  -o .agents/clang-diagnostics/build/wrong-log
clang++ -std=c++23 -Wall -Wextra -pedantic -Werror=format -DCOURSE_CHECK_LOG_FORMAT \
  examples/clang-diagnostics/format_log.cpp examples/clang-diagnostics/format_log_main.cpp \
  -o .agents/clang-diagnostics/build/checked-log
.agents/clang-diagnostics/build/checked-log
```

第一条能够生成程序。它的格式和参数类型不匹配，只构建。第二条在 [调用源码](format_log_main.cpp) 报错，`%d` 需要的 `int` 与 `std::size_t` 不同。第三条用 `%zu`，实际运行输出 `bytes=24`。

## 生成系统头的依赖记录

从教程目录新建实验副本，比较同一个项目头在 `-isystem` 下的依赖清单。

```bash
mkdir -p .agents/clang-system-deps/run/vendor
cd .agents/clang-system-deps/run
printf '%s\n' 'const int limit = 4;' > vendor/limit.hpp
cat > main.cpp <<'CPP'
#include <limit.hpp>
#include <iostream>
int main() { std::cout << limit << '\n'; }
CPP
cat > Makefile <<'MAKE'
DEP_FLAGS = -MMD

app: main.cpp
	$(CXX) -std=c++98 -Wall -Wextra -pedantic -isystem vendor \
	    $(DEP_FLAGS) -MP -MF app.d main.cpp -o app

-include app.d
MAKE
make app
./app
sleep 1
printf '%s\n' 'const int limit = 8;' > vendor/limit.hpp
make app
./app
```

两个输出都是 `4`。用下面的命令重新生成程序及依赖文件，再只改头文件。

```bash
make -B app DEP_FLAGS=-MD
./app
sleep 1
printf '%s\n' 'const int limit = 9;' > vendor/limit.hpp
make app DEP_FLAGS=-MD
./app
```

两次输出分别为 `8` 和 `9`。用 `app.d` 核对，`-MD` 生成的依赖包含 `vendor/limit.hpp`。
