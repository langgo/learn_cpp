# RootSamples 的模块接口与实现

这是 [03_01](../../../a-tour-of-cpp-3rd-edition/examples/03_modularity/03_01_class_interfaces_and_out_of_class_definitions.cpp) 的独立组织方式对照。
保留 RootSamples、`std::array<double, 3>`、数据 `{4, 9, 16}` 和平方根和为 9 的行为。
使用 C++23 的 `import std;`，自定义具名模块的语言机制本身来自 C++20。

## 三个文件分别负责什么

| 文件 | 作用 | 开头的模块声明 |
|---|---|---|
| [root_samples.cppm](root_samples.cppm) | 模块接口：导出 RootSamples 类声明 | `export module root_samples;` |
| [root_samples.cpp](root_samples.cpp) | 模块实现：提供成员函数的类外定义 | `module root_samples;` |
| [main.cpp](main.cpp) | 导入 std、root_samples 并使用公开接口 | `import root_samples;` |

`export class RootSamples` 使导入者可以使用这个类及其公共成员。
实现单元隐式导入同名模块的主接口，类外定义仍属于 RootSamples，可以访问其私有成员。
成员的 const、noexcept、参数与返回类型仍需与接口相符。

模块名不会自动成为命名空间名，因此使用 `RootSamples`，不写 `root_samples::RootSamples`。
接口中的 `import std;` 为接口提供标准库声明，调用端也显式导入 std 以使用 cout、sqrt 等名字。
assert 是宏，仍由 `<cassert>` 提供。

类定义仍包含对象布局，private 访问控制没有改变。
如果修改类定义，需要重新构建模块接口及相关依赖。
也可以把类外定义放在接口文件中；本示例用独立实现单元展示声明与定义的分离。

## 编译与运行

本示例使用仓库当前的 macOS、Homebrew LLVM 20 与官方 libc++ 模块后端。
先按第三版 [README](../../../a-tour-of-cpp-3rd-edition/README.md) 完成 CMake 配置。
以下命令从仓库根目录开始，只构建所需的标准库接口，再编译本示例。

```bash
cmake --build a-tour-of-cpp-3rd-edition/build --target tour_std_interface
cd examples/language-basics/root-samples-module

samples_cxx=/opt/homebrew/opt/llvm@20/bin/clang++
samples_llvm=/opt/homebrew/opt/llvm@20
samples_std=../../../a-tour-of-cpp-3rd-edition/build/modules
samples_build=.agents/root-samples-module/build
mkdir -p "$samples_build"

common_flags=(
  -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread -g
  -isysroot /Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk
  -mmacosx-version-min=26.0
)
std_mapping=("-fmodule-file=std=$samples_std/std.pcm")
source_flags=(
  "${common_flags[@]}" -UNDEBUG -fexperimental-library -stdlib=libc++ -nostdinc++
  -isystem "$samples_llvm/include/c++/v1" "${std_mapping[@]}"
)
root_mapping=("-fmodule-file=root_samples=$samples_build/root_samples.pcm")

# 接口的 BMI 提供类布局和声明。
"$samples_cxx" "${source_flags[@]}" --precompile root_samples.cppm \
  -o "$samples_build/root_samples.pcm"

# 接口目标文件提供模块初始化等链接所需内容。
"$samples_cxx" "${common_flags[@]}" "${std_mapping[@]}" \
  -c "$samples_build/root_samples.pcm" -o "$samples_build/root_samples_interface.o"

# 实现单元通过映射读取主接口，编译成员定义。
"$samples_cxx" "${source_flags[@]}" "${root_mapping[@]}" \
  -c root_samples.cpp -o "$samples_build/root_samples.o"

"$samples_cxx" "${source_flags[@]}" "${root_mapping[@]}" main.cpp \
  "$samples_build/root_samples_interface.o" "$samples_build/root_samples.o" "$samples_std/std.o" \
  -L"$samples_llvm/lib/c++" -Wl,-rpath,"$samples_llvm/lib/c++" \
  -o "$samples_build/demo"
./"$samples_build/demo"
```

最后一个命令的实际输出：

```text
samples=3 root_sum=9
```

编译器、标准库、SDK 和相关配置需与 std.pcm 一致。
源码阶段的 include 与宏选项不传给已预处理的 PCM 对象阶段，避免无效参数警告。
实际使用的是官方 std 模块，正式源码保留 import std，不用头文件替换模拟模块行为。

验证：真实标准库 BMI、模块接口、实现单元和调用端均编译链接，程序输出及范围异常行为实际检查。
