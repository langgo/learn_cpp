# 网页编辑器依赖

本目录保存浏览器运行所需的固定版本产物。打开网页无需 npm 安装或构建。

| 目录 | 来源 | 版本 | 用途 |
|---|---|---|---|
| monaco | https://www.npmjs.com/package/monaco-editor | 0.58.0 | 语法颜色、代码编辑、查找替换、撤销、折叠、括号匹配 |
| clang-format | https://www.npmjs.com/package/@wasm-fmt/clang-format | 23.1.6 | WebAssembly 版真实 clang-format |

保留各包的 LICENSE。C++ 编译仍在 Compiler Explorer 运行。
代码格式化在本机浏览器的 Worker 中完成，不把代码交给远端格式化服务。
Monaco 提供语法编辑能力；此页面没有集成完整 clangd 语义补全。
