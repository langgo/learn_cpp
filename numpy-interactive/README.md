# NumPy 互动教程

适合会写 Python 变量、列表、条件和函数，第一次系统学习 NumPy 的读者。课程共 11 章、329 节。学完可以独立判断数组形状，选择和校准数据，处理缺失值，读写数据，并核对数值算法的结果。[课程范围](SCOPE.md)

## 打开课程

在 `learn_cpp` 根目录执行：

```bash
python3 -B numpy-interactive/scripts/fetch_runtime.py
python3 -m http.server 8767 --bind 127.0.0.1 --directory numpy-interactive
```

浏览器打开 <http://127.0.0.1:8767/>。已准备的运行时资源会在第一条命令中直接核验。准备好后，页面和示例都能在断开外网的情况下使用，官方参考链接需要联网。示例使用浏览器里的 Python 3.14.2 和 NumPy 2.4.6，本机静态服务只负责提供文件。[版本选择](vendor/README.md)

## 从哪里开始

| 学习阶段 | 练什么 |
|---|---|
| 01–03 数组、索引和广播 | 从列表创建数组，读取形状与类型，按位置或条件选值，判断修改切片会不会影响原数组，再从标量加法过渡到按行和按列广播。 |
| 04–05 运算和数值 | 从逐元素计算走到沿轴归约，比较整数和浮点数的行为，练习容差、非有限值与异常诊断。 |
| 06–07 数据整理与文件 | 用稳定排序、去重和重复下标累加整理数据，之后练文本和二进制读写。 |
| 08–10 随机、线性代数和性能 | 使用生成器、状态和采样参数，读取线性代数接口结果，再观察形状、步长和内存。 |
| 11 阶段练习 | 用布尔掩码筛选读数，按列校准，再统计每列的有效值及平均数。 |

[完整课节目录](CATALOG.md)

每节先用「运行」核对原例，再点讲解步骤定位相应代码。做动手实验时先预测，再点击「应用这一处修改」并运行。可以手动编辑，也可以用「还原」返回原例。阶段练习可加载起始程序，用多个输入验证自己的答案。

右侧自动语法检查默认开启，可在本机关闭。语法通过后，仍可在实际运行中看到广播冲突、索引越界等运行时报错。代码草稿、理解题和已学进度保存在当前浏览器。

## 维护课件

`content/course.json` 决定章节顺序，各章的 `chapter.json` 保存课节顺序、先修、讲解、实验、理解题和出处。每节的 Python 原例和实测输出分别放在 `examples/课节ID.py` 和同名 `.out`。练习另有 `.starter.py`，验收用例在该课节的 `challenge.cases` 中。

加课时，选择稳定的课节 ID，把依赖排在使用之前。每个步骤的 `focus` 和实验的 `from` 都应在源码中唯一匹配。实验只改动一处，预期报错时用 `error` 写明异常类型。只有网页工具链存在已实测的不同诊断时，使用 `browserError` 和 `browserErrorMessage` 记录，并在实验提示中说明；本机结果仍单独验证。题目含义发生变化时递增 `quiz.revision`，旧答案会按版本失效。

用本机 NumPy 2.4.6 实跑示例后执行：

```bash
python3 -B numpy-interactive/scripts/verify_course.py --write-catalog
python3 -B numpy-interactive/scripts/verify_course.py
```

只检查目录、课节和先修时可加 `--structure-only`，无需本机安装 NumPy。用上游 NumPy 2.5.5 复验时传 `--numpy-version 2.5.5`。浏览器验证使用 Playwright，执行 `node numpy-interactive/scripts/browser_check.cjs`。可用 `PLAYWRIGHT_MODULE` 指向现有安装，并用 `NUMPY_TUTORIAL_URL` 指向实际服务地址。

[教程范围](SCOPE.md) · [验收记录](VERIFICATION.md) · [逐章复审](CONTENT-REVIEW.md) · [独立出题审查历史](COVERAGE-REVIEW.md) · [运行时依赖与许可证](vendor/README.md) · [交互教程创作 Skill](../skills/creating-interactive-tutorials/SKILL.md)
