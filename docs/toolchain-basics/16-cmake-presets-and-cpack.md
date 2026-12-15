# 16 CMake Presets 与 CPack：固定入口和打包

Presets 给常用配置命名，减少重复输入选项。
CPack 按安装规则生成归档或安装包。
二者分别解决构建入口与分发产物的问题。

## 1. 最小 Preset

公共练习提供[完整 CMakePresets.json](../../examples/toolchain-basics/CMakePresets.json)，包含 Debug 和 Release。
以下是可独立使用的 Debug 版本；schema 3 要求 CMake 3.21 或更新版本。

```json
{
  "version": 3,
  "configurePresets": [
    {
      "name": "debug",
      "generator": "Unix Makefiles",
      "binaryDir": "${sourceDir}/build/debug",
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Debug",
        "CMAKE_EXPORT_COMPILE_COMMANDS": "ON"
      }
    }
  ],
  "buildPresets": [{ "name": "debug", "configurePreset": "debug" }],
  "testPresets": [{ "name": "debug", "configurePreset": "debug" }]
}
```

| 字段 | 用途 |
|---|---|
| `configurePresets` | 配置目录、生成器和缓存变量 |
| `buildPresets` | 关联配置，提供构建入口 |
| `testPresets` | 关联配置，提供测试入口 |
| `binaryDir` | 构建目录 |
| `${sourceDir}` | CMake Preset 的变量，不是 VS Code 的 `${workspaceFolder}` |

## 2. 使用已有 Presets

在[公共练习目录](../../examples/toolchain-basics/README.md)执行：

```bash
cmake --list-presets
cmake --preset debug
cmake --build --preset debug --parallel 4
ctest --preset debug --output-on-failure
cmake --preset release
cmake --build --preset release --parallel 4
ctest --preset release --output-on-failure
```

Release Preset 继承公共选项，但使用 `build/release` 和 `CMAKE_BUILD_TYPE=Release`。
`CMakeUserPresets.json` 适合本机绝对路径和个人设置，通常不提交。
共享 Preset 不应写死某个人的编译器安装路径。

## 3. 先定义安装规则

CPack 需要可构建目标和安装规则，不能只保存 `include(CPack)` 片段。
以下是完整的单文件打包工程，使用公共练习的 `hello.cpp`：

```cmake
cmake_minimum_required(VERSION 3.20)
project(HelloPackage VERSION 0.1.0 LANGUAGES CXX)

add_executable(hello hello.cpp)
target_compile_features(hello PRIVATE cxx_std_23)
set_target_properties(hello PROPERTIES CXX_EXTENSIONS OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(hello PRIVATE -Wall -Wextra -Wpedantic)
endif()
install(TARGETS hello RUNTIME DESTINATION bin)
set(CPACK_GENERATOR TGZ)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
include(CPack)
```

独立保存上述文件并放入 `hello.cpp` 后，可以直接完成配置、构建和打包，无需 Preset：

```bash
cmake -S . -B build/package -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Release
cmake --build build/package
cpack --config build/package/CPackConfig.cmake -B build/packages
```

下面使用已有公共练习的 Release Preset，其 CMake 同样包含安装和打包规则：

```bash
cmake --install build/release --prefix "$PWD/stage"
./stage/bin/hello
```

```text
answer = 42
```

安装树的 `bin/hello` 与构建树的 `build/release/hello` 是不同位置。
本例只安装可执行文件，不发布 `hello_math` 作为下游库。

## 4. 生成 TGZ 包

公共练习已在 CMake 文件末尾加入：

```cmake
set(CPACK_GENERATOR TGZ)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
include(CPack)
```

配置时生成 `CPackConfig.cmake`。
在练习目录执行：

```bash
cpack --config build/release/CPackConfig.cmake -G TGZ -B build/packages
```

CPack 把 `install()` 指定的文件纳入归档。
归档文件名包含项目、版本和平台信息，以实际日志为准。
CPack 不等于部署，也不会自动收集所有运行时依赖。

## 5. 常见错误

| 现象 | 检查 |
|---|---|
| 找不到 Preset | 当前目录是否有文件，名称和 CMake 版本是否正确 |
| Debug/Release 文件互相覆盖 | 是否设置了不同 `binaryDir` |
| 包里没有可执行文件 | 是否声明 `install()`，是否先构建 |
| 解压后不能运行 | 平台、架构、系统库或额外运行时资源是否匹配 |

本机验证了两种 Preset、安装和 TGZ 打包，并运行解压后的程序。
这证明本机安装布局有效，不代表已验证跨平台分发。

## 本项目中的位置

书籍工程当前使用 README 和 VS Code 任务组织入口，未统一改成 Presets。
公共练习独立演示 Presets 与 CPack；生产库安装导出见[已有专题](../toolchain/04-build-and-dependency-management.md#4-实验用-cmake-把小库发布给下游)。

参考：[CMake Presets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html) · [CPack](https://cmake.org/cmake/help/latest/manual/cpack.1.html)。
