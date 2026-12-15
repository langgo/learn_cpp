# 18 VS Code tasks.json：把命令变成任务

`tasks.json` 定义可重复执行的命令和任务依赖。
它可以调用编译器、CMake 或脚本；任务文件本身不实现 C++ 编译。

## 1. 完整配置：配置、构建和测试

将[公共练习目录](../../examples/toolchain-basics/README.md)单独作为 VS Code 工作区打开。
此目录已有 `CMakeLists.txt`、`CMakePresets.json` 和源码。
以下是完整 `.vscode/tasks.json`，默认构建任务会先配置 CMake：

```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "hello: configure",
      "type": "process",
      "command": "cmake",
      "args": ["--preset", "debug"],
      "options": { "cwd": "${workspaceFolder}" },
      "problemMatcher": []
    },
    {
      "label": "hello: build",
      "type": "process",
      "command": "cmake",
      "args": ["--build", "--preset", "debug", "--parallel", "4"],
      "options": { "cwd": "${workspaceFolder}" },
      "dependsOn": "hello: configure",
      "problemMatcher": ["$gcc"],
      "group": { "kind": "build", "isDefault": true }
    },
    {
      "label": "hello: test",
      "type": "process",
      "command": "ctest",
      "args": ["--preset", "debug", "--output-on-failure"],
      "options": { "cwd": "${workspaceFolder}" },
      "dependsOn": "hello: build",
      "problemMatcher": [],
      "group": "test"
    }
  ]
}
```

按 `Command+Shift+B` 运行默认构建任务。Linux/Windows 常用 `Ctrl+Shift+B`。
也可使用“终端 → 运行任务”，按 `label` 选择。
构建完成后仍需单独运行或调试程序。

## 2. 关键字段

| 字段 | 用途 |
|---|---|
| `version` | 任务配置版本，常用 `2.0.0` |
| `label` | 任务名，其他配置通过它引用任务 |
| `type` | `process` 直接启动程序；`shell` 通过 shell 解释命令 |
| `command` | 被启动的程序 |
| `args` | 参数数组，每个元素是一个参数 |
| `options.cwd` | 命令工作目录 |
| `problemMatcher` | 将命令输出中的诊断映射到“问题”面板 |
| `group` | 将任务归为 build/test，并可指定默认构建任务 |

`$gcc` 是诊断格式匹配器，常用于 GCC/Clang 风格输出；它不会选择 GCC 编译器。
`process` 参数不经过 shell，不会自动展开 `*.cpp` 或执行 `&&`。
需要管道、重定向时才考虑 `shell`，并处理路径引用。

## 3. 串联配置、构建和测试

公共练习提供[完整任务文件](../../examples/toolchain-basics/.vscode/tasks.json)：

```text
hello: configure → hello: build → hello: test
```

构建任务设置：

```json
{
  "dependsOn": "hello: configure"
}
```

这是任务对象的字段片段，不是完整任务文件。
依赖任务成功后，才执行当前任务的命令。

多个依赖需要顺序执行时：

```json
{
  "label": "hello: prepare",
  "dependsOrder": "sequence",
  "dependsOn": ["hello: configure", "hello: build"],
  "problemMatcher": []
}
```

此对象可放入 `tasks` 数组。多个依赖默认可以并行运行，显式 `sequence` 才按数组顺序执行。
有真实依赖的动作应声明依赖链，不能靠观察它们“通常先后完成”。

## 4. 常见变量

| 变量 | 含义 |
|---|---|
| `${workspaceFolder}` | 当前工作区文件夹 |
| `${file}` | 当前活动编辑器文件的完整路径 |
| `${fileDirname}` | 当前文件所在目录 |
| `${fileBasenameNoExtension}` | 当前文件名去掉扩展名 |

“编译当前文件”只适用于独立程序。
多文件工程需要库依赖；模块程序需要 BMI 和模块对象。
仅把 `${file}` 传给编译器不能描述这些构建关系。

## 5. 本项目的真实任务链

根 [tasks.json](../../.vscode/tasks.json)的默认构建任务为 `C++: build active example`。
它使用 Microsoft C/C++ 提供的 `cppbuild` 任务类型，命令实际运行 Python 脚本：

```text
当前 .cpp → run_active_example.py
         → 识别所属版本与编号目标
         → 配置 CMake，必要时补充第三版编译数据库
         → 构建该目标与依赖
         → 从 CTest 获取程序位置，写入启动记录
```

因此编译动作仍由 CMake 执行。`cppbuild` 不表示这项任务直接调用了 C++ 编译器。
脚本只接受两版 `examples/` 下带 `main()` 的编号 `.cpp`。
公共练习和辅助源码不属于此入口。

## 6. 常见错误

| 现象 | 检查 |
|---|---|
| `command not found` | VS Code 继承的 PATH，或配置中程序的绝对路径 |
| 找不到 Preset | `options.cwd` 是否指向练习根目录 |
| 调试前任务找不到 | `preLaunchTask` 是否与任务 `label` 完全一致 |
| 构建失败但“问题”面板为空 | 先读终端原始输出，匹配器可能没有识别该格式 |
| 打开辅助文件后默认任务失败 | 当前文件是否符合独立运行条件 |

本次执行了练习任务的实际命令并校验依赖引用；未通过 VS Code GUI 点击任务。

参考：[VS Code Tasks](https://code.visualstudio.com/docs/editor/tasks) · [任务字段](https://code.visualstudio.com/docs/reference/tasks-appendix) · [变量](https://code.visualstudio.com/docs/reference/variables-reference)。
