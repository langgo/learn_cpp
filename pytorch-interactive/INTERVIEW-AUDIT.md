# PyTorch 公开面试题覆盖核对

从 7 个公开来源筛出 101 道题，按教程的八个主考域核对。670 节冻结版已有 92 道完整覆盖，7 道要补适用条件，2 道缺独立讲解。675 节及其试读修订版补上这 9 处后复核了课节映射。

题面在表中用中文转述。主要考查 PyTorch 行为的题才纳入。相同判断归并一次。服务架构、分布式集群部署、其他框架和依赖特定 GPU 的实测留在课程范围之外。设备题核对 PyTorch 的接口语义，实际执行使用 PyTorch 2.15.0 CPU。

既有覆盖和补写位置都链接到可运行课节。变更与实际执行结果见 [验收记录](VERIFICATION.md)。公开题库用于预审。连续满分按独立出题的冻结版记录计算。[逐轮成绩](COVERAGE-REVIEW.md)

后续千题预审按八个知识域将题面归并为具体规则。[公开题库千题预审](INTERVIEW-AUDIT-SCALE.md)

## 题库来源

表中的来源编号对应网页展示顺序、页面原题号或练习编号。

- 采用 41 道。[TestLab](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch)
- 采用 34 道。[LastRoundAI](https://lastroundai.com/interview-questions/pytorch)
- 采用 4 道。[TensorTonic](https://www.tensortonic.com/guides/pytorch-interview-questions)
- 采用 4 道。[Index.dev](https://www.index.dev/interview-questions/pytorch)
- 采用 4 道。[Final Round AI](https://www.finalroundai.com/blog/pytorch-interview-questions)
- 采用 2 道。[Tpoint Tech](https://www.tpointtech.com/pytorch-interview-questions)
- 采用 12 道。[TorchCode](https://github.com/duoan/TorchCode)

## 张量与运算

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 张量能保存什么信息 | 张量由数值、轴、dtype 和 device 组成 | 已覆盖 | [从列表创建第一个张量](index.html#tensor-first) · [用形状记录每个轴的长度](index.html#tensor-shape) · [用 dtype 指定元素类型](index.html#tensor-dtype) | [TestLab 2](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 按给定形状生成随机读数 | torch.rand 的形状参数与随机序列 | 已覆盖 | [按目标形状直接创建张量](index.html#tensor-factories) · [重放一次随机排列](index.html#project-reproducibility) | [Final Round AI 3](https://www.finalroundai.com/blog/pytorch-interview-questions) |
| 对同形读数逐元素计算 | 逐元素乘法和矩阵乘法的计算单位不同 | 已覆盖 | [对整组值做逐元素计算](index.html#tensor-elements) · [从逐元素乘法走到矩阵乘法](index.html#tensor-matmul) | [Final Round AI 4](https://www.finalroundai.com/blog/pytorch-interview-questions) |
| 从二维批表提取一块并交换轴 | 索引、切片与 transpose 的轴和长度规则 | 已覆盖 | [沿轴选择一个值或一段值](index.html#tensor-index) · [转置同一个张量对象与转置一份视图](index.html#storage-transpose-object) | [TestLab 31](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 增加或移除长度为 1 的轴 | 显式 squeeze/unsqueeze 与合并轴产生的形状变化 | 已覆盖 | [添一个轴，把偏移改为按行](index.html#tensor-unsqueeze) · [去除批轴时同时核对形状和写回](index.html#storage-squeeze-object) · [选择 view 或 reshape](index.html#storage-reshape) | [TestLab 54](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 形状不同的标签为什么悄悄算错 | 右对齐广播可能得到两两组合，不报错不代表轴对准 | 已覆盖 | [从最后一个轴对齐广播](index.html#tensor-broadcast) · [均方误差按位置比较预测和目标](index.html#loss-mse) | [LastRoundAI 17](https://lastroundai.com/interview-questions/pytorch) |
| 何时用 cat 何时用 stack | cat 沿已有轴拼接，stack 为来源新建一轴 | 已覆盖 | [沿已有轴拼接](index.html#tensor-cat) · [沿新轴叠放样本](index.html#tensor-stack) | [TestLab 99](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 读取第 k 大元素而不需要整表排序 | topk 的值和位置、排序位置与选择数量的含义 | 已覆盖 | [保持同分项的原顺序](index.html#tensor-stable-sort) | [Index.dev 16](https://www.index.dev/interview-questions/pytorch) |
| 批量应用同一个逐行张量函数 | vmap 的 in_dims 标明共享参数和逐行参数 | 已覆盖 | [把逐样本求导拆成 grad 和 vmap](index.html#grad-vmap-transform) · [用固定槽位验收 vmap 的筛选结果](index.html#project-vmap-fixed-mask) | [LastRoundAI 50](https://lastroundai.com/interview-questions/pytorch) |

## 存储与设备

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 张量和 NumPy 数组有哪些不同 | Tensor 有设备和求导属性，CPU 互操作可共享存储 | 已覆盖 | [用 from_numpy 共享 CPU 数组](index.html#storage-numpy) · [统一设备和 dtype 再计算](index.html#storage-to) · [让 PyTorch 求一个标量的梯度](index.html#grad-square) | [LastRoundAI 1](https://lastroundai.com/interview-questions/pytorch) |
| 比较 torch.tensor、torch.Tensor 和 from_numpy | Tensor 是类也保留旧式构造，现代工厂推断 dtype，from_numpy 有共享语义，并认出旧 FloatTensor 入口的固定类型 | 需补条件 | [用 dtype 指定元素类型](index.html#tensor-dtype) · [用 from_numpy 共享 CPU 数组](index.html#storage-numpy) | [TestLab 51](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| NumPy 源被改动后 Tensor 为什么也变化 | from_numpy 的借用、跨写以及复制时点 | 已覆盖 | [用 from_numpy 共享 CPU 数组](index.html#storage-numpy) · [别用 NumPy 的连续标志代替步长检查](index.html#storage-numpy-singleton-reverse) | [TestLab 52](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 比较 view、reshape 和 contiguous | 可表达的步长可以形成视图，reshape 可复制，已连续时 contiguous 可直接返回 | 已覆盖 | [选择 view 或 reshape](index.html#storage-reshape) · [连续视图也可能从存储中间开始](index.html#storage-offset-contiguous) | [TestLab 53](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 统一整个模型和输入的设备 | Module.to 与 Tensor.to 的接收返回值方式，设备要匹配 | 已覆盖 | [统一设备和 dtype 再计算](index.html#storage-to) · [用缓冲区保存随模型迁移的常量](index.html#module-buffer) · [探测 CUDA 与 MPS 的可用性](index.html#project-device-check) | [LastRoundAI 9](https://lastroundai.com/interview-questions/pytorch) |
| 比较 to(device) 与 cuda() | 设备可由 to 参数显式选择，cuda 专用于 CUDA 路径，CPU 仅验证设备口径 | 需补条件 | [统一设备和 dtype 再计算](index.html#storage-to) · [探测 CUDA 与 MPS 的可用性](index.html#project-device-check) | [LastRoundAI 10](https://lastroundai.com/interview-questions/pytorch) |
| 定位输入和模型设备不一致 | 比较张量和参数所在设备，并让新建辅助张量跟随输入 | 已覆盖 | [探测 CUDA 与 MPS 的可用性](index.html#project-device-check) · [统一设备和 dtype 再计算](index.html#storage-to) | [TestLab 64](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 为什么 bfloat16 和 float16 的取值表现不同 | bfloat16 的动态范围和有效精度，不能使用浮点格式名推断精确整数范围 | 已覆盖 | [用 CPU autocast 改计算精度并保留参数类型](index.html#storage-cpu-autocast) · [检查哪些小值真的归零](index.html#storage-float16-subnormal) · [把模型和 Adam 的训练历史一起迁到双精度](index.html#state-adam-change-dtype) | [TestLab 80](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 广播写入与广播读取有何不同 | 广播结果可扩展读取，原地写入不能改变目标形状也不能批写重叠位置 | 已覆盖 | [从最后一个轴对齐广播](index.html#tensor-broadcast) · [用 expand 扩展长度为 1 的轴](index.html#storage-expand) · [隔离部分重叠切片的读取](index.html#storage-overlap-copy) | [TensorTonic 4](https://www.tensortonic.com/guides/pytorch-interview-questions#q4) |

## 自动求导

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 一次标量 backward 实际遍历哪些依赖 | 反向沿图传播局部导数，多条路径合并并记入叶子梯度 | 已覆盖 | [让 PyTorch 求一个标量的梯度](index.html#grad-square) · [合并经过同一输入的多条路径](index.html#grad-paths) · [两次 backward 会累加到同一个 grad](index.html#grad-accumulate) | [LastRoundAI 14](https://lastroundai.com/interview-questions/pytorch) |
| requires_grad 是否会影响所有张量运算 | 追踪从启用求导的输入出发的可导操作，整数和布尔不支持 | 已覆盖 | [让 PyTorch 求一个标量的梯度](index.html#grad-square) · [用 no_grad 暂停记录一个代码块](index.html#grad-modes) | [LastRoundAI 2](https://lastroundai.com/interview-questions/pytorch) |
| 叶子与中间量为什么有不同的 grad | 默认记录叶子槽，中间量需要提前 retain_grad | 已覆盖 | [查看叶子和中间值的梯度](index.html#grad-leaf) | [LastRoundAI 16](https://lastroundai.com/interview-questions/pytorch) |
| 截断一条路径和关掉整段记录有什么区别 | detach 局部断图而共享存储，no_grad 控制作用域内的新运算 | 已覆盖 | [让计算继续但停止某条求导路径](index.html#grad-detach) · [用 no_grad 暂停记录一个代码块](index.html#grad-modes) | [LastRoundAI 15](https://lastroundai.com/interview-questions/pytorch) |
| 比较 no_grad 和 inference_mode | 推理张量、视图与版本跟踪限制，跨回训练路径的使用条件 | 已覆盖 | [切换评估模式，关闭梯度记录](index.html#state-inference) · [冻结特征计算后仍训练输出头](index.html#state-inference-features) | [LastRoundAI 34](https://lastroundai.com/interview-questions/pytorch) |
| 同一张图第二次 backward 的结果 | 已保存数据的释放、retain_graph 和重新前向 | 已覆盖 | [要复用同一次前向，先保留求导记录](index.html#grad-retain-graph) | [LastRoundAI 41](https://lastroundai.com/interview-questions/pytorch) |
| 为什么改写已保存的 Tensor 会使反传失败 | 反向使用的前向保存值会校验版本，no_grad 不保护旧保存值 | 已覆盖 | [比较别名改写后的两条反传](index.html#grad-detached-version) · [在自定义求导里声明外部代码改过输入](index.html#grad-function-mark-dirty) | [LastRoundAI 46](https://lastroundai.com/interview-questions/pytorch) |
| 张量梯度钩子能观察什么 | 本次送达梯度与最终 .grad 不同，可记录某一条中间路径 | 已覆盖 | [观察本次反传和已积累梯度的区别](index.html#grad-hook-before-accumulate) · [只向一个叶子反传时，哪些张量钩子会收到梯度](index.html#grad-backward-selected-hooks) | [LastRoundAI 47](https://lastroundai.com/interview-questions/pytorch) |
| 动态图如何对应不同的前向 | 每次前向按真实执行的分支重新建立反向记录 | 已覆盖 | [合并经过同一输入的多条路径](index.html#grad-paths) · [两次 backward 会累加到同一个 grad](index.html#grad-accumulate) · [将依赖张量值的 Python 分支改成张量选择](index.html#project-compile-branch) | [TestLab 61](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 怎样为外部操作编写可反传 Function | forward/backward、保存输入、按参数对应返回梯度 | 已覆盖 | [让外部计算接收正确的上游梯度](index.html#grad-custom-numpy-backward) · [在自定义求导里声明外部代码改过输入](index.html#grad-function-mark-dirty) | [TestLab 90](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 激活检查点交换了什么 | 反向重算以少留前向中间值，需要验证随机源和重算一致 | 已覆盖 | [让反传重算时沿用 Dropout 的随机状态](index.html#train-checkpoint-rng) · [用实际保存项评估重算检查点](index.html#project-checkpoint-saved-tensors) | [TestLab 100](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |

## 模块与损失

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 搭出含一个隐藏层的前向 | Module 中注册线性层，前向串联并保留批轴 | 已覆盖 | [在 forward 中定义模块的计算](index.html#module-forward) · [线性层只替换最后一维](index.html#module-linear) · [让 Sequential 按顺序传递上一层的输出](index.html#module-sequential) | [Final Round AI 6](https://www.finalroundai.com/blog/pytorch-interview-questions) |
| 何时选 Sequential，何时自己写 forward | 按固定顺序组合模块，分支和多输入需说明实际数据流 | 已覆盖 | [让 Sequential 按顺序传递上一层的输出](index.html#module-sequential) · [在 forward 中定义模块的计算](index.html#module-forward) | [TestLab 9](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 有跳连的模型如何传递中间状态 | 前向显式保留输入和支路输出，再建立两条梯度路径 | 已覆盖 | [在 forward 中定义模块的计算](index.html#module-forward) · [合并经过同一输入的多条路径](index.html#grad-paths) | [LastRoundAI 21](https://lastroundai.com/interview-questions/pytorch) |
| 直接调用 forward 会漏掉什么 | Module.__call__ 负责运行已注册的钩子 | 已覆盖 | [在 forward 中定义模块的计算](index.html#module-forward) · [在一次前向中保留每次调用的输出](index.html#module-forward-hook) | [LastRoundAI 4](https://lastroundai.com/interview-questions/pytorch) |
| 函数式 ReLU 和模块 ReLU 怎么选 | 函数执行算子，模块封装设置并可注册到模型树 | 已覆盖 | [把激活接在线性层后](index.html#module-activation) · [把当前模式交给函数式 Dropout](index.html#module-functional-dropout) | [LastRoundAI 5](https://lastroundai.com/interview-questions/pytorch) |
| Tensor 与 nn.Parameter 赋给模型属性有何区别 | Parameter 会进入参数遍历和优化器输入 | 已覆盖 | [把参数和子模块交给父模块管理](index.html#module-registration) · [把派生权重用于前向，并检查它的求导路径](index.html#module-parameter-wrap-history) | [LastRoundAI 18](https://lastroundai.com/interview-questions/pytorch) |
| 普通 list 中的层和 ModuleList 有何区别 | 能做前向不等于已经被框架注册 | 已覆盖 | [把参数和子模块交给父模块管理](index.html#module-registration) | [LastRoundAI 20](https://lastroundai.com/interview-questions/pytorch) |
| 怎样用名字组织可训练的多个子层 | ModuleDict 按名字保存已注册子模块，ModuleList 用序列位置 | 已覆盖 | [把参数和子模块交给父模块管理](index.html#module-registration) | [TestLab 84](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 常量统计怎样跟随模型和保存 | 持久 buffer 和 Parameter 的参数遍历与状态字典行为 | 已覆盖 | [用缓冲区保存随模型迁移的常量](index.html#module-buffer) · [查看状态字典里的键](index.html#state-keys) | [TestLab 85](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 只数参与训练的参数元素 | parameters() 去重，requires_grad 判训练设置，numel 数元素 | 需补条件 | [把参数和子模块交给父模块管理](index.html#module-registration) · [分别控制求梯度和更新参数](index.html#train-parameters) | [TestLab 87](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| train 和 eval 改哪些行为 | 递归切模式，分别影响 Dropout 和 BatchNorm，与记录梯度独立 | 已覆盖 | [分别控制模块模式和梯度记录](index.html#module-modes) · [验证时保留 BatchNorm 的运行统计](index.html#module-batchnorm) | [LastRoundAI 19](https://lastroundai.com/interview-questions/pytorch) |
| 为什么 Dropout 训练时还会放大未关闭的项 | 训练 p 与保留值缩放，评估态保持输入 | 已覆盖 | [分别控制模块模式和梯度记录](index.html#module-modes) · [把当前模式交给函数式 Dropout](index.html#module-functional-dropout) · [按整条时间通道应用 Dropout](index.html#module-dropout1d-channels) | [TorchCode 17](https://github.com/duoan/TorchCode/blob/master/templates/17_dropout.ipynb) |
| BatchNorm 的训练和评估各用哪份统计 | 按通道统计、运行缓存和训练/评估边界 | 已覆盖 | [验证时保留 BatchNorm 的运行统计](index.html#module-batchnorm) · [区分训练归一化方差与运行方差](index.html#module-batchnorm-two-variances) · [组批时避免单样本的 BatchNorm 训练批](index.html#train-batchnorm-tail) | [TestLab 19](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 比较 CrossEntropyLoss 与 NLLLoss | 前者接 logits，后者接 log_softmax 后的对数概率 | 已覆盖 | [交叉熵读取整行分类分数和正确类编号](index.html#loss-cross-entropy) · [分别准备训练用对数概率和报表用概率](index.html#loss-nll-log-probabilities) | [TestLab 66](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 为什么分类训练不先手动 softmax | 分类损失会执行自己的归一化，概率显示另走一条路径 | 已覆盖 | [交叉熵读取整行分类分数和正确类编号](index.html#loss-cross-entropy) · [分别准备训练用对数概率和报表用概率](index.html#loss-nll-log-probabilities) | [TestLab 67](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 比较 BCELoss 与 BCEWithLogitsLoss | 概率与 logits 输入合同，融合写法的数值稳定性 | 已覆盖 | [保留 logits 训练，在输出时读 sigmoid 概率](index.html#module-binary-probability) · [二元交叉熵的标签与原始分数同形](index.html#loss-bce-logits) | [TestLab 68](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| MSE、CTC、BCE 分别接受什么数据 | 预测形状、二分类目标及对齐式序列的张量接口 | 已覆盖 | [均方误差按位置比较预测和目标](index.html#loss-mse) · [按每条 CTC 标签的长度归一化](index.html#loss-ctc-mean-length) · [二元交叉熵的标签与原始分数同形](index.html#loss-bce-logits) | [Tpoint Tech 11](https://www.tpointtech.com/pytorch-interview-questions) |
| 如何稳定地计算 Softmax | 指定类别轴，减去该轴的最大值再指数化可避免溢出 | 需补条件 | [先平移原始分数，再验收 Softmax 的有限性](index.html#module-softmax-stable-shift) · [在哪个轴把分类分数变成概率](index.html#module-softmax) | [TorchCode 2](https://github.com/duoan/TorchCode/blob/master/templates/02_softmax.ipynb) |
| 自己写一层 Linear 怎样组织 weight 和 bias | 权重按输出行，x 乘权重转置后广播加偏置 | 已覆盖 | [线性层只替换最后一维](index.html#module-linear) · [每个输出用一行权重和一个偏置](index.html#module-linear-parameters) | [TorchCode 3](https://github.com/duoan/TorchCode/blob/master/templates/03_linear.ipynb) |
| Conv1d、Conv2d 和 Conv3d 的输入关系 | 批轴、通道轴和空间或时间轴的位置 | 已覆盖 | [把一维信号交给 Conv1d](index.html#module-conv1d) · [用两个图像窗口核对 Conv2d 的核方向](index.html#module-conv2d-kernel-order) · [在视频卷积前对齐通道和时间轴](index.html#module-conv3d-time-channel-order) | [Tpoint Tech 21](https://www.tpointtech.com/pytorch-interview-questions) |
| 卷积的步长、核和填充怎样改变窗口 | 卷积沿空间取窗，扩张、步长和填充影响读取坐标 | 已覆盖 | [用两个图像窗口核对 Conv2d 的核方向](index.html#module-conv2d-kernel-order) · [把 Conv2d 的复制边缘拆成显式填充](index.html#module-conv2d-replicate-functional) · [区分卷积的窗内采样与窗间步长](index.html#module-conv1d-window-steps) | [TorchCode 22](https://github.com/duoan/TorchCode/blob/master/templates/22_conv2d.ipynb) |
| RNN、LSTM、GRU 的状态接口有什么区别 | 状态参数、输出形状和逐时间步骤的 PyTorch 约定 | 已覆盖 | [在分块前向之间传递循环层状态](index.html#module-rnn-chunks) · [用交叉权重观察 GRU 重置门的位置](index.html#module-gru-reset-placement) · [给投影 LSTM 分别分配输出状态和记忆](index.html#module-lstm-projection-states) | [TestLab 28](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 按特征做 LayerNorm 时统计的轴 | 最后若干轴由 normalized_shape 指定，仿射参数跟随形状 | 已覆盖 | [从末轴选择 LayerNorm 的统计范围](index.html#module-layernorm-axes) · [用仿射参数的形状判断校准粒度](index.html#module-norm-affine-axes) | [TorchCode 4](https://github.com/duoan/TorchCode/blob/master/templates/04_layernorm.ipynb) |
| RMSNorm 和 LayerNorm 的计算范围 | RMSNorm 不减均值，归一与数值精度受 eps 影响 | 已覆盖 | [用公共偏移区分 LayerNorm 和 RMSNorm](index.html#module-layernorm-versus-rmsnorm) · [跨精度比较时固定 RMSNorm 的 eps](index.html#module-rmsnorm-epsilon-dtype) | [TorchCode 8](https://github.com/duoan/TorchCode/blob/master/templates/08_rmsnorm.ipynb) |
| 查询 Embedding 的输入和梯度 | 整数索引读取参数行，重复位置及 padding 的梯度语义 | 已覆盖 | [让填充值编号不贡献查表梯度](index.html#module-embedding-padding) · [只更新本批实际查到的嵌入行](index.html#train-sparse-adam-embedding) | [TorchCode 18](https://github.com/duoan/TorchCode/blob/master/templates/18_embedding.ipynb) |
| 用 torch.erf 得到精确 GELU | 精确公式用逐元素 erf，tanh 近似可能得到不同数值 | 需补条件 | [迁移 GELU 时保留训练中的近似配置](index.html#module-gelu-approximation) | [TorchCode 19](https://github.com/duoan/TorchCode/blob/master/templates/19_gelu.ipynb) |
| 重置线性层时怎样按 fan_in 初始化 | Kaiming 的 fan 模式、矩阵排布和非线性参数 | 需补条件 | [核对 Linear 的 Kaiming 初始化使用哪一轴](index.html#module-kaiming-fan-mode) · [每个输出用一行权重和一个偏置](index.html#module-linear-parameters) | [TorchCode 20](https://github.com/duoan/TorchCode/blob/master/templates/20_weight_init.ipynb) |
| 用 PyTorch 张量写缩放点积注意力 | Q/K/V、得分轴、缩放和归约与输出形状 | 已覆盖 | [用一次注意力读取两个值](index.html#module-attention-first) · [分别屏蔽未来读数和缺失键](index.html#module-attention-two-masks) | [TestLab 91](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 因果注意力怎样屏蔽未来项 | 注意力遮罩作用在查询与键的格子上，验证未来值不能影响过去 | 已覆盖 | [用一次注意力读取两个值](index.html#module-attention-first) · [分别屏蔽未来读数和缺失键](index.html#module-attention-two-masks) | [TorchCode 9](https://github.com/duoan/TorchCode/blob/master/templates/09_causal_attention.ipynb) |
| 交叉注意力里的 Q 与 K/V 来自哪里 | 查询长度决定输出位置，键和值须对齐，批轴一致 | 已覆盖 | [用一次注意力读取两个值](index.html#module-attention-first) · [分别屏蔽未来读数和缺失键](index.html#module-attention-two-masks) | [TorchCode 23](https://github.com/duoan/TorchCode/blob/master/templates/23_cross_attention.ipynb) |
| 怎样把一个编码器堆成 TransformerEncoder | 编码器输入和遮罩以及层配置的 PyTorch 约定 | 已覆盖 | [用零残差支路区分编码层的归一化位置](index.html#module-transformer-norm-first) · [用一次局部赋值判断编码器是否共享模板](index.html#module-transformer-encoder-copy) · [分别屏蔽未来读数和缺失键](index.html#module-attention-two-masks) | [TestLab 92](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |

## 数据读取与组批

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 手写 map-style Dataset 需要哪些方法 | __getitem__、__len__ 和样本索引的对应 | 已覆盖 | [在读取样本时计算输入特征](index.html#data-map-dataset) | [LastRoundAI 8](https://lastroundai.com/interview-questions/pytorch) |
| Dataset 和 DataLoader 分担什么职责 | 数据集交单个样本，加载器选择、分批、组装 | 已覆盖 | [在读取样本时计算输入特征](index.html#data-map-dataset) · [组批时在最前面增加样本维](index.html#data-batches) · [让 collate_fn 组装不等长读数](index.html#data-collate) | [TensorTonic 14](https://www.tensortonic.com/guides/pytorch-interview-questions#q14) |
| 增加 num_workers 何时改变取样方式 | 子进程数据集实例、工作进程启动与随机状态 | 已覆盖 | [给每个读取进程分配不同样本](index.html#data-worker-shards) · [让每个读取进程初始化自己的增强随机流](index.html#data-worker-seed-owned-rng) | [TestLab 72](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| pin_memory 对加载器交付做了什么 | CPU 张量可使用页锁定内存，设备拷贝仍由调用方执行 | 已覆盖 | [给每个读取进程分配不同样本](index.html#data-worker-shards) | [TestLab 73](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 默认组批不能叠放时如何传入 collate_fn | 自定义接收样本列表，输出结构是该批最终形式 | 已覆盖 | [让 collate_fn 组装不等长读数](index.html#data-collate) · [看清默认组批在列表里沿哪一层拼接](index.html#data-collate-collections) | [TestLab 74](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 变长序列如何不把补齐位置当真实帧 | pad、lengths、pack 顺序与恢复次序 | 已覆盖 | [让 collate_fn 组装不等长读数](index.html#data-collate) · [压紧变长批次后按同样顺序打包标签](index.html#data-packed-label-order) · [将压紧批的循环层末态按原编号交付](index.html#data-packed-rnn-state-order) | [TestLab 75](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 迭代式与按位置访问的数据源有什么区别 | IterableDataset 自定顺序，多进程按 worker 分片 | 已覆盖 | [在读取样本时计算输入特征](index.html#data-map-dataset) · [从数据流逐条读样本](index.html#data-iterable) · [给每个读取进程分配不同样本](index.html#data-worker-shards) | [TestLab 76](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 何时需要定制 Sampler 而非 shuffle | 采样器决定要读取的数据位置和次序，组批保持其语义 | 已覆盖 | [按加载位置取样并按 ID 配对](index.html#data-position-sampler) · [区分数据量、采样量和实际处理量](index.html#data-subset-sampler-counts) | [LastRoundAI 28](https://lastroundai.com/interview-questions/pytorch) |
| 为什么 worker 变多可能让小型数据更慢 | 考虑启动、组批和读取开销，用实际固定负载验证 | 需补条件 | [在工作进程内建立文件读取器](index.html#data-worker-file) · [测量时对齐部署的 CPU 线程数](index.html#project-benchmark-threads) | [LastRoundAI 29](https://lastroundai.com/interview-questions/pytorch) |
| 按类别改样本的抽取机会 | WeightedRandomSampler 取相对权重并按位置映射 | 已覆盖 | [按样本权重抽样，均衡已出现的类别](index.html#data-weighted-sampler) · [先排除禁选项，再做无放回采样](index.html#data-weighted-zero-without-replacement) | [TestLab 36](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |

## 训练与诊断

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 每次迭代为什么要清除梯度 | backward 累加，清理梯度并不清除动量 | 已覆盖 | [两次 backward 会累加到同一个 grad](index.html#grad-accumulate) · [让梯度回到 None](index.html#train-zero) | [LastRoundAI 3](https://lastroundai.com/interview-questions/pytorch) |
| 走一轮最小训练循环 | 先清梯度，前向 loss，再反向及 optimizer.step | 已覆盖 | [先反传，再更新](index.html#train-order) · [让数据加载器驱动训练循环](index.html#train-loop) | [LastRoundAI 6](https://lastroundai.com/interview-questions/pytorch) |
| 在线性回归中怎样手算和验证一步 SGD | 由反传读取当前梯度并与权重位移核对 | 已覆盖 | [用 SGD 更新一次权重](index.html#train-sgd) · [每个输出用一行权重和一个偏置](index.html#module-linear-parameters) | [Final Round AI 8](https://www.finalroundai.com/blog/pytorch-interview-questions) |
| 训练和验证的循环怎样衔接 | 在验证入口切模式并按有效样本汇总，不更新参数 | 已覆盖 | [让数据加载器驱动训练循环](index.html#train-loop) · [把验证批次汇总为样本平均损失](index.html#train-validation) | [TestLab 62](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 用多个小批次代替一次整批更新 | 按累计窗口的样本数合并梯度，只更新一次 | 已覆盖 | [按样本权重累积多个批次的梯度](index.html#train-accumulation) | [LastRoundAI 11](https://lastroundai.com/interview-questions/pytorch) |
| mean 和 sum 反传在批长改变时的区别 | 按实际分母缩放各微批，不能把不同批均值直接等权取平均 | 已覆盖 | [按样本权重累积多个批次的梯度](index.html#train-accumulation) · [把验证批次汇总为样本平均损失](index.html#train-validation) · [按有效类别权重汇总交叉熵](index.html#loss-weighted-mean) | [LastRoundAI 25](https://lastroundai.com/interview-questions/pytorch) |
| 学习率调度在参数更新的哪边执行 | 调度器为下次更新设置速率，指标型调度器是另一合同 | 已覆盖 | [从检查点恢复训练的下一轮](index.html#state-resume) · [让学习率在预热结束后交给下一阶段](index.html#train-sequential-lr) | [LastRoundAI 23](https://lastroundai.com/interview-questions/pytorch) |
| 如何安排预热后再做余弦退火 | 先暖启再切换基础速率的定序，余弦尾段的行为 | 已覆盖 | [让学习率预热跟随每一次更新](index.html#train-warmup) · [让学习率在预热结束后交给下一阶段](index.html#train-sequential-lr) · [在余弦学习率到达最低值后保持](index.html#train-cosine-annealing-floor) | [TorchCode 30](https://github.com/duoan/TorchCode/blob/master/templates/30_cosine_lr.ipynb) |
| 区分带动量 SGD、Adam 和 AdamW | 缓冲更新与矩历史、自适应步长及衰减适用范围 | 已覆盖 | [观察 SGD 首步如何建立动量缓冲](index.html#train-momentum-dampening) · [查看 AdamW 在两次更新之间保存的状态](index.html#train-adamw) · [比较损失里的 L2 与 AdamW 的衰减](index.html#train-adamw-l2) | [TestLab 69](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| AdamW 的衰减和普通 L2 梯度有什么区别 | 权重衰减是否进入梯度矩估计 | 已覆盖 | [比较损失里的 L2 与 AdamW 的衰减](index.html#train-adamw-l2) · [查看 AdamW 在两次更新之间保存的状态](index.html#train-adamw) | [TestLab 70](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 怎样给不同层设不同学习率 | 参数组选项与优化器默认值各自的作用范围 | 已覆盖 | [用参数组控制 SGD 的权重衰减](index.html#train-weight-decay) · [分别控制求梯度和更新参数](index.html#train-parameters) | [TestLab 71](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 怎么选范数裁剪或逐项裁剪 | 比较全向量同系数与每元素独立限制 | 已覆盖 | [在更新前裁剪梯度的总范数](index.html#train-clip) · [分别限制梯度范数和单个梯度值](index.html#train-clip-by-value) | [Index.dev 34](https://www.index.dev/interview-questions/pytorch) |
| 怎样在验证指标停滞时早停并返回最好权重 | 用验证结果驱动 patience，独立保存最佳状态，恢复评估 | 缺讲解 | [根据验证损失早停，恢复表现最好的权重](index.html#state-early-stop-best) · [把验证批次汇总为样本平均损失](index.html#train-validation) | [TestLab 88](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 怎样只训练新头后再解冻原模型 | 参数冻结、优化器分组以及静态 BatchNorm 模式都要检查 | 已覆盖 | [分别控制求梯度和更新参数](index.html#train-parameters) · [控制模块行为和梯度记录](index.html#train-eval-modes) · [迁移不同子模块的训练模式](index.html#module-mixed-training-modes) | [TestLab 40](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 怎样编写一个可微的自定义损失 | 前向用可导张量运算，按业务归约并验证梯度 | 已覆盖 | [均方误差按位置比较预测和目标](index.html#loss-mse) · [合并经过同一输入的多条路径](index.html#grad-paths) · [按样本权重累积多个批次的梯度](index.html#train-accumulation) | [TestLab 89](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| autocast 的含义是什么 | 根据算子选择低精度或原精度，自定义统计仍要明确 dtype | 已覆盖 | [用 CPU autocast 改计算精度并保留参数类型](index.html#storage-cpu-autocast) · [在外层混精中保留一次单精度运算](index.html#storage-autocast-nested-disable) | [LastRoundAI 30](https://lastroundai.com/interview-questions/pytorch) |
| GradScaler 怎样与真实一步配合 | 缩放反传，先反缩放再裁剪，非有限时跳过并更新缩放器 | 已覆盖 | [在可复现的步内时点保存缩放梯度](index.html#state-gradscaler-mid-step) · [恢复倍率时也恢复下一次增长的计数](index.html#state-gradscaler-resume) · [用 CPU autocast 改计算精度并保留参数类型](index.html#storage-cpu-autocast) | [LastRoundAI 43](https://lastroundai.com/interview-questions/pytorch) |

## 保存、恢复与推理

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 模型状态字典会保存哪些条目 | 参数和持久 buffer，当前状态与独立快照的别名 | 已覆盖 | [查看状态字典里的键](index.html#state-keys) · [保留训练中表现最好的一份状态](index.html#state-snapshot) | [LastRoundAI 7](https://lastroundai.com/interview-questions/pytorch) |
| 保存整模型和保存 state_dict 有何区别 | 恢复时需要模型定义，受限加载对象类型及可信边界 | 已覆盖 | [保存权重，在 CPU 上加载](index.html#state-save) | [LastRoundAI 12](https://lastroundai.com/interview-questions/pytorch) |
| 怎样继续下一步训练 | 恢复优化器、调度器和随机源，真实下一步对照 | 已覆盖 | [从检查点恢复训练的下一轮](index.html#state-resume) · [恢复优化器前核对参数组顺序](index.html#state-adam-order) | [TestLab 78](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 加载权重后怎样进入实际推理 | 先建相应结构并 load_state_dict，再选择 eval 和推理记录模式 | 已覆盖 | [保存权重，在 CPU 上加载](index.html#state-save) · [切换评估模式，关闭梯度记录](index.html#state-inference) | [TestLab 35](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 如何把来自其他设备的检查点读到 CPU | map_location 和 weights_only 属不同职责 | 已覆盖 | [保存权重，在 CPU 上加载](index.html#state-save) | [TensorTonic 17](https://www.tensortonic.com/guides/pytorch-interview-questions#q17) |

## 运行与性能验收

| 问题 | 要教清的 PyTorch 规则 | 修订前 | 当前课节 | 来源 |
|---|---|---|---|---|
| 怎么让随机行为复现 | 种子、局部 generator、随机源状态、顺序与环境记录 | 已覆盖 | [重放一次随机排列](index.html#project-reproducibility) · [给随机取样器自己的随机数生成器](index.html#data-reproducible) | [LastRoundAI 13](https://lastroundai.com/interview-questions/pytorch) |
| 复现运行为什么还要约束确定性算子 | 相同种子不能覆盖实现差异，验证固定版本与设备 | 已覆盖 | [重放一次随机排列](index.html#project-reproducibility) · [在严格确定性模式下验收算子选择](index.html#project-deterministic-operators) | [TestLab 49](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 怎样用 profiler 找到实际瓶颈 | CPU 算子时间、次数、形状和稳定验收策略 | 已覆盖 | [用 profiler 观察 CPU 前向运算](index.html#project-cpu-profiler) · [用输入形状拆分同名算子的统计](index.html#project-profiler-input-shapes) | [TestLab 94](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 怎样诊断训练过程中内存增长 | 验证实际 CPU 张量分配与释放，区分累积分配、峰值和残留 | 已覆盖 | [从 CPU 内存事件计算工作区存量峰值](index.html#project-profiler-memory-peak) · [用实际保存项评估重算检查点](index.html#project-checkpoint-saved-tensors) | [Index.dev 33](https://www.index.dev/interview-questions/pytorch) |
| torch.compile 负责什么 | 与 eager 比较结果并观察真实捕获、守卫和重新编译 | 已覆盖 | [用可执行的后端检查图捕获](index.html#project-compile) · [将依赖张量值的 Python 分支改成张量选择](index.html#project-compile-branch) · [验收标量阈值变化是否触发重新编译](index.html#project-compile-scalar-cache) | [LastRoundAI 35](https://lastroundai.com/interview-questions/pytorch) |
| 为什么 compile 路线不一定快 | 编译启动和重复捕获要与稳态分开，编译不能替代实际性能验证 | 已覆盖 | [将需要支持的输入布局都纳入预热](index.html#project-compile-layout-warmup) · [测量时对齐部署的 CPU 线程数](index.html#project-benchmark-threads) | [LastRoundAI 48](https://lastroundai.com/interview-questions/pytorch) |
| 比较 TorchScript trace 与 script 的依赖 | 历史格式、数据依赖分支及现代导出路径的版本边界 | 缺讲解 | [读旧 TorchScript 时验收示例没走到的分支](index.html#project-legacy-trace-branch) · [重载导出文件后分别验收数据分支](index.html#project-export-tensor-branch) | [Index.dev 10](https://www.index.dev/interview-questions/pytorch) |
| 定位形状不匹配或反向 NaN | 按实际形状、数据类型和有限性逐项核对，使用求导诊断查前向位置 | 已覆盖 | [从最后一个轴对齐广播](index.html#tensor-broadcast) · [在反传前检查非有限损失](index.html#train-finite) · [从反传诊断回到创建算子的前向位置](index.html#project-anomaly-forward-trace) | [TensorTonic 18](https://www.tensortonic.com/guides/pytorch-interview-questions#q18) |
| 评估一个 CPU 推理入口时实测什么 | 实际配置、值、批次及无梯度路径的验收 | 已覆盖 | [切换评估模式，关闭梯度记录](index.html#state-inference) · [按结果的含义选择检查精度](index.html#project-value-checks) · [项目三 · 保存权重并预测新输入](index.html#project-regression-inference) | [TestLab 37](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
