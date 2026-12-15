# PyTorch 公开题库千题预审

先用公开题查找常见缺口，再用独立新题验收。这里将题面归并到八个领域的可判断规则。行为以 PyTorch 2.15.0 文档和 CPU 实跑为依据。[课程范围](SCOPE.md) · [首批 101 道题逐题核对](INTERVIEW-AUDIT.md) · [独立出题成绩](COVERAGE-REVIEW.md)

## 公开来源

收录 1,058 道公开题目和练习，另有 1,200 条 Stack Overflow 社区问答。首批 101 道来自其中若干来源。以下数字以能定位到实际题面的原始条目为单位。

| 题面来源类型 | 收录条目 |
|---|---:|
| 面试问答题面 | 418 |
| 面试编程练习 | 40 |
| 测验题 | 528 |
| 课程实作 | 72 |
| 社区问答 | 1200 |

题干统一大小写、去掉开头编号和部分题名冗余词后，发现 13 组字面重复，组内多出 13 条。不同问法也可能考同一规则。收录要求能读到题面；题数广告、访谈技巧不计入。题目选项和已加载的答案帮助判定主题，核对结论以目标版本为准。

来源及收录量如下。链接进入原站，表内短号沿用站内序号或本次抽取的题面顺序。

| 来源 | 题数 |
|---|---:|
| [Tpoint Tech](https://www.tpointtech.com/pytorch-interview-questions) | 50 |
| [TensorTonic](https://www.tensortonic.com/guides/pytorch-interview-questions) | 20 |
| [Index.dev](https://www.index.dev/interview-questions/pytorch) | 50 |
| [LastRoundAI](https://lastroundai.com/interview-questions/pytorch) | 50 |
| [Final Round AI](https://www.finalroundai.com/blog/pytorch-interview-questions) | 25 |
| [Zero To Mastery](https://zerotomastery.io/blog/pytorch-interview-questions/) | 22 |
| [TestLab](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) | 100 |
| [Adaface](https://www.adaface.com/blog/pytorch-interview-questions/) | 32 |
| [DataFlair](https://data-flair.training/blogs/pytorch-interview-questions/) | 38 |
| [TorchCode](https://github.com/duoan/TorchCode/blob/master/templates/01_relu.ipynb) | 40 |
| [TutorialsPoint](https://www.tutorialspoint.com/pytorch/quiz_on_pytorch_terminologies.htm) | 20 |
| [ITExamTools](https://itexamtools.com/top-100-pytorch-courses-and-mcqs/) | 20 |
| [AI Online Course](https://www.aionlinecourse.com/ai-quiz-questions/pytorch/cuda-operations) | 450 |
| [GeekyScript](https://geekyscript.com/tutorial/pytorch-essentials/pytorch-essentials-activation-functions-and-loss-functions) | 38 |
| [NOA Labs](https://noalabs.org/pytorch/interview-questions) | 16 |
| [DevInterview](https://devinterview.io/blog/pytorch-interview-questions/) | 15 |
| [Venoda](https://venoda.hatenablog.com/entry/2021/06/12/013619) | 70 |
| [Imperial College London](https://python.pages.doc.ic.ac.uk/lessons/pytorch/03-torch-tensors/06-operations-exercise.html) | 2 |

社区题按站点分数分页获取。题量会受来源分布、排序和时间影响。[Stack Overflow 的 PyTorch 标签](https://stackoverflow.com/questions/tagged/pytorch)

## 八域知识对照

人工核对下表 48 组规则，共引用 128 道代表题。先读题面和必要上下文，再从课节找到能推出答案的条件。关键词用于归集候选。表中结论对应所核对的规则，题目总数包含不同难度、重复机制和范围外条目。CPU 主线按课程范围取舍 GPU 驱动、分布式部署、外部生态工具、网络结构和通用数学题。

### 张量操作

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| 从值推断形状和 dtype；零维张量仍有 dtype，item 要求恰好一个元素 | [从列表创建第一个张量](index.html#tensor-first) · [用 dtype 指定元素类型](index.html#tensor-dtype) · [区分标量张量和 Python 数字](index.html#tensor-scalar) | 已有，补明多元素真值 | [testlab 51](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 57727372](https://stackoverflow.com/questions/57727372/how-do-i-get-the-value-of-a-tensor-in-pytorch) |
| 插入或删除单例轴；展平时确定是否保留批轴 | [添一个轴，把偏移改为按行](index.html#tensor-unsqueeze) · [让 Sequential 按顺序传递上一层的输出](index.html#module-sequential) | 已有 | [testlab 54](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 57237352](https://stackoverflow.com/questions/57237352/what-does-unsqueeze-do-in-pytorch) |
| 从末轴对齐；单例轴可扩展；广播也可能掩盖形状错误 | [从最后一个轴对齐广播](index.html#tensor-broadcast) · [让数值比较也检查形状契约](index.html#project-check-shape) | 已有 | [testlab 55](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 17](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 51097719](https://stackoverflow.com/questions/51097719/add-substract-between-matrix-and-vector-in-pytorch) |
| 基本切片、成对高级下标和按原有轴读取是不同的输入合同 | [沿轴选择一个值或一段值](index.html#tensor-index) · [把行号和列号配成坐标](index.html#tensor-paired-index) · [为每行指定不同的列](index.html#tensor-gather) | 已有 | [testlab 31](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 50999977](https://stackoverflow.com/questions/50999977/what-does-gather-do-in-pytorch-in-layman-terms) · [stackoverflow 61311688](https://stackoverflow.com/questions/61311688/index-a-torch-tensor-with-an-array) |
| cat 沿现有轴连接，stack 建立新轴 | [沿已有轴拼接](index.html#tensor-cat) · [沿新轴叠放样本](index.html#tensor-stack) | 已有 | [testlab 99](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 54307225](https://stackoverflow.com/questions/54307225/stack-vs-cat-in-pytorch) · [stackoverflow 54727686](https://stackoverflow.com/questions/54727686/concat-tensors-in-pytorch) |
| 按轴归约时决定保留轴；排序可返回值和对应位置 | [沿指定轴归约](index.html#tensor-reduce) · [归约后保留轴再做广播](index.html#tensor-keepdim) · [保持同分项的原顺序](index.html#tensor-stable-sort) | 已有 | [stackoverflow 54057112](https://stackoverflow.com/questions/54057112/indexing-the-max-elements-in-a-multidimensional-tensor-in-pytorch) · [aionline 17](https://www.aionlinecourse.com/ai-quiz-questions/pytorch/tensor-operations) |
| 区分逐元素乘、矩阵积和批量矩阵积 | [从逐元素乘法走到矩阵乘法](index.html#tensor-matmul) · [在最后两轴执行矩阵乘法](index.html#tensor-batched-matmul) | 已有 | [stackoverflow 44524901](https://stackoverflow.com/questions/44524901/how-to-multiply-matrices-in-pytorch) · [stackoverflow 44875430](https://stackoverflow.com/questions/44875430/pytorch-element-wise-multiplication-between-a-variable-and-a-tensor) · [stackoverflow 61875963](https://stackoverflow.com/questions/61875963/pytorch-row-wise-dot-product) |

### 存储和设备

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| view 受步长约束；reshape 在需要时复制；contiguous 允许直接返回现有布局 | [用步长读懂转置](index.html#storage-stride) · [修改切片会写回原张量](index.html#storage-view) · [选择 view 或 reshape](index.html#storage-reshape) | 已有 | [testlab 53](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [tensortonic 3](https://www.tensortonic.com/guides/pytorch-interview-questions#q3) · [stackoverflow 48915810](https://stackoverflow.com/questions/48915810/what-does-contiguous-do-in-pytorch) |
| 赋值只取得另一对象引用，clone 复制数据但可传回梯度 | [用 clone 得到独立数据](index.html#storage-clone) · [让计算继续但停止某条求导路径](index.html#grad-detach) | 已有 | [stackoverflow 55266154](https://stackoverflow.com/questions/55266154/pytorch-preferred-way-to-copy-a-tensor) · [testlab 60](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| from_numpy 与 as_tensor 的兼容共享，torch.tensor 主动复制 | [用 from_numpy 共享 CPU 数组](index.html#storage-numpy) · [先判断 as_tensor 能否复用编辑目标](index.html#storage-as-tensor-edit) · [用 dtype 指定元素类型](index.html#tensor-dtype) | 已有 | [testlab 4](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 52](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 62033283](https://stackoverflow.com/questions/62033283/is-torch-as-tensor-the-same-as-torch-from-numpy-for-a-numpy-array-on-a-cpu) |
| 把显式目标 dtype 和 device 与 Tensor.to 的返回值一起检查 | [统一设备和 dtype 再计算](index.html#storage-to) · [探测 CUDA 与 MPS 的可用性](index.html#project-device-check) | 已有 | [testlab 64](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 56741087](https://stackoverflow.com/questions/56741087/how-to-fix-runtimeerror-expected-object-of-scalar-type-float-but-got-scalar-typ) |
| 展开可以用零步长，同一物理位置存在多个逻辑索引 | [用 expand 扩展长度为 1 的轴](index.html#storage-expand) · [隔离部分重叠切片的读取](index.html#storage-overlap-copy) | 已有 | [tensortonic 4](https://www.tensortonic.com/guides/pytorch-interview-questions#q4) |

### 自动求导

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| 标量反传；向量反传用同形状种子合并贡献；grad 查询与累加区分 | [让 PyTorch 求一个标量的梯度](index.html#grad-square) · [给多元素输出提供反传起点](index.html#grad-vector) · [用 autograd.grad 直接拿到梯度](index.html#grad-functional) | 已有 | [testlab 7](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 43451125](https://stackoverflow.com/questions/43451125/pytorch-what-are-the-gradient-arguments) · [stackoverflow 66811113](https://stackoverflow.com/questions/66811113/why-do-we-need-to-pass-the-gradient-parameter-to-the-backward-function-in-pytorc) |
| 默认叶子填入 .grad；转换产生非叶子时，可决定将哪个值交给优化器 | [查看叶子和中间值的梯度](index.html#grad-leaf) · [先转换 dtype 再建立可训练叶子](index.html#grad-cast-leaf) | 已有，补上转换后断开路径的写法 | [testlab 5](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 16](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 53051913](https://stackoverflow.com/questions/53051913/modifying-a-pytorch-tensor-and-then-getting-the-gradient-lets-the-gradient-not-w) |
| 区分 detach、no_grad、inference_mode，及其与模型评估的关系 | [让计算继续但停止某条求导路径](index.html#grad-detach) · [用 no_grad 暂停记录一个代码块](index.html#grad-modes) · [切换评估模式，关闭梯度记录](index.html#state-inference) | 已有 | [tensortonic 7](https://www.tensortonic.com/guides/pytorch-interview-questions#q7) · [testlab 57](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 55627780](https://stackoverflow.com/questions/55627780/evaluating-pytorch-models-with-torch-no-grad-vs-model-eval) |
| 保存的前向值被改写时触发版本检查；识别旧 .data 的静默问题 | [比较别名改写后的两条反传](index.html#grad-detached-version) · [用可写的独立快照保护前向保存值](index.html#grad-legacy-data-mutation) | 已有 | [lastround 46](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 48274929](https://stackoverflow.com/questions/48274929/pytorch-runtimeerror-trying-to-backward-through-the-graph-a-second-time-but) · [stackoverflow 57631705](https://stackoverflow.com/questions/57631705/runtimeerror-one-of-the-variables-needed-for-gradient-computation-has-been-modi) |
| 重复反传何时要保留图；循环状态可以留值并切断上一训练段路径 | [要复用同一次前向，先保留求导记录](index.html#grad-retain-graph) · [带状态分段训练时，按段截断反向路径](index.html#train-rnn-detach-between-chunks) | 新增独立课节 | [lastround 41](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 48274929](https://stackoverflow.com/questions/48274929/pytorch-runtimeerror-trying-to-backward-through-the-graph-a-second-time-but) · [stackoverflow 51743214](https://stackoverflow.com/questions/51743214/is-data-still-useful-in-pytorch) |
| 用 autograd.Function 保存需要的前向值，按合同返回梯度，可用 gradcheck 对照 | [让外部计算接收正确的上游梯度](index.html#grad-custom-numpy-backward) · [给自定义求导函数留一个纯报表输出](index.html#grad-custom-report) · [用二阶梯度检查区分两个一阶正确的实现](index.html#gradcheck-second-derivatives) | 已有 | [testlab 90](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 57627406](https://stackoverflow.com/questions/57627406/how-to-use-autograd-gradcheck-in-pytorch) |
| JVP、VJP 和向量化可定位不同方向上的梯度；按接口核对 dtype | [给多元素输出提供反传起点](index.html#grad-vector) · [沿同一输入方向观察多个输出](index.html#grad-jvp) · [把逐样本求导拆成 grad 和 vmap](index.html#grad-vmap-transform) | 已有，补明两种 Jacobian 策略的 dtype | [testlab 15](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 50](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 56480578](https://stackoverflow.com/questions/56480578/pytorch-most-efficient-jacobian-hessian-calculation) |

### 模型和损失

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| Parameter、缓冲区、普通属性分别参与注册、移动和状态字典 | [把参数和子模块交给父模块管理](index.html#module-registration) · [用缓冲区保存随模型迁移的常量](index.html#module-buffer) · [查看状态字典里的键](index.html#state-keys) | 已有，补明参数计数 | [tensortonic 8](https://www.tensortonic.com/guides/pytorch-interview-questions#q8) · [testlab 85](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 49201236](https://stackoverflow.com/questions/49201236/check-the-total-number-of-parameters-in-a-pytorch-model) |
| 用 ModuleList、ModuleDict 或 Sequential 注册子层；有跨层依赖时显式 forward | [用 ModuleList 注册一组子模块](index.html#module-list) · [按名字路由并注册多个预测头](index.html#module-dict) · [让 Sequential 按顺序传递上一层的输出](index.html#module-sequential) · [复制切出的 Sequential 再独立修改](index.html#module-sequential-shared-slice) | 已有，补明跨层保留与枚举去重 | [testlab 9](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 84](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 21](https://lastroundai.com/interview-questions/pytorch) |
| model(x) 调用 forward，并经过模块钩子；无状态激活可写成函数 | [在 forward 中定义模块的计算](index.html#module-forward) · [在一次前向中保留每次调用的输出](index.html#module-forward-hook) · [把激活接在线性层后](index.html#module-activation) | 已有，补明直接调用时的钩子和注册差异 | [testlab 97](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 4](https://lastroundai.com/interview-questions/pytorch) · [lastround 5](https://lastroundai.com/interview-questions/pytorch) |
| 用原始 logits 输入交叉熵，NLL 接对数概率，按二元损失入口选择概率或原始分数 | [交叉熵读取整行分类分数和正确类编号](index.html#loss-cross-entropy) · [分别准备训练用对数概率和报表用概率](index.html#loss-nll-log-probabilities) · [二元交叉熵的标签与原始分数同形](index.html#loss-bce-logits) · [区分二元交叉熵读概率和读原始分数的入口](index.html#loss-bce-probability-contract) | 补上概率入口与极端值反传对照 | [testlab 66](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 67](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 68](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 55030217](https://stackoverflow.com/questions/55030217/shall-i-apply-softmax-before-cross-entropy) |
| train 与 eval 改变 Dropout 和 BatchNorm 的前向行为 | [分别控制模块模式和梯度记录](index.html#module-modes) · [验证时保留 BatchNorm 的运行统计](index.html#module-batchnorm) · [控制模块行为和梯度记录](index.html#train-eval-modes) | 已有 | [testlab 19](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 58](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 60018578](https://stackoverflow.com/questions/60018578/what-does-model-eval-do-in-pytorch) |
| 按 fan 与 gain 选 Kaiming 或 Xavier；已有分布条件时显式指定正态均值和标准差 | [核对 Linear 的 Kaiming 初始化使用哪一轴](index.html#module-kaiming-fan-mode) · [从输入数和输出数计算 Xavier 初始化的尺度](index.html#module-xavier-gain) · [为参数指定正态初始化的均值和标准差](index.html#module-normal-init-direct) | 补上 Xavier 与显式正态初始化 | [testlab 20](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [torchcode 20](https://github.com/duoan/TorchCode/blob/master/templates/20_weight_init.ipynb) · [stackoverflow 49433936](https://stackoverflow.com/questions/49433936/how-do-i-initialize-weights-in-pytorch) · [aionline 13](https://www.aionlinecourse.com/ai-quiz-questions/pytorch/neural-networks-in-pytorch) |
| 权重和输入轴决定 Linear、卷积、RNN 的形状合同 | [每个输出用一行权重和一个偏置](index.html#module-linear-parameters) · [从输入坐标设计步长卷积的单侧补边](index.html#module-conv1d-stride-padding) · [用两个图像窗口核对 Conv2d 的核方向](index.html#module-conv2d-kernel-order) · [在分块前向之间传递循环层状态](index.html#module-rnn-chunks) | 已有 | [testlab 28](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [torchcode 3](https://github.com/duoan/TorchCode/blob/master/templates/03_linear.ipynb) · [stackoverflow 62166719](https://stackoverflow.com/questions/62166719/padding-same-conversion-to-pytorch-padding) · [stackoverflow 56652204](https://stackoverflow.com/questions/56652204/pytorch-convolution-in-channels-and-out-channels-meaning) |

### 数据与批次

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| Map Dataset 提供取样，DataLoader 决定顺序和批次；流式输入用迭代协议 | [在读取样本时计算输入特征](index.html#data-map-dataset) · [组批时在最前面增加样本维](index.html#data-batches) · [从数据流逐条读样本](index.html#data-iterable) | 已有 | [testlab 22](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 76](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 8](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 69778356](https://stackoverflow.com/questions/69778356/iterable-pytorch-dataset-with-multiple-workers) |
| 按样本拆分训练验证，保留子集的索引语义与随机源 | [用 Subset 保留指定的原始样本](index.html#data-subset) · [一次随机划分并检查两个子集](index.html#data-random-split) · [为训练和验证各自设置变换](index.html#data-split-transform) | 已有 | [stackoverflow 50544730](https://stackoverflow.com/questions/50544730/how-do-i-split-a-custom-dataset-into-training-and-test-datasets) |
| sampler、generator 与 shuffle 各有入口，权重按样本索引排列 | [隔离顺序加载器的随机流](index.html#data-ordered-loader-generator) · [让加载器与随机采样器各用自己的种子](index.html#data-loader-sampler-generator) · [按样本权重抽样，均衡已出现的类别](index.html#data-weighted-sampler) | 已有 | [lastround 28](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 60812032](https://stackoverflow.com/questions/60812032/using-weightedrandomsampler-in-pytorch) · [stackoverflow 74738608](https://stackoverflow.com/questions/74738608/the-relationship-between-dataloader-sampler-and-generator-in-pytorch) |
| collate 决定如何从样本形成一批；变长先补齐再构造有效长度 | [看清默认组批在列表里沿哪一层拼接](index.html#data-collate-collections) · [让 collate_fn 组装不等长读数](index.html#data-collate) · [压紧变长批次后按同样顺序打包标签](index.html#data-packed-label-order) · [在补齐变长批之前统一每条的类型](index.html#data-pad-sequence-first-dtype) | 已有，补明 padding_value 的标量合同 | [testlab 74](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 75](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 52818145](https://stackoverflow.com/questions/52818145/why-pytorch-dataloader-behaves-differently-on-numpy-array-and-list) · [stackoverflow 44643137](https://stackoverflow.com/questions/44643137/how-do-you-use-pytorch-packedsequence-in-code) |
| workers 独立读取和分片；加载失败时可切回主进程看原始异常 | [给每个读取进程分配不同样本](index.html#data-worker-shards) · [在工作进程内建立文件读取器](index.html#data-worker-file) | 补上诊断路径 | [testlab 72](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 29](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 71261347](https://stackoverflow.com/questions/71261347/runtimeerror-dataloader-worker-exited-unexpectedly) |

### 训练和诊断

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| 清空、前向、反传、更新分开，更新前可先检查具体梯度槽 | [让梯度回到 None](index.html#train-zero) · [先反传，再更新](index.html#train-order) · [让数据加载器驱动训练循环](index.html#train-loop) | 已有 | [testlab 13](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 6](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 53975717](https://stackoverflow.com/questions/53975717/pytorch-connection-between-loss-backward-and-optimizer-step) |
| 多小批累积时取实际归约分母；验证汇报与求导日志分开 | [按样本权重累积多个批次的梯度](index.html#train-accumulation) · [把验证批次汇总为样本平均损失](index.html#train-validation) | 已有，补明日志保留计算图 | [testlab 59](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 62](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 25](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 53331540](https://stackoverflow.com/questions/53331540/accumulating-gradients) |
| SGD、Adam 和 AdamW 各有状态和权重衰减语义 | [分别查看 Nesterov 的动量缓冲和更新方向](index.html#train-sgd-nesterov) · [用参数组控制 SGD 的权重衰减](index.html#train-weight-decay) · [查看 AdamW 在两次更新之间保存的状态](index.html#train-adamw) · [比较损失里的 L2 与 AdamW 的衰减](index.html#train-adamw-l2) | 已有，补明耦合衰减公式 | [testlab 69](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 70](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 64621585](https://stackoverflow.com/questions/64621585/pytorch-optimizer-adamw-and-adam-with-weight-decay) |
| 调度器步进相对于参数更新，参数组可有各自学习率 | [用 StepLR 每轮调整学习率](index.html#train-scheduler) · [直接修改当前参数组的学习率](index.html#train-group-lr) · [验证指标连续不改善时降低学习率](index.html#train-plateau) | 已有 | [tensortonic 11](https://www.tensortonic.com/guides/pytorch-interview-questions#q11) · [testlab 71](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 67461425](https://stackoverflow.com/questions/67461425/what-is-the-relation-between-a-learning-rate-scheduler-and-an-optimizer) |
| 先辨认非有限损失，再检查中间值与梯度；裁剪按值或整体范数 | [在反传前检查非有限损失](index.html#train-finite) · [在更新前裁剪梯度的总范数](index.html#train-clip) · [分别限制梯度范数和单个梯度值](index.html#train-clip-by-value) · [从反传诊断回到创建算子的前向位置](index.html#project-anomaly-forward-trace) | 已有 | [testlab 16](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [tensortonic 18](https://www.tensortonic.com/guides/pytorch-interview-questions#q18) · [stackoverflow 71503683](https://stackoverflow.com/questions/71503683/pytorch-loss-is-nan) |
| autocast 按算子选类型，混合精度和重算影响更新或保存路径 | [用 CPU autocast 改计算精度并保留参数类型](index.html#storage-cpu-autocast) · [在外层混精中保留一次单精度运算](index.html#storage-autocast-nested-disable) · [等两个优化器都用过本批倍率再推进](index.html#state-gradscaler-two-optimizers) · [让反传重算时沿用 Dropout 的随机状态](index.html#train-checkpoint-rng) | 已有 | [testlab 79](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 100](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 73449288](https://stackoverflow.com/questions/73449288/when-using-torch-autocast-how-do-i-force-individual-layers-to-float32) |

### 持久化与推理

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| 状态字典与整个实例的角色不同；先构造模块，再装入状态 | [查看状态字典里的键](index.html#state-keys) · [保存权重，在 CPU 上加载](index.html#state-save) · [把整模块归档转换为参数文件](index.html#state-module-archive) | 已有，补明版本字段序列化 | [testlab 35](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 77](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 42703500](https://stackoverflow.com/questions/42703500/how-do-i-save-a-trained-model-in-pytorch) |
| 快照需独立数据；保留最佳权重；档案内对象身份和共享存储可以同时保留 | [保留训练中表现最好的一份状态](index.html#state-snapshot) · [根据验证损失早停，恢复表现最好的权重](index.html#state-early-stop-best) · [保存小切片前核对底层存储](index.html#state-save-view) | 已有，补明对象身份 | [lastround 7](https://lastroundai.com/interview-questions/pytorch) · [testlab 88](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| strict=False 可处理缺键和多键；已有同名键的尺寸仍要兼容 | [检查加载时缺少和多出的键](index.html#state-strict) · [键名相同，形状仍需匹配](index.html#state-shape) | 已有 | [stackoverflow 67838192](https://stackoverflow.com/questions/67838192/size-mismatch-runtime-error-when-trying-to-load-a-pytorch-model) |
| weights_only 约束反序列化类型；map_location 决定恢复的存储设备 | [保存权重，在 CPU 上加载](index.html#state-save) · [在受限加载中临时允许一个可信旧类型](index.html#state-safe-globals-local) | 已有 | [testlab 77](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 53186736](https://stackoverflow.com/questions/53186736/runtimeerror-attempting-to-deserialize-object-on-cuda-device-2-but-torch-cuda-d) · [stackoverflow 79584485](https://stackoverflow.com/questions/79584485/unable-to-torch-load-due-to-pickling-safety-error) |
| 恢复模型、优化器、调度器、随机源状态有不同入口 | [从检查点恢复训练的下一轮](index.html#state-resume) · [恢复优化器前核对参数组顺序](index.html#state-adam-order) · [在受限检查点中保存独立随机源的进度](index.html#state-generator-progress) | 已有 | [testlab 78](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [testlab 49](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) |
| 先进入评估模式，再按读者需求禁用求导；剪枝零值不自动改变推理算子 | [切换评估模式，关闭梯度记录](index.html#state-inference) · [分别准备剪枝模型的推理权重与续训档](index.html#state-pruned-linear) | 补明稠密推理边界 | [testlab 37](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [stackoverflow 66952664](https://stackoverflow.com/questions/66952664/how-do-i-predict-using-a-pytorch-model) · [stackoverflow 62326683](https://stackoverflow.com/questions/62326683/prunning-model-doesnt-improve-inference-speed-or-reduce-model-size) |

### 项目实践与执行边界

| 需要能判断的规则 | 当前课节 | 核对结果 | 代表题 |
|---|---|---|---|
| 区分 torch.compile、torch.export 与已弃用的 TorchScript 的具体用途 | [用可执行的后端检查图捕获](index.html#project-compile) · [执行一次固定形状的导出模型](index.html#project-export-first) · [读旧 TorchScript 时验收示例没走到的分支](index.html#project-legacy-trace-branch) | 已有 | [tensortonic 19](https://www.tensortonic.com/guides/pytorch-interview-questions#q19) · [lastround 36](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 62626052](https://stackoverflow.com/questions/62626052/what-are-the-differences-between-torch-jit-trace-and-torch-jit-script-in-torchsc) |
| 区分首次捕获与热路径；先测量热点、输入形状与 CPU 线程 | [用 profiler 观察 CPU 前向运算](index.html#project-cpu-profiler) · [用输入形状拆分同名算子的统计](index.html#project-profiler-input-shapes) · [将需要支持的输入布局都纳入预热](index.html#project-compile-layout-warmup) · [测量时对齐部署的 CPU 线程数](index.html#project-benchmark-threads) | 已有 | [testlab 94](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 48](https://lastroundai.com/interview-questions/pytorch) · [stackoverflow 53736966](https://stackoverflow.com/questions/53736966/how-to-profiling-layer-by-layer-in-pytroch) |
| 检查输入输出的轴和类型；用容差核对张量值 | [让数值比较也检查形状契约](index.html#project-check-shape) · [按结果的含义选择检查精度](index.html#project-value-checks) · [把参数和子模块交给父模块管理](index.html#module-registration) | 已有 | [tensortonic 18](https://www.tensortonic.com/guides/pytorch-interview-questions#q18) · [stackoverflow 42480111](https://stackoverflow.com/questions/42480111/how-do-i-print-the-model-summary-in-pytorch) |
| 数值不变时缩小训练输入，定位是否发生实际参数更新 | [项目二 · 训练并用留出的样本验证](index.html#project-regression-train) · [在反传前检查非有限损失](index.html#train-finite) · [从反传诊断回到创建算子的前向位置](index.html#project-anomaly-forward-trace) | 补上固定小批的诊断方式 | [ztm 16](https://zerotomastery.io/blog/pytorch-interview-questions/#16-how-would-you-debug-a-pytorch-model-that-isnt-learning) · [stackoverflow 71503683](https://stackoverflow.com/questions/71503683/pytorch-loss-is-nan) |
| 随机种子和确定性配置是独立设置，还要复现当时随机流的位置 | [重放一次随机排列](index.html#project-reproducibility) · [在严格确定性模式下验收算子选择](index.html#project-deterministic-operators) · [让调试和增强使用两条可回放的随机流](index.html#project-generator-state) | 已有 | [testlab 49](https://testlabapp.com/interview-questions/machine-learning-data-science/pytorch) · [lastround 13](https://lastroundai.com/interview-questions/pytorch) |

## 继续扩量的收益

千题预审首批新增两节。Xavier 课先固定权重形状，再改 gain，核对采样范围和缩放比例。分段反传课传递同一个隐藏状态值，只改 detach 开关，观察第二段是否回到已释放的历史计算图。发现两个草稿与已有的旧式 .data 写入、dtype 转换课重复后，保留原课，在 dtype 转换节补上可直接使用的修正。已发独立题发现的精度、对象身份与状态恢复缺口随这批修订一并复验，原分数仍绑定发题前源。

在社区来源的后 200 条里，选取了 30 道能对照到上表规则的题，其中两道带来了这次修订计划里原先未列出的说明。一个是 DataLoader 工作进程报错后如何切回单进程找原始异常，一个是稠密 Linear 的权重变成零，何时仍不能据此判断推理变快。其他已核对的题大多复用前面已见的规则。所选题目用于发现可修订的问题，未用来估算总体覆盖率。[DataLoader 工作进程退出](https://stackoverflow.com/questions/71261347) · [剪枝与推理开销](https://stackoverflow.com/questions/62326683)

又将官方接口目录和公开题对照，补上 BCELoss 与融合入口的对照，及不依赖 fan 的显式正态初始化。从 12 个官方目录页抽出了 2,688 个公开限定名称。名称检查用于挑候选，具体条件仍按所在课节和运行证据核对。[PyTorch 2.15 API](https://docs.pytorch.org/docs/2.15/index.html)

后续根据全域独立题的真实失分决定是否继续扩源。如果某个核心领域反复失分，再找该领域缺少的来源、题型或版本变化，记录新规则数和修订位置。[运行与验证记录](VERIFICATION.md)
