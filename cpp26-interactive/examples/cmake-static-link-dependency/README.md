# 静态库的私有链接依赖

`quota.cpp` 调用 `policy.cpp` 定义的函数。应用只调用 `read_quota`。从互动教程目录配置后，观察应用的最终链接命令同时包含两个归档。

```bash
lesson_build=.agents/static-link-dependency/build
cmake -S examples/cmake-static-link-dependency -B "$lesson_build" \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic'
cmake --build "$lesson_build" --verbose
"$lesson_build/app"
```

```text
7
```

把三份源文件与构建清单复制到新目录，从清单副本删除 `target_link_libraries(quota PRIVATE policy)`。配置到独立构建目录后，只构建 `quota` 可以生成归档，构建 `app` 则报告 `read_policy` 未定义。

在依赖产生的目标上恢复这行。对静态库来说，`PRIVATE` 保留最终链接所需的库依赖，`policy` 的编译使用要求不会因此成为 `app` 的编译要求。
