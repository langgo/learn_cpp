# PyTorch 互动教程

适合会使用 Python 列表、条件、函数，第一次学习 PyTorch 的读者。从创建张量出发，逐步学习自动求导、训练和验证模型，再把参数保存起来用于推理。

## 打开教程

在 `learn_cpp` 根目录使用 Python 3.12 或更新版本，并确认 PyTorch 提供对应系统和 Python 版本的软件包。课程使用 macOS 或 Linux 上的本机服务。以下以实测的 `python3.15` 为例，已安装其他支持版本时替换第一条命令里的解释器。

```bash
python3.15 -m venv pytorch-interactive/.venv
pytorch-interactive/.venv/bin/python -m pip install -r pytorch-interactive/requirements.txt
pytorch-interactive/.venv/bin/python pytorch-interactive/scripts/serve.py
```

浏览器打开 <http://127.0.0.1:8768/>。如端口已被占用，给启动命令加 `--port 8769`，然后打开终端显示的地址。Windows 用户可在 WSL 中按 Linux 命令启动。Linux 如只需要 CPU，可先执行 `pytorch-interactive/.venv/bin/python -m pip install torch==2.15.0 --index-url https://download.pytorch.org/whl/cpu`，再按上面的命令安装其余依赖。依赖装好后，启动和运行课程无需外网。课程使用仓库内的共用编辑器资源，启动时保留 `numpy-interactive/` 中的页面资源。[PyTorch 安装页](https://pytorch.org/get-started/locally/)

