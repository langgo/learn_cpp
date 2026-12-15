# 工具文章审查与验证记录

审查日期：2026-12-05。范围：本系列 20 篇基础文章及其配套练习。

## 审查标准

每篇先给出工具自身的最小入口，再解释参数、规则和集成方式。
有原生配置的工具展示完整文件；只需命令行的工具展示完整命令与源码上下文。

- 标明从哪个目录执行，列出需要的源码和配置。
- 不能把字段片段、占位路径或生成器命令当作完整基础配置。
- 构建、运行、测试和包消费形成可核对的操作链。
- 扩展示例保留上下文，区别手写文件和生成文件。
- 实际执行结果与参考操作分别记录。

## 逐篇结果

| 文章 | 发现的问题 | 调整 | 验证范围 |
|---|---|---|---|
| [01 GCC/g++](01-gcc-and-g++.md) | 执行目录不够直接，容易把同名驱动视为 GNU GCC | 明确工作目录、源码和完整命令；保留驱动身份说明 | 两套 Clang 的源码与错误示例；GNU GCC 未安装 |
| [02 Clang/LLVM](02-clang-and-llvm.md) | 最小源码只依赖其他文章 | 在本篇展示完整 hello.cpp，明确标准库与驱动边界 | AppleClang、上游 Clang、语法检查与中间阶段 |
| [03 Make](03-make.md) | 一开始只有规则格式，多文件配置被拆成片段 | 先给完整 Makefile.single，再展示完整多文件 Makefile | 单文件、多文件、运行和清理/增量规则 |
| [04 CMake](04-cmake.md) | 项目声明与目标声明分散，先执行别人准备好的工程 | 增加完整两文件最小工程，再解释库、测试与安装 | 单文件、公共工程 Debug/Release、CTest |
| [05 Ninja](05-ninja.md) | 原问题已修正，入口仍需明确执行目录 | 保留两份原生配置，补明确的起始目录 | 手写配置及 CMake 后端；规则、输出和依赖行为 |
| [06 Meson](06-meson.md) | 未提供原生文件；工具链只考虑编译器 | 增加单文件与多文件 meson.build、完整 macOS native file | 单文件通过；多文件明确选择 Apple ar/ranlib 后构建、测试通过 |
| [07 Bazel](07-bazel.md) | 缺少配套工作区，版本与目标系统设置不足 | 提供 MODULE、BUILD、bazelrc、版本文件及 multi 包 | Bazel 7.4.1 单文件、多文件和 cc_test；macOS 11.0 部署目标 |
| [08 Blade](08-blade.md) | BLADE_ROOT 只靠初始化命令和追加片段 | 展示完整根配置与 BUILD，提供独立工作区，固定系统 ar | 单文件、多文件、依赖查询与编译数据库导出 |
| [09 Conan](09-conan.md) | 依赖被链接，程序却没有使用；消费工程不完整 | 提供实际调用 fmt 的源码、完整 CMake、清单及 profile | Conan 2.35.0 解析/安装 fmt 11.0.2、构建与运行；profile 解析 |
| [10 vcpkg](10-vcpkg.md) | 相同的包消费缺口，未说明 port 的额外工具 | 使用同一完整消费程序，补 pkg-config 前提，分开 baseline 后续步骤 | manifest 安装 fmt 11.0.2、构建与运行；baseline 更新未执行 |
| [11 pkg-config](11-pkg-config.md) | .pc 未提供正式文件，CMake 消费片段缺目标上下文 | 提供原生 .pc、实际归档步骤与完整 CMake 消费者 | pkgconf 2.4.3 的兼容命令查询、直接编译与 CMake 消费 |
| [12 clangd](12-clangd.md) | 工具配置、生成数据库和占位结构容易混淆 | 列出最小文件关系，明确手写 .clangd 和生成数据库 | LLVM clangd 20.1.8 检查 main.cpp，零错误 |
| [13 格式/静态检查](13-clang-format-and-clang-tidy.md) | clang-tidy 缺原生配置文件 | 提供 .clang-format、.clang-tidy，展示配置与检查列表入口 | 格式检查、配置解析、选定规则的静态检查 |
| [14 LLDB/GDB](14-lldb-and-gdb.md) | 只有交互命令，缺可重复使用的原生入口 | 提供两份命令文件，说明不强制配置文件及加载方式 | LLDB 加载目标与定位断点；完整运行、变量/调用栈及 GDB 未验证 |
| [15 CTest](15-ctest.md) | 注册片段依赖未定义的库目标 | 给出完整最小 CMake 工程与直接命令 | 注册、构建与执行；公共工程 Debug/Release 测试 |
| [16 Presets/CPack](16-cmake-presets-and-cpack.md) | CPack 只展示 include 片段 | 给出含 project、目标、安装和打包规则的完整工程 | Presets、安装、TGZ 打包及解包运行 |
| [17 插桩/覆盖率](17-sanitizers-and-coverage.md) | CMake 参数没有落到配置，附带工具仅列名称 | 添加 sanitizer 开关、独立 TSan 线程例子，补 gcov、采样和缓存操作 | ASan/UBSan、TSan 同步线程例子、CMake 开关与 LLVM 覆盖率；其余标明未执行 |
| [18 tasks.json](18-vscode-tasks.md) | 最小任务还要求手动预先配置 CMake | 第一个配置直接包含 configure/build/test 与依赖 | 实际任务命令、依赖引用与程序输出；GUI 未执行 |
| [19 launch.json](19-vscode-launch.md) | Linux 配置只有覆盖字段 | 提供完整 Linux 备用文件，明确文件名、程序路径和工作目录 | JSON 与任务引用；macOS/Linux GUI 调试会话未验证 |
| [20 settings.json](20-vscode-settings.md) | 设置与 .clangd、扩展准备关系不完整 | 补完整关联配置、扩展列表与首次准备步骤 | JSON、关联目录与底层命令；GUI 设置生效情况未验证 |

