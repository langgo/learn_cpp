# PyTorch 课程范围

读者会写 Python 变量、列表、循环、条件、函数和最简单的类。课程从未使用过张量开始。例子基于小型 CPU 数据。公式和样本直接给出，解释到足以判断接口的输入、输出和执行顺序。

学完应能读懂张量的形状、类型和设备，判断一个操作是否改动原数据，解释梯度从哪里来，自己写出数据加载、训练、验证、保存和推理的循环，并定位常见错误。以 PyTorch 2.15.0 为运行基线。

| 主考域 | 核心能力 | 必考题位 |
|---|---|---|
| `tensor` 张量操作 | 创建、类型、形状、索引、广播、归约、矩阵乘法、拼接 | 1 |
| `storage-device` 存储和设备 | 视图和副本、步长、连续性、NumPy 共享、设备和数据转换 | 2 |
| `autograd` 自动求导 | 标量反传、累积、VJP、叶子、截断、禁用记录和原地修改 | 3 |
| `module` 模型和损失 | 模块注册、参数和缓冲区、前向、损失函数的输入契约、训练与评估模式 | 4 |
| `data` 数据与批次 | Dataset、DataLoader、抽样、批次组装、IterableDataset、复现边界 | 5 |
| `training` 训练和诊断 | 梯度清理、参数更新、冻结、梯度累积、训练/验证循环、数值检查 | 6 |
| `state` 持久化与推理 | 权重、状态字典、恢复训练、信任边界和推理模式 | 7 |
| `workflow` 项目实践和执行边界 | 小型可验证任务、可复现性与测试、性能诊断、编译/设备的适用条件 | 8 |

## 代表任务与关键分支

| 领域 | 读者要完成的任务 | 会改变写法或结果的分支 | 对应课节 |
|---|---|---|---|
| 张量操作 | 从原始数据建立批张量，按样本和特征处理结果 | 按轴索引和归约，判断广播是否把样本错配。区分矩阵乘法与逐元素乘法，以及拼接与叠放 | [创建张量](index.html#tensor-first) · [索引](index.html#tensor-index) · [广播](index.html#tensor-broadcast) · [归约](index.html#tensor-reduce) · [矩阵乘法](index.html#tensor-matmul) · [拼接](index.html#tensor-cat) · [叠放](index.html#tensor-stack) |
| 存储和设备 | 读取或改写切片，为同一计算准备类型和设备一致的张量 | 判断写入是否传回原数据、转置后能否调整形状、转换结果是否需要重新绑定 | [切片写回](index.html#storage-view) · [独立副本](index.html#storage-clone) · [形状调整](index.html#storage-reshape) · [类型和设备转换](index.html#storage-to) |
| 自动求导 | 给小型计算图求梯度，解释梯度写到哪里 | 区分标量与向量反传、累积与重新计算、局部截断与暂停记录。识别原地修改破坏前向保存值 | [标量反传](index.html#grad-square) · [梯度累积](index.html#grad-accumulate) · [向量反传](index.html#grad-vector) · [截断](index.html#grad-detach) · [暂停记录](index.html#grad-modes) · [原地修改](index.html#grad-inplace) |
| 模型和损失 | 用模块组织层和状态，为小型回归或分类选损失 | 核对参数与缓冲如何登记、分数和标签的形状及类型，以及评估模式对训练层的影响 | [登记参数](index.html#module-registration) · [缓冲区](index.html#module-buffer) · [均方误差](index.html#loss-mse) · [多类交叉熵](index.html#loss-cross-entropy) · [二元交叉熵](index.html#loss-bce-logits) · [评估模式](index.html#module-modes) |
| 数据与批次 | 划分数据集，成批读取配对数据或处理流式数据 | 保留短尾批、组装不同长度的样本、核对固定划分与随机取样是否可重放 | [配对数据](index.html#data-tensor-dataset) · [组批](index.html#data-batches) · [自定义组批](index.html#data-collate) · [划分数据集](index.html#data-random-split) · [数据流](index.html#data-iterable) · [独立随机流](index.html#data-reproducible) |
| 训练和诊断 | 完成训练和验证循环，排查参数为何更新异常 | 核对清梯度、反传和步进的顺序。冻结参数、累积不等长批次、正确使用验证分母、定位非有限损失 | [更新顺序](index.html#train-order) · [训练循环](index.html#train-loop) · [冻结参数](index.html#train-parameters) · [跨批累积](index.html#train-accumulation) · [验证汇总](index.html#train-validation) · [检查非有限值](index.html#train-finite) |
| 持久化与推理 | 保存并恢复推理模型，从轮次边界接续训练 | 区分推理权重、独立快照和续训状态。核对恢复后的下一步参数与学习率，使用可信检查点 | [状态字典](index.html#state-keys) · [独立快照](index.html#state-snapshot) · [保存和读取](index.html#state-save) · [恢复训练](index.html#state-resume) · [推理模式](index.html#state-inference) |
| 项目实践 | 为模型结果设置测试，复现实验并定位执行问题 | 同时查形状、类型和数值。用小输入复现错误，判断种子、执行范围和观测方法是否足以说明结果 | [重放随机结果](index.html#project-reproducibility) · [数值容差](index.html#project-value-checks) · [形状检查](index.html#project-check-shape) · [观察 CPU 运算](index.html#project-cpu-profiler) · [回归项目](index.html#project-regression-inference) |

## 课程覆盖验收

从第 234 轮起，每轮十题。第 1 至 8 题依表中领域各考一个常规任务或关键分支。第 9、10 题轮换领域，用两到三个已列能力做组合。各轮用不同的必要判断考查相近的深度。换题沿用本题位的领域和深度。每轮至少 8 分，连续三轮达标。此前的已结算轮次仍用原约定。

类似任务可以再次抽查。判断变了才算迁移，例如上一轮预测切片写入后的值，下一轮定位批处理中的意外写回并选择隔离位置。只换数值、背景或改考更少见的参数，不能让题位达到同一目标。只在低频接口组合、旧版迁移、底层布局、编译内部状态或特殊平台遇到的情况，可用完整目录查阅，有专题需求时再深入。大规模集群、自定义 GPU 内核和模型选型另有各自的学习目标。

用具体的 PyTorch 行为判断题目归属。例如采样题可以检查权重表怎样决定可访问的位置，以及加载器何时报告预算错误。业务数据怎样排序、去重或编码，可由题面提供。需要介绍 Python 或统计背景时，只补到读者能理解当前 PyTorch 行为所需的程度。

参考 [PyTorch 基础教程](https://docs.pytorch.org/tutorials/beginner/basics/intro.html) 与 [PyTorch 2.15 API 文档](https://docs.pytorch.org/docs/2.15/)。