示例固定使用 PyTorch 2.15.0。NumPy 2.5.5 用于数组互操作，也确保实测运行时能正常初始化 NumPy 接口。已实测 macOS arm64、Python 3.15.2 和 CPU 路线。[PyTorch 2.15.0 发布说明](https://github.com/pytorch/pytorch/releases/tag/v2.15.0)

在左侧点讲解步骤定位代码。在右侧点击「运行」，运行的是编辑框中当前的 Python 源码。代码运行在本机子进程中，使用启动服务的账户权限，只运行自己编写或信任的代码。自动语法检查默认开启，语法通过后仍可在「运行」中发现张量形状、类型或设备错误。参考输出与当前运行结果分别显示。

含 `spawn` 的示例用页面「运行」，或保存成 `.py` 文件后用课程的 Python 解释器启动。子进程会导入数据集类和组批函数，因此示例把它们放在脚本顶层，把进程启动放在 `if __name__ == "__main__":` 的保护中。

## 学习路线

第一次学 PyTorch，可以先走完下面这条线。每个链接打开一节可运行的课。遇到新术语，沿课节里的「建议先学」补齐前置内容，再回来做一次只改一处的实验。

1. 从 [创建张量](index.html#tensor-first) 开始。用 [形状](index.html#tensor-shape)、[广播](index.html#tensor-broadcast) 和 [归约](index.html#tensor-reduce) 判断每次运算前后还有哪些轴。通过 [切片写回](index.html#storage-view) 验证两份张量是否共享数据。
2. 用 [标量反传](index.html#grad-square) 先得到一份能手算的梯度，再看 [两次梯度累积](index.html#grad-accumulate)。运行一次 [线性层](index.html#module-linear)，观察它如何把一条样本的多个特征变成预测。
3. 把特征和标签 [配成样本并组批](index.html#data-batches)，用 [一步 SGD](index.html#train-sgd) 核对权重怎么改。接着运行 [训练循环](index.html#train-loop) 和 [验证循环](index.html#train-validation)，比较两者何时改参数、如何累计结果。
4. [将权重保存并加载到新模型](index.html#state-save)，然后完成 [回归项目的推理练习](index.html#project-regression-inference)。沿项目一至三完成组批、训练验证、保存和预测，在右侧用三个验收输入运行自己的实现。

做项目三的输入偏移实验时，把 `queries = queries + torch.tensor([0.0, 0.0])` 里的第一项改成 `1.0`。保存后的模型和验证对照都会读取修改后的 `queries`。

<details>
<summary>展开包含全部先修的入门路线（45 节）</summary>

按每组从左到右阅读，每个链接打开一节课。

1. **张量与共享存储**  
   [第一个张量](index.html#tensor-first) · [形状](index.html#tensor-shape) · [元素类型](index.html#tensor-dtype) · [逐元素计算](index.html#tensor-elements) · [广播](index.html#tensor-broadcast) · [归约](index.html#tensor-reduce) · [索引和切片](index.html#tensor-index) · [切片写回](index.html#storage-view)
2. **从标量反传到线性层**  
   [标量张量](index.html#tensor-scalar) · [第一次反传](index.html#grad-square) · [合并多条路径](index.html#grad-paths) · [梯度累积](index.html#grad-accumulate) · [增加一个轴](index.html#tensor-unsqueeze) · [矩阵乘法](index.html#tensor-matmul) · [线性层](index.html#module-linear)
3. **成批读数并更新一次权重**  
   [特征与标签配对](index.html#data-tensor-dataset) · [拼接](index.html#tensor-cat) · [叠放](index.html#tensor-stack) · [组批](index.html#data-batches) · [复制数据](index.html#storage-clone) · [截断一条求导路径](index.html#grad-detach) · [暂停梯度记录](index.html#grad-modes) · [均方误差](index.html#loss-mse) · [一步 SGD](index.html#train-sgd)
4. **重复训练并独立验证**  
   [模块前向](index.html#module-forward) · [训练与评估模式](index.html#module-modes) · [清理梯度](index.html#train-zero) · [更新顺序](index.html#train-order) · [训练循环](index.html#train-loop) · [跨批累积](index.html#train-accumulation) · [控制验证状态](index.html#train-eval-modes) · [汇总验证损失](index.html#train-validation)
5. **保存可以重建的状态**  
   [权重和偏置](index.html#module-linear-parameters) · [登记参数与子模块](index.html#module-registration) · [缓冲区](index.html#module-buffer) · [状态字典](index.html#state-keys) · [独立快照](index.html#state-snapshot) · [保存与读取](index.html#state-save)
6. **完成项目并核对发布结果**  
   [项目一 · 组批](index.html#project-regression-data) · [项目二 · 训练验证](index.html#project-regression-train) · [取样器的随机流](index.html#data-reproducible) · [重放随机结果](index.html#project-reproducibility) · [逐项核对数值](index.html#project-value-checks) · [推理模式](index.html#state-inference) · [项目三 · 保存和推理](index.html#project-regression-inference)

</details>

走完回归项目后，可以用同一个训练流程做两种常见扩展。

- [练习分类](index.html#loss-cross-entropy)。把回归头的单个输出改成每类一个分数，先看多类交叉熵怎样读取分数和整数标签，再对照[只有两个结果时的损失](index.html#loss-bce-logits)。
- [接着上一轮训练](index.html#state-resume)。先从检查点恢复模型、优化器、调度器和随机状态，再看恢复后的样本与权重能否对上未中断的训练。

想查某项规则时，可按章节浏览。

| 章节 | 学完能做什么 |
|---|---|
| [01–03 张量、运算和存储](index.html#tensor-first) | 创建张量，判断形状和广播，按轴计算，区分视图、复制和设备转换。 |
| [04 自动求导](index.html#grad-square) | 从一个标量的反向传播开始，解释链式计算、累积、向量输入和梯度记录。 |
| [05–06 模块、损失和数据](index.html#module-linear) | 组织模型层与参数，为不同任务选择损失，按样本索引组批并验证数据划分。 |
| [07–08 训练、保存和推理](index.html#train-sgd) | 更新参数、计算验证指标、保存权重、恢复训练和执行推理。 |
| [09 运行检查与结课项目](index.html#project-reproducibility) | 检查可复现性和 CPU 性能，把完整训练链路用于带自动验收的小型回归任务。 |

[完整课节目录](CATALOG.md) · [课程范围](SCOPE.md) · [公开题库千题预审](INTERVIEW-AUDIT-SCALE.md) · [验收记录](VERIFICATION.md) · [独立出题记录](COVERAGE-REVIEW.md)

## 维护课件

`content/course.json` 决定章节顺序。各章的 `chapter.json` 写课节顺序、前置课节、讲解、单处修改实验、理解题及出处。原例与实测输出在 `examples/课节ID.py` 和同名 `.out`。有阶段练习时另有 `.starter.py`，验证输入和结果在 `challenge.cases`。

新增或移动课节后，保持课节 ID 稳定，把先修排在前面。讲解的 `focus` 和实验的 `from` 都应在原例中唯一匹配。修改理解题含义时递增 `quiz.revision`，让旧答案失效。遇到预期诊断时，用实验的 `error` 声明异常类，必要时用 `errorMessage` 核对具体原因。普通实验记录完整 `output`。

```bash
pytorch-interactive/.venv/bin/python -B pytorch-interactive/scripts/verify_course.py --write-catalog --refresh-output --lesson tensor-first
pytorch-interactive/.venv/bin/python -B pytorch-interactive/scripts/verify_course.py
```

第一条命令实跑指定课节并更新输出，可重复传入 `--lesson`。第二条检查全课并实跑参考例、实验、练习。需要只检查课件结构时加上 `--structure-only`。浏览器复验可在服务启动后执行 `node pytorch-interactive/scripts/browser_check.cjs --all`，使用 `PLAYWRIGHT_MODULE` 指向本机的 Playwright 安装，使用 `PYTORCH_TUTORIAL_URL` 指定服务地址。

本机批量验收会汇总所有失败课节及原因。修订后可以把报告里的课节 ID 一次传给 `--lesson`，复跑对应路径。

修改少量课节时，可以改用 `node pytorch-interactive/scripts/browser_check.cjs --lesson tensor-variance-axis`。可重复传入 `--lesson`，逐节检查原例、实验输出及预期诊断。

用独立启动的验收服务跑较多课节时，可加 `--jobs 2`。两个浏览器进程各跑一组课节，合计最多同时向本机服务提交两个程序。省略该参数即用一个浏览器按目录顺序运行。