## 实际验证环境

| 工具 | 版本或来源 |
|---|---|
| AppleClang | 21.0.0，macOS arm64 |
| LLVM Clang、clangd、clang-format、clang-tidy | 20.1.8 |
| GNU Make | 3.81 |
| CMake、CTest、CPack | 4.4.3 |
| Ninja | 官方 1.13.2 macOS 发行版 |
| Meson | 1.12.1 |
| Bazel | 官方 7.4.1 macOS arm64 发行版；rules_cc 0.1.1 |
| Blade | 2026-12-05 获取的公开上游源码 |
| Conan | 2.35.0 |
| vcpkg | 工具 2025-01-11，ports 2025.01.13 |
| pkg-config 兼容实现 | pkgconf 2.4.3 |

工具补充、缓存和构建在临时环境中进行，没有给系统安装工具。
读者应自行准备当前文章所需的工具，不需要一次安装全部工具。

## 本轮修正的运行问题

1. **macOS 归档器混用。** PATH 中 GNU ar/ranlib 优先，生成的静态库不能被本机链接器接受。Meson native file 同时固定 Apple ar 和 ranlib；Blade 根配置固定系统 ar。
2. **Bazel 的部署目标过低。** 旧默认低于当前 SDK 的 libc++ 支持下限。示例提供 `build:macos --macos_minimum_os=11.0`，按部署环境选择命名配置。
3. **vcpkg 缺少 pkg-config。** fmt 编译后，port 处理 `.pc` 文件时失败。补齐真实 pkg-config 兼容工具后，manifest 安装和消费通过。

本轮没有运行 GNU GCC/gcov、GDB、perf、Instruments/xctrace、ccache 或 sccache。
TSan 用正确同步的线程例子验证了编译与运行入口，没有验证错误程序的检测覆盖率。
VS Code 用配置和对应命令核验，没有启动 GUI 会话；书籍模块工程也没有重新批量构建。
未执行的分支保留必要前提和参考操作，不计作通过。
