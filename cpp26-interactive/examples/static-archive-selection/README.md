# 静态归档中的目标文件何时参与链接？

`main.cpp` 自己定义 `status`，默认只读取它。配套的 `restore.cpp` 默认在启动初始化中调用 `restore()`，将状态写成 7。以下命令在互动教程目录运行，用 C++17 独立编译两个文件。

```bash
build=.agents/archive-selection/build
mkdir -p "$build"
clang++ -std=c++17 -Wall -Wextra -pedantic -c examples/static-archive-selection/main.cpp -o "$build/main.o"
clang++ -std=c++17 -Wall -Wextra -pedantic -c examples/static-archive-selection/restore.cpp -o "$build/restore.o"
ar rcs "$build/librestore.a" "$build/restore.o"
clang++ "$build/main.o" "$build/librestore.a" -o "$build/archived"
clang++ "$build/main.o" "$build/restore.o" -o "$build/direct"
"$build/archived"
"$build/direct"
```

在 macOS 的默认 Apple 链接器上，依次得到：

```text
0
7
```

归档里的 `restore.o` 能提供 `restore()`，但 `main.o` 尚未用到该符号。链接器无需抽取它，启动初始化也随之缺席。直接传入 `restore.o` 的命令则使它参与链接。这些输出用于说明本例的工具链行为。C++ 语言规则本身不规定归档选择。

将恢复动作移到 `main` 的显式调用。用 `EXPLICIT_ONLY` 去掉实现文件里的启动初始化，确认程序完全靠该调用完成恢复。

```bash
build=.agents/archive-selection/build
mkdir -p "$build"
clang++ -std=c++17 -Wall -Wextra -pedantic -DCALL_RESTORE -c examples/static-archive-selection/main.cpp -o "$build/main-call.o"
clang++ -std=c++17 -Wall -Wextra -pedantic -DEXPLICIT_ONLY -c examples/static-archive-selection/restore.cpp -o "$build/restore-call.o"
ar rcs "$build/librestore-call.a" "$build/restore-call.o"
clang++ "$build/main-call.o" "$build/librestore-call.a" -o "$build/explicit"
"$build/explicit"
```

```text
7
```

## 在最终链接记录选入的归档成员

在 macOS 的教程目录执行。给可执行文件设置链接选项，用生成的映射检查实际参与链接的归档成员。

```bash
lesson_map=.agents/static-archive/link-map
mkdir -p "$lesson_map/source"
printf 'int replay_count() { return 2; }\n' > "$lesson_map/source/core.cpp"
cat > "$lesson_map/source/main.cpp" <<'CPP'
#include <cstdio>
int replay_count();
int main() { std::printf("%d\n", replay_count()); }
CPP
cat > "$lesson_map/source/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(LinkMap LANGUAGES CXX)
add_library(core STATIC core.cpp)
add_executable(replay main.cpp)
target_link_libraries(replay PRIVATE core)
set(map_flag "LINKER:-map,${CMAKE_CURRENT_BINARY_DIR}/replay.map")
if(FIX_LINK_OPTIONS)
    target_link_options(replay PRIVATE "${map_flag}")
else()
    target_link_options(core PRIVATE "${map_flag}")
endif()
CMAKE
for lesson_map_fixed in OFF ON; do
  lesson_case="$lesson_map/$lesson_map_fixed"
  rm -f "$lesson_case/replay.map"
  cmake -S "$lesson_map/source" -B "$lesson_case" -G 'Unix Makefiles' \
    -DCMAKE_CXX_COMPILER=clang++ -DFIX_LINK_OPTIONS="$lesson_map_fixed"
  cmake --build "$lesson_case" --clean-first --verbose
  "$lesson_case/replay"
  if test "$lesson_map_fixed" = ON; then
    rg -F 'libcore.a(core.cpp.o)' "$lesson_case/replay.map"
  else
    test ! -f "$lesson_case/replay.map"
  fi
done
```

两个程序都输出 `2`。只有给应用目标设置链接选项时产生映射文件，映射中包含 `libcore.a(core.cpp.o)`。静态库的归档步骤没有使用这一最终链接选项。Apple 链接器使用 `-map`，其他工具链的映射选项需查对应手册。[CMake 链接选项](https://cmake.org/cmake/help/latest/command/target_link_options.html)
## 不同目录的同名目标文件怎样进入归档

两个源码文件位于不同目录，但都编译成 `config.o`。用两次 `llvm-ar rcs` 更新普通归档，再核对成员表和链接结果。

```bash
mkdir -p .agents/static-archive-selection
lesson_probe=$(mktemp -d .agents/static-archive-selection/member-name.XXXXXX)
mkdir "$lesson_probe/parse" "$lesson_probe/export"
printf '%s\n' 'int parse_limit() { return 4; }' > "$lesson_probe/parse/config.cpp"
printf '%s\n' 'int export_limit() { return 7; }' > "$lesson_probe/export/config.cpp"
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <iostream>
int parse_limit();
int export_limit();
int main() { std::cout << parse_limit() << ' ' << export_limit() << '\n'; }
CPP
for lesson_dir in parse export; do
  clang++ -Wall -Wextra -Wpedantic -c "$lesson_probe/$lesson_dir/config.cpp" \
    -o "$lesson_probe/$lesson_dir/config.o"
done
llvm-ar rcs "$lesson_probe/libquota.a" "$lesson_probe/parse/config.o"
llvm-ar rcs "$lesson_probe/libquota.a" "$lesson_probe/export/config.o"
llvm-ar t "$lesson_probe/libquota.a"
if clang++ "$lesson_probe/main.cpp" "$lesson_probe/libquota.a" -o "$lesson_probe/report"; then
  printf '%s\n' '意外链接出了两个解析函数' >&2
  exit 1
fi
cp "$lesson_probe/parse/config.o" "$lesson_probe/parse_limit.o"
cp "$lesson_probe/export/config.o" "$lesson_probe/export_limit.o"
llvm-ar rcs "$lesson_probe/libquota-fixed.a" "$lesson_probe/parse_limit.o" "$lesson_probe/export_limit.o"
llvm-ar t "$lesson_probe/libquota-fixed.a"
clang++ -Wall -Wextra -Wpedantic "$lesson_probe/main.cpp" \
  "$lesson_probe/libquota-fixed.a" -o "$lesson_probe/report"
"$lesson_probe/report"
```

第一次列成员只看到一个 `config.o`。普通归档用默认设置更新时，目录不同也会按文件基名匹配，第二次更新替换了第一份成员，链接找不到 `parse_limit()`。改用不同文件名并从空归档打包后，两条成员都存在，程序输出 `4 7`。[llvm-ar 命令](https://llvm.org/docs/CommandGuide/llvm-ar.html)
