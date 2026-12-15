# Unity 构建中的匿名命名空间

两个实现文件各有一个只在本翻译单元可见的 `saved_count`。普通构建分别编译它们，输出 `7 9`。Unity Build 将同组源文件包含进同一个生成文件。如果两个实现都被合入，同一翻译单元内的匿名命名空间定义会指向同一个命名空间。两个 `saved_count()` 构成重定义，编译阶段失败。

要求 CMake 3.16 或更新版本及支持 C++11 的工具链。在互动教程目录运行。配套设置让 `read_cache.cpp` 单独编译，其余源文件仍参加 Unity Build。

```bash
lesson_build=.agents/cmake-unity-internal-names
cmake -S examples/cmake-unity-internal-names -B "$lesson_build/build/separate" \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic' \
  -DCMAKE_UNITY_BUILD=OFF
cmake --build "$lesson_build/build/separate"
"$lesson_build/build/separate/report"

cmake -S examples/cmake-unity-internal-names -B "$lesson_build/build/unity" \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic' \
  -DCMAKE_UNITY_BUILD=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build "$lesson_build/build/unity" --verbose
"$lesson_build/build/unity/report"
```

两次运行都输出 `7 9`。查看 Unity 版本的编译命令，里面既有生成的 Unity 源文件，也有单独编译的 `read_cache.cpp`。

把三个源文件和构建清单复制到临时目录，从副本的 `CMakeLists.txt` 删除 `set_source_files_properties` 那一行。在独立构建目录继续用 `-DCMAKE_UNITY_BUILD=ON` 配置并构建。检查生成单元包含两个实现文件，编译应报告 `saved_count` 重定义。还原该行后重新构建，结果恢复为 `7 9`。
