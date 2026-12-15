# macOS 动态库的运行路径

这个例子使用 Apple 链接器和 macOS 的动态加载器 dyld。库的安装名为 `@rpath/libreport.dylib`。链接主程序时，`-L` 告诉链接器在哪里找库。启动时，dyld 仍需要通过可执行程序中的运行路径解析 `@rpath`。

在互动教程目录运行。保留构建目录中程序和库的相对位置。

```bash
lesson_build="$PWD/.agents/macos-dylib-runpath/build"
mkdir -p "$lesson_build/lib" "$lesson_build/elsewhere"
clang++ -std=c++98 -Wall -Wextra -pedantic -dynamiclib \
  examples/macos-dylib-runpath/report.cpp \
  -Wl,-install_name,@rpath/libreport.dylib -o "$lesson_build/lib/libreport.dylib"
clang++ -std=c++98 -Wall -Wextra -pedantic examples/macos-dylib-runpath/main.cpp \
  -L"$lesson_build/lib" -lreport -o "$lesson_build/without-runpath"
otool -L "$lesson_build/without-runpath"
```

链接成功。依赖表列出 `@rpath/libreport.dylib`。在未单独配置 `DYLD_*` 的环境启动 `"$lesson_build/without-runpath"`，dyld 报告找不到动态库。程序在进入 `main` 前退出。

使用 `@executable_path` 将搜索目录绑定到可执行文件的位置。下面从另一个目录启动，输出仍为 `42`。

```bash
lesson_build="$PWD/.agents/macos-dylib-runpath/build"
clang++ -std=c++98 -Wall -Wextra -pedantic examples/macos-dylib-runpath/main.cpp \
  -L"$lesson_build/lib" -lreport -Wl,-rpath,@executable_path/lib -o "$lesson_build/report"
otool -l "$lesson_build/report"
(cd "$lesson_build/elsewhere" && "$lesson_build/report")
```

在 `otool -l` 输出中，`LC_RPATH` 的路径应为 `@executable_path/lib`。移动整个目录时，只要保留 `report` 与 `lib/` 的相对位置，加载规则仍成立。

## 让指定函数进入导出表

还可以让库生成成功但客户端链接失败。用 `-fvisibility=hidden` 构建同一份库，默认隐藏没有显式指定可见性的函数。先在临时目录复制三份源文件。

```bash
lesson_export="$PWD/.agents/macos-dylib-runpath/export"
mkdir -p "$lesson_export/sources" "$lesson_export/lib"
cp examples/macos-dylib-runpath/{main.cpp,report.cpp,report.hpp} "$lesson_export/sources/"
clang++ -std=c++98 -Wall -Wextra -pedantic -dynamiclib -fvisibility=hidden \
  "$lesson_export/sources/report.cpp" \
  -Wl,-install_name,@rpath/libreport.dylib -o "$lesson_export/lib/libreport.dylib"
nm -gU "$lesson_export/lib/libreport.dylib"
clang++ -std=c++98 -Wall -Wextra -pedantic "$lesson_export/sources/main.cpp" \
  -L"$lesson_export/lib" -lreport -Wl,-rpath,@executable_path/lib -o "$lesson_export/report"
```

`nm -gU` 的结果没有 `read_report`，最后一步报告该函数未定义。把副本中的声明改为：

```cpp
__attribute__((visibility("default"))) int read_report();
```

实现文件仍包含这个头，构建时仍使用 `-fvisibility=hidden`。重新编译库，再执行 `nm -gU` 和客户端链接命令，此时能看到公开定义，客户端运行输出 `42`。这里验证的是导出选择；前一节的 `LC_RPATH` 解决程序链接以后如何找到库文件。

## 同目录有动态库和静态归档

用同一个接口准备返回不同结果的动态库与静态归档。下列命令在 macOS 上从教程目录执行。

```bash
mkdir -p .agents/dylib-selection/run
printf '%s\n' 'int quota() { return 8; }' > .agents/dylib-selection/run/dynamic.cpp
printf '%s\n' 'int quota() { return 3; }' > .agents/dylib-selection/run/static.cpp
printf '%s\n' '#include <iostream>' 'int quota();' \
  "int main() { std::cout << quota() << '\\n'; }" > .agents/dylib-selection/run/main.cpp
cd .agents/dylib-selection/run
clang++ -dynamiclib -Wl,-install_name,@executable_path/libquota.dylib \
  dynamic.cpp -o libquota.dylib
clang++ -c static.cpp -o static.o
ar rcs libquota.a static.o
clang++ main.cpp -L. -lquota -o link-search
clang++ main.cpp ./libquota.a -o link-explicit
./link-search
./link-explicit
otool -L link-search
otool -L link-explicit
```

本机 Apple ld 的默认搜索在这里选中 `libquota.dylib`，输出 `8`。`otool -L` 能看到配额库的安装名。另一个链接命令明确传入静态归档，输出 `3`，其动态依赖里没有配额库。

## 同安装名的旧库缺少客户端使用的导出

[old-report.cpp](old-report.cpp) 模拟仍只提供 `read_summary` 的旧版本。新版库提供 `read_report`。分别构建两份带相同安装名的库，客户端始终与新版库链接。以下命令从互动教程目录执行。

```bash
version_dir="$PWD/.agents/macos-dylib-runpath/version"
version_src=examples/macos-dylib-runpath
mkdir -p "$version_dir/lib"
clang++ -std=c++98 -Wall -Wextra -pedantic -dynamiclib "$version_src/report.cpp" \
  -Wl,-install_name,@rpath/libreport.dylib -o "$version_dir/lib/libreport.dylib"
clang++ -std=c++98 -Wall -Wextra -pedantic -dynamiclib "$version_src/old-report.cpp" \
  -Wl,-install_name,@rpath/libreport.dylib -o "$version_dir/old-report.dylib"
clang++ -std=c++98 -Wall -Wextra -pedantic -DCOURSE_TRACE_MAIN "$version_src/main.cpp" \
  -L"$version_dir/lib" -lreport -Wl,-rpath,@executable_path/lib -o "$version_dir/report"
"$version_dir/report"

mv "$version_dir/lib/libreport.dylib" "$version_dir/current-report.dylib"
cp "$version_dir/old-report.dylib" "$version_dir/lib/libreport.dylib"
otool -L "$version_dir/report" "$version_dir/lib/libreport.dylib"
nm -gU "$version_dir/lib/libreport.dylib"
"$version_dir/report"
```

第一次运行在 stderr 打印 `main entered`，在 stdout 输出 `42`。第二次只更换库，安装名仍是 `@rpath/libreport.dylib`，但旧库的导出表只有 `read_summary` 对应的 C++ 符号。当前 arm64 macOS 上，第二次启动在入口标记前报告 `dyld: Symbol not found: __Z11read_reportv`，诊断的 `Expected in` 指向替换后的实际库路径。

```bash
mv -f "$version_dir/current-report.dylib" "$version_dir/lib/libreport.dylib"
"$version_dir/report"
```

恢复与客户端链接时匹配的库，同一份可执行文件再次输出 `42`。导出和运行时符号解析方式取决于平台与工具链。
