# NumPy 独立出题审查历史

[历史题面与主会话解答](COVERAGE-QUESTIONS.md)

用户随后明确要求聚焦NumPy本身。后续按[SCOPE.md](SCOPE.md)判断题目有效性，统计推导与数学证明不作为主线要求；旧题和旧分数保持。

每轮由不继承主会话上下文的子 agent 独立出题并给出解析。主会话自行解题，按该轮出题前的快照核对。每题要求的核心规则均有课节依据才计 1 分。同一轮的补充从下一轮起生效。

前三轮用同一份 67 节的基线，分别抽查不同主题。第四轮在补充初次审查发现的缺口后重新出题。表中的链接跳到现行课件。

第四轮替换了三道重复考查的题，涉及浮点标量提升、批量矩阵乘法形状和批量求解时补末轴。以下记录十道有效题。

| 轮次 | 主题 | 得分 | 判分基线 SHA-256 前 12 位 |
|---|---|---:|---|
| 1 | 数组、形状、索引与广播 | 6/10 | `ff1eb35259af` |
| 2 | 数值、数据整理与读写 | 8/10 | `ff1eb35259af` |
| 3 | 随机、线代与内存 | 3/10 | `ff1eb35259af` |
| 4 | 跨主题复测 | 5/10 | `ee92ab65f50b` |

## 第 1 轮 · 数组、形状、索引与广播

1. **arange(2, 10, 3) 与 linspace(2, 10, 3) 的结果** · 1 分。步长产生 [2, 5, 8]。固定三点并含端点时得到 [2.0, 6.0, 10.0]。 [从起点按步长生成整数](index.html#arange) · [固定点数并包含端点](index.html#linspace)
2. **float32 数组分别加 0.5 和 np.float64(0.5)** · 1 分。数值相同，dtype 分别保持 float32 和提升到 float64。 [预测 NumPy 2 的运算类型](index.html#numpy2-promotion)
3. **7、[7]、[[7]] 创建的数组各有几个轴** · 0 分。依次为 ()、(1,)、(1, 1)，元素数都是 1。原课件缺零维数组。 [一个数也可以是零维数组](index.html#zero-dimensional-array)
4. **4×4 递增表 a[-2:, 3:0:-2] 怎样取** · 0 分。行 2、3 与列 3、1，得到 [[11, 9], [15, 13]]。原课件未解释负步长。 [用区间取一段](index.html#slicing)
5. **a[[0, 2], [1, 3]] 与交叉选择** · 0 分。先按位置配对得到 [1, 11]。使用 np.ix_ 或分两次索引得到 2×2。 [行列下标配对与交叉取值](index.html#index-pairs)
6. **二维表 a 用一维掩码与 a > 4 各得到什么** · 0 分。一维掩码匹配行轴。与 a 同形的掩码按行优先取值，结果是一维数组。 [布尔掩码怎样选行或选值](index.html#mask-axes)
7. **a[1:4] 和 a[[1, 2, 3]] 分别修改会怎样** · 1 分。基本切片写回原数组，整数列表索引的结果是副本。 [修改切片会影响原数组吗](index.html#view-copy) · [一次取多个指定位置](index.html#fancy-index)
8. **同一 2×3 数组 reshape(3, -1) 和 .T 的排列** · 1 分。形状同为 (3, 2)，reshape 依次排列元素，转置交换行列。 [相同的值换一种形状](index.html#reshape) · [交换行轴和列轴](index.html#transpose)
9. **两个长为 2 的向量 concatenate 和 stack(axis=1)** · 1 分。沿旧轴得到 (4,)，新增列轴得到 (2, 2)。 [沿已有轴连接数据](index.html#concatenate) · [用新轴保存批次](index.html#stack)
10. **(2, 1) 加 (3,)，摊成 (2,) 后是否仍可相加** · 1 分。原式广播到 (2, 3)。摊平后末轴 2 和 3 不兼容。 [两组数两两组合成表](index.html#broadcast-grid) · [先找出冲突的轴](index.html#broadcast-mismatch) · [摊平后是否仍共享内存](index.html#flatten-ravel)

## 第 2 轮 · 数值、数据整理与读写

1. **有条件除法中除数为零的位置会怎样** · 1 分。where 跳过运算和写入，该位置保持 out 中的 -1。 [只在指定位置做除法](index.html#ufunc-where)
2. **按行均值之后如何对齐原表相减** · 1 分。keepdims 保持 (2, 1)，可以逐行广播。原题直接使用 (2,) 会报错。 [保留聚合后的轴](index.html#keepdims)
3. **[-2.9, -0.9, 0.9, 2.9] 转 int16** · 1 分。在可表示范围内向零截断，得到 [-2, 0, 0, 2]。返回结果数组。 [转换类型并核对取值范围](index.html#astype-range)
4. **uint8 的 250 分别加 10、300、np.int16(300)** · 0 分。uint8 回绕到 4，Python 标量超范围抛 OverflowError，带精度标量提升到 int16 后得到 550。 [先区分标量超范围与计算回绕](index.html#integer-scalar-range)
5. **isclose(8, 10) 与 isclose(10, 8) 是否一样** · 1 分。rtol=0.2、atol=0 时依次 True、False。第二个参数决定相对容差。 [按容差比较浮点数](index.html#float-isclose)
6. **[1, NaN, inf, 3] 的 nanmean 与有限值均值** · 1 分。nanmean 得到 inf，isfinite 掩码后求均值得 2。 [筛选可用的有限读数](index.html#nan-finite-mask)
7. **用 argsort(stable=True) 排分数，再同步排姓名** · 1 分。下标映射保留关联数据，相同分数按原先后排列。 [用同一组索引重排姓名和分数](index.html#argsort-stable)
8. **unique 的 inverse 如何恢复 [b,a,b,c,a]** · 1 分。返回排序后的唯一值，并用 values[inverse] 逐位置还原。 [统计每种标签并恢复原顺序](index.html#unique)
9. **loadtxt 读取一行三列，如何保留行轴** · 0 分。默认 (3,)，ndmin=2 得 (1, 3)，可用两个下标。 [单行输入也保留行列轴](index.html#loadtxt-ndmin)
10. **从 .npz 按名字取出 int16 的 2×2 数组** · 1 分。按 scores 键取数组，保留形状与 dtype。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary)

## 第 3 轮 · 随机、线代与内存

1. **两个同种子的生成器各抽两批，哪些批次相同** · 1 分。同环境和相同调用顺序下，对应批次重现。每次继续推进状态。 [重现连续两次抽样](index.html#random-state)
2. **[10, 10, 20] 全部无放回抽取与单次命中概率** · 0 分。有两个 10。默认按位置等概率，单次命中值 10 的概率为 2/3。原课件缺默认概率。 [按行或按列无放回抽样](index.html#random-choice)
3. **按列 normal，loc=[10,20]，scale=[0,3]，size=(4,2)** · 0 分。第一列固定为 10，第二列分布方差为 9。原课件缺数组参数广播。 [为每列指定不同的正态分布](index.html#normal-broadcast)
4. **integers(-2, 2) 与 endpoint=True 的可取范围** · 0 分。默认排除 2，endpoint=True 包含 2。包含端点不会保证每批都抽到。 [用生成器模拟掷骰子](index.html#random-generator)
5. **(2,1,3,4) @ (5,4,6) 的结果形状** · 0 分。批次广播到 (2,5)，末两轴乘法得到 (3,6)，全一输入的每项为 4。 [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul)
6. **NumPy 2 里 (3,2,2) 的 A 如何解三组 (3,2) 的 b** · 0 分。b 补末轴到 (3,2,1)，solve 后去掉该单列轴。b 仅在恰好一维时按向量规则处理。 [批量求解时给每组一个列向量](index.html#batched-solve)
7. **方阵逐行除以 norm(axis=1)，省略 keepdims 有何影响** · 0 分。形状仍合法，但 (2,) 按列广播，不能得到正确的逐行归一化。 [逐行归一化时防止广播悄悄改了列](index.html#row-normalization)
8. **3×4 int32 数组转置后步长、连续性与写回** · 1 分。步长 (4, 16)，F 连续。b[1,2] 对应 a[2,1]。 [用 strides 和 flags 读出内存布局](index.html#array-strides) · [交换行轴和列轴](index.html#transpose)
9. **步长 2 的一维切片调用 ravel 和 reshape(-1)** · 0 分。ravel 必须给连续一维数组，本例复制。reshape(-1) 可保留步长，本例仍共享。 [非连续切片摊平时是否复制](index.html#reshape-strided)
10. **如何用预分配缓冲计算 a * a + 1** · 1 分。先 multiply(..., out=out)，再 add(..., out=out) 复用同一目标。 [用 out 复用结果数组](index.html#ufunc-out)

## 第 4 轮 · 跨主题复测

1. **(2,3,4) 沿末轴求和并保留轴，再与原数组相减** · 1 分。保留 (2,3,1)，广播回 (2,3,4)。最后一组为 [66,65,64,63]。 [保留聚合后的轴](index.html#keepdims) · [用 axis 选择合计方向](index.html#sum-axis)
2. **a[r,c] 与 a[r[:,None],c] 的区别** · 1 分。列表配对得到 [15,9]；新增单轴使每行与每列组合，得到 [[15,19],[5,9]]。 [行列下标配对与交叉取值](index.html#index-pairs) · [两组数两两组合成表](index.html#broadcast-grid)
3. **(2,2,3) 交换轴 1、2 后 reshape(2,6)** · 0 分。默认按交换后的 C 索引顺序展开。原课件在复测前缺指定两个轴的 swapaxes。 [只交换两个轴后再展开](index.html#swapaxes-reshape)
4. **int8 的 [120,120] 默认求和与显式 int8 求和** · 0 分。默认用平台整数得到 240，显式 int8 回绕成 -16。原课件无默认累加类型。 [用小整数存储时，求和在哪种类型中累计](index.html#sum-accumulator)
5. **genfromtxt 只取第二、三列，空白填 -1** · 0 分。用 usecols=(1,2) 后得到 [[-1,3],[5,6]]。原课件缺列选择。 [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols)
6. **(3,4) 的数组无放回抽两列** · 1 分。各行共用列号，形状 (3,2)。原表同列的相邻行差为 4，不放回取两个不同位置。 [按行或按列无放回抽样](index.html#random-choice)
7. **alias=g 后两次抽样能否由独立同种子生成器重现** · 1 分。alias 与 g 指向同一生成器，两次分别推进状态。独立 h 能重现这两批。 [重现连续两次抽样](index.html#random-state)
8. **integers 用三列不同的上下界生成 4×3** · 0 分。数组上下界与末轴匹配。首列范围 [5,6) 只含 5，其余列分别取 10–11 和 20–22。 [每列用不同的随机整数范围](index.html#integers-per-column)
9. **mmap_mode="r" 读入后 m[1] 能否修改** · 0 分。选中行共享映射的数据，并保留只读属性。写入抛 ValueError。 [读取大数组时怎样使用只读映射](index.html#mmap-readonly)
10. **np.multiply(a,10,out=a,where=a>0) 会怎样** · 1 分。返回同一个目标数组，仅改正值所在的位置。负值保留原值。 [用 out 复用结果数组](index.html#ufunc-out) · [只在指定位置做除法](index.html#ufunc-where)

<!-- NumPy 循环审查起点 -->

## 连续五轮满分复审

第 5 轮起追踪连续满分。每轮十道有效题。主会话按每轮冻结的课件判分。满分让连续计数加一，其他分数清零。补课从后续轮次生效。

| 轮次 | 主题 | 得分 | 连续满分 | 判分基线前 12 位 |
|---|---|---:|---:|---|
| 5 | 数组构造、索引与形状 | 6/10 | 0 | `190a8a27cd7b` |
| 6 | 逐元素计算、归约与数值边界 | 0/10 | 0 | `190a8a27cd7b` |
| 7 | 数据整理、文件与字段存储 | 4/10 | 0 | `190a8a27cd7b` |
| 8 | 随机采样与线性代数组合 | 6/10 | 0 | `190a8a27cd7b` |
| 9 | 布局、填充与数据校准 | 5/10 | 0 | `190a8a27cd7b` |
| 10 | 数组数据处理与常见统计 | 3/10 | 0 | `318987d294f8` |
| 11 | 跨主题实务与数值检验 | 7/10 | 0 | `318987d294f8` |
| 12 | 数组构造、赋值与存储 | 4/10 | 0 | `d4db68359053` |
| 13 | 归约边界、算术和数值稳定性 | 1/10 | 0 | `d4db68359053` |
| 14 | 记录整理与文件语义 | 4/10 | 0 | `d4db68359053` |
| 15 | 随机变量、统计性质与矩阵诊断 | 1/10 | 0 | `d4db68359053` |
| 16 | 综合数据处理的规则迁移 | 4/10 | 0 | `d4db68359053` |
| 17 | 数组索引、类型与存储边界 | 0/10 | 0 | `5530242df211` |
| 18 | 归约顺序、缓冲和数值行为 | 1/10 | 0 | `5530242df211` |
| 19 | 排列、按轴取值与文件读写 | 2/10 | 0 | `5530242df211` |
| 20 | 随机参数、生成器状态与线代接口 | 1/10 | 0 | `5530242df211` |
| 21 | 组合使用中的记录选择、分区和分解 | 6/10 | 0 | `5530242df211` |
| 22 | 索引、形状和数组存储的迁移 | 8/10 | 0 | `4e03776d7892` |
| 23 | ufunc 的计算类型、归约及掩码 | 0/10 | 0 | `4e03776d7892` |
| 24 | 记录组织、文件保存与统计汇总 | 2/10 | 0 | `4e03776d7892` |
| 25 | 随机批次与线性代数接口 | 3/10 | 0 | `4e03776d7892` |
| 26 | 跨操作场景与 NumPy 规则组合 | 10/10 | 1 | `4e03776d7892` |
| 27 | 批量读数、文件与线代的规则核对 | 5/10 | 0 | `322121b41955` |
| 28 | 记录整理、文件和矩阵接口 | 6/10 | 0 | `322121b41955` |
| 29 | 数据轴和数值工作流迁移 | 6/10 | 0 | `322121b41955` |
| 30 | 多维数据及跨阶段 NumPy 接口 | 8/10 | 0 | `322121b41955` |
| 31 | 设备读数、筛选与区间归约 | 7/10 | 0 | `15a7a3796218` |
| 32 | 表示边界、读写条件和对称求解 | 4/10 | 0 | `15a7a3796218` |
| 33 | 坐标、分组及批量线代的应用 | 9/10 | 0 | `15a7a3796218` |
| 34 | 构造、编码、表格和随机区间 | 9/10 | 0 | `15a7a3796218` |
| 35 | 计算与输入输出顺序 | 6/10 | 0 | `15a7a3796218` |
| 36 | 观测表的形状、校验与采样 | 7/10 | 0 | `bc177ea2b88e` |
| 37 | 参考位置、字段类型与矩阵分解 | 6/10 | 0 | `bc177ea2b88e` |
| 38 | 批处理中的前缀归约、坐标与记录 | 8/10 | 0 | `bc177ea2b88e` |
| 39 | 创建接口及定量表示边界 | 2/10 | 0 | `bc177ea2b88e` |
| 40 | 数组布局、输出类型及矩阵投影 | 6/10 | 0 | `bc177ea2b88e` |
| 41 | 设备小任务与输入边界 | 6/10 | 0 | `10d15f93ecc6` |
| 42 | 计算校验、字段宽度与按批生成 | 5/10 | 0 | `10d15f93ecc6` |
| 43 | 批处理索引、字段和多列模型 | 8/10 | 0 | `10d15f93ecc6` |
| 44 | 网格、文本计数和数值校验 | 3/10 | 0 | `10d15f93ecc6` |
| 45 | 轴对齐、格式精度与矩阵组合 | 6/10 | 0 | `10d15f93ecc6` |
| 46 | 观测表的字段、位置与前缀累积 | 5/10 | 0 | `dc2137734869` |
| 47 | 记录组织、数值稳健与多次查询 | 6/10 | 0 | `dc2137734869` |
| 48 | 采集、校准、匹配与小模型 | 6/10 | 0 | `dc2137734869` |
| 49 | 构造边界、校验和记录处理 | 6/10 | 0 | `dc2137734869` |
| 50 | 低维输入、沿轴取值与数值接口 | 2/10 | 0 | `dc2137734869` |
| 51 | 数组边界、状态别名与接口参数 | 2/10 | 0 | `9e75a119799f` |
| 52 | 单处变更的行为与参数校验 | 2/10 | 0 | `9e75a119799f` |
| 53 | 选择实现、输出约定与数值意义 | 2/10 | 0 | `9e75a119799f` |
| 54 | 边界输入、布局与读写可靠性 | 7/10 | 0 | `9e75a119799f` |
| 55 | 数组处理与可组合的 NumPy 规则 | 9/10 | 0 | `9e75a119799f` |
| 56 | 数组流程、采样与矩阵构造 | 3/10 | 0 | `a7eb96a25029` |
| 57 | 接口参数与运行诊断 | 0/10 | 0 | `a7eb96a25029` |
| 58 | 两种写法的数组与数值行为 | 0/10 | 0 | `a7eb96a25029` |
| 59 | 数据处理及公开接口选型 | 1/10 | 0 | `a7eb96a25029` |
| 60 | 数组规则的多步使用 | 2/10 | 0 | `a7eb96a25029` |
| 61 | 观测对齐、掩码与边界组合 | 10/10 | 1 | `f65416f5736e` |
| 62 | 多维批处理、有效窗口与数值汇总 | 8/10 | 0 | `f65416f5736e` |
| 63 | 质量检查及配套验证 | 10/10 | 1 | `f65416f5736e` |
| 64 | 按任务组合多个数组操作 | 9/10 | 0 | `f65416f5736e` |
| 65 | 可复用数组变换与归约 | 10/10 | 1 | `f65416f5736e` |
| 66 | 监测数组与采样反馈流程 | 10/10 | 2 | `e9d7526e2fb5` |
| 67 | 结构化记录、数据筛选与状态更新 | 10/10 | 3 | `e9d7526e2fb5` |
| 68 | 批次合并与可逆处理 | 10/10 | 4 | `e9d7526e2fb5` |
| 69 | 数组输入核验与多轴组合 | 10/10 | 5 | `e9d7526e2fb5` |
| 70 | 混合类型、索引映射与数值核验 | 10/10 | 6 | `e9d7526e2fb5` |

### 第 5 轮 · 数组构造、索引与形状

原题第 1、2、6、8、9 题已去重，以下为替换后的有效题。

1. **矩形 eye 与偏移对角线** · 0 分。形状 (2,4)，1 位于 (0,1)、(1,2)，其余为0。冻结课件只在批量求解里解释 eye(2)，没有矩形参数与 k 偏移规则。 [按行列尺寸生成对角线数组](index.html#eye-offset)
   当前补充：[按行列尺寸生成对角线数组](index.html#eye-offset)。原轮分数保持。
2. **布尔数组混入浮点值** · 0 分。纯布尔为 bool；混入0.5为float64，True/False转成1.0/0.0。冻结课件没有布尔到数值的转换和共同dtype推断规则。 [布尔值与数值共用一个 dtype](index.html#bool-numeric)
   当前补充：[布尔值与数值共用一个 dtype](index.html#bool-numeric)。原轮分数保持。
3. **轴0与末轴的销量求和** · 1 分。列合计 [3,9,15]，形状(3,)；各门店总量 [[15],[12]]，形状(2,1)。sum-axis解释归约方向，keepdims保留轴；旧batched-solve明确axis=-1是末轴。 [用 axis 选择合计方向](index.html#sum-axis) · [保留聚合后的轴](index.html#keepdims) · [批量求解时给每组一个列向量](index.html#batched-solve)
4. **先拓宽 dtype 再给像素加亮** · 1 分。uint8得到[20,4]；先转int16得到[20,260]。integer-overflow讲清先转换与事后转换的区别，integer-scalar-range讲清Python整数与uint8回绕。 [在整数运算前扩大范围](index.html#integer-overflow) · [先区分标量超范围与计算回绕](index.html#integer-scalar-range)
5. **负步长切片的写入位置** · 1 分。4:0:-2选索引4、2，b[1]写到a[2]。最终b=[50,99]，a=[10,20,99,40,50]。负步长选择与视图写入需要组合判断。 [用区间取一段](index.html#slicing) · [修改切片会影响原数组吗](index.html#view-copy)
6. **各轴负索引与越界** · 1 分。a[1,-2]=21，a[-3,1]=22，a[-4,0]越过三行范围，抛IndexError。index-first解释负索引和越界，two-axis-index解释两个轴的坐标。 [用位置取一个值](index.html#index-first) · [分别选择行与列](index.html#two-axis-index)
7. **首列条件选行与整表条件选值** · 1 分。行条件得到[[3,0],[5,4]]，形状(2,2)；元素条件得到[7,3,5,4]，形状(4,)。需要从首列生成行掩码，解释保留行为何含0。 [布尔掩码怎样选行或选值](index.html#mask-axes) · [分别选择行与列](index.html#two-axis-index)
8. **沿列 split 与 array_split** · 0 分。split要求5能被3整除，抛ValueError；array_split给2、2、1列，形状(2,2)、(2,2)、(2,1)。冻结课件没有拆分API及不等分规则。 [沿已有轴拆分成多个数组](index.html#split-batches)
   当前补充：[沿已有轴拆分成多个数组](index.html#split-batches)。原轮分数保持。
9. **按轴在二维表补固定边缘** · 0 分。上方1行、右侧2列，结果[[-1,-1,-1,-1],[1,2,-1,-1],[3,4,-1,-1]]。原1在(1,0)。冻结课件没有pad及每轴前后宽度。 [给数组边缘补上固定值](index.html#pad-constant)
   当前补充：[给数组边缘补上固定值](index.html#pad-constant)。原轮分数保持。
10. **给每行减一个一维基准** · 1 分。直接(2,3)-(2,)末轴不兼容。base[:,None]成为(2,1)，得到[[9,19,29],[38,48,58]]。任务要求自行构造修复形状。 [给每行加不同偏移](index.html#broadcast-rows) · [先找出冲突的轴](index.html#broadcast-mismatch)

### 第 6 轮 · 逐元素计算、归约与数值边界

原题第 1、4、7 题已去重，以下为替换后的有效题。

1. **沿时间轴差分并补首行** · 0 分。diff(axis=0,prepend=a[:1])得到[[0,0],[3,-1],[4,6]]；默认末轴得到[[10],[6],[8]]。冻结课件没有diff、默认轴及prepend规则。 [查看每天的累计值](index.html#cumsum-axis)
   当前补充：[沿指定轴计算相邻记录的变化](index.html#diff-axis)。原轮分数保持。
2. **floor 与浮点转整数** · 0 分。floor为float64[-2,1]，astype为int64[-1,1]。冻结课件解释向零截断，但未讲floor向负无穷取整且保留浮点类型。 [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[向下取整与转换为整数的方向不同](index.html#floor-truncate)。原轮分数保持。
3. **where 参数求值与受控除法** · 0 分。受控divide得到[4,-1,2]；原生NumPy中8/d在where调用前求值，errstate使其抛FloatingPointError。冻结课件缺少提前求值说明；浏览器WASM除零诊断有差异，不能套用原生异常结论。 [只在指定位置做除法](index.html#ufunc-where) · [用 where 查找位置和选择值](index.html#where) · [局部设置浮点异常处理](index.html#errstate)
   当前补充：[where 选择结果前会先算好参数](index.html#where-eager) · [局部设置浮点异常处理](index.html#errstate)。原轮分数保持。
4. **布尔 argmax 找首次命中** · 0 分。idx=[1,0,0]，any=[True,False,True]；第二行的0不是命中。冻结课件未讲True/False的大小关系、any以及全False时的判定。 [查询最大值的位置](index.html#argmax-axis)
   当前补充：[用 argmax 找命中位置时先确认存在命中](index.html#first-hit)。原轮分数保持。
5. **cumsum 显式累加类型** · 0 分。uint8累加为[250,4,7]，uint16为[250,260,263]。冻结课件只讲sum的dtype规则，未讲cumsum的dtype同时指定累加与输出类型。 [查看每天的累计值](index.html#cumsum-axis) · [用小整数存储时，求和在哪种类型中累计](index.html#sum-accumulator)
   当前补充：[累计值也需要足够宽的类型](index.html#cumsum-dtype)。原轮分数保持。
6. **普通加法与整型原地更新** · 0 分。新结果float64[1.5,2.5]；a+=0.5被默认写回转换规则拒绝，TypeError且a仍[1,2]。冻结课件未讲原地更新的固定输出dtype。 [预测 NumPy 2 的运算类型](index.html#numpy2-promotion)
   当前补充：[原地运算为何拒绝浮点写回整数数组](index.html#inplace-casting)。原轮分数保持。
7. **average 按轴配权重** · 0 分。axis0为[8,5]，axis1为[6.5,5.5]；全零权重抛ZeroDivisionError。冻结课件缺average、权重轴及总和约束。 [计算平均值和标准差](index.html#mean-std-ddof)
   当前补充：[沿一个轴给观测分配权重](index.html#weighted-average)。原轮分数保持。
8. **float32 大数加一的舍入** · 0 分。在2**24处float32相邻数间隔为2，中点加一舍入回原值，差为0；先转float64差为1。冻结课件无精度间隔与中点舍入规则。 [按容差比较浮点数](index.html#float-isclose) · [预测 NumPy 2 的运算类型](index.html#numpy2-promotion)
   当前补充：[数值变大后，加一可能被舍入掉](index.html#float32-spacing)。原轮分数保持。
9. **sum 与 nansum 的全缺失列** · 0 分。sum得到[nan,nan]；nansum得到[2,0]。冻结课件没有nansum把NaN按0处理的规则。 [筛选可用的有限读数](index.html#nan-finite-mask) · [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[NaN 求和与缺失值的计数需要分开](index.html#nansum-missing)。原轮分数保持。
10. **isclose 默认绝对容差** · 0 分。参考0时相对项为0；默认atol=1e-8使1e-9接近0，显式atol=0则False。冻结课件只明确自定义容差，没有默认数值。 [按容差比较浮点数](index.html#float-isclose)
   当前补充：[按容差比较浮点数](index.html#float-isclose)。原轮分数保持。

### 第 7 轮 · 数据整理、文件与字段存储

原题第 6 题已去重，以下为替换后的有效题。

1. **稳定降序同步排列姓名** · 1 分。对给定有符号scores取负后升序，结果He、Zhou、Lin、Wu；同分保持Lin在Wu前。需组合逐项取负与稳定索引重排，冻结课件已有相应规则。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [用一行运算校准读数](index.html#vector-arithmetic)
2. **掩码副本与直接掩码赋值** · 0 分。最终a=[2,-1,-1]，b=[0,0]。冻结课件未讲布尔索引读取的副本与左侧索引直接写回的区别。 [用布尔数组按条件筛选](index.html#mask-select) · [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[直接掩码赋值与修改筛选副本](index.html#mask-assignment)。原轮分数保持。
3. **nonzero 的坐标数组** · 0 分。i=[0,0,1]，j=[0,2,1]，配对后值[9,8,10]。冻结课件讲where(condition)的同类坐标规则，只在引用中列出nonzero，未解释该函数用法。 [用 where 查找位置和选择值](index.html#where) · [行列下标配对与交叉取值](index.html#index-pairs)
   当前补充：[用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates)。原轮分数保持。
4. **unique 的类别计数** · 1 分。u=[A,B,C]，n=[2,3,1]；B对应n[1]=3。冻结unique课解释排序后的唯一值和counts对应关系。 [统计每种标签并恢复原顺序](index.html#unique)
5. **用左右插入边界计算重复次数** · 1 分。left=1，right=3，相等项位于[1,3)，数量2。新判断是在两种已有边界上计算区间长度。 [查找有序数组的插入位置](index.html#searchsorted)
6. **nan_to_num 的负无穷默认替换** · 0 分。结果0、-1、9、float32最小有限值。冻结课件没有nan_to_num及默认neginf对应输入dtype的min。 [筛选可用的有限读数](index.html#nan-finite-mask)
   当前补充：[分别替换 NaN 与正负无穷](index.html#nan-to-num)。原轮分数保持。
7. **genfromtxt 单行缺失与 ndmin** · 0 分。得到[[7,-1,9]]、形状(1,3)；省略ndmin为(3,)。冻结课件只讲loadtxt的ndmin，未说明genfromtxt也支持该参数。 [读入缺失字段并保留位置](index.html#genfromtxt) · [单行输入也保留行列轴](index.html#loadtxt-ndmin)
   当前补充：[缺失值读取也可以保留单行轴](index.html#genfromtxt-single-row)。原轮分数保持。
8. **npz 自动命名与 npy 直接返回** · 1 分。keys=[arr_0,ids]，ids=[8,9]；npy加载直接返回ndarray[7]。冻结二进制课及quiz已明确位置参数命名、形状dtype与直接加载。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary)
9. **结构化字段读取得到视图** · 0 分。s形状(2,)，修改s[0]使rows变[(1,85),(2,95)]。冻结课件只说明按字段取值，没有字段共享存储与写入行为。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype)
   当前补充：[字段视图可以修改原记录](index.html#structured-field-view)。原轮分数保持。
10. **内存映射 c 与 r+ 写回** · 0 分。c修改映射为[9,4]，磁盘仍[2,4]；r+并flush后磁盘[9,4]。冻结课件只讲r只读，未讲写时复制、可写模式及flush。 [读取大数组时怎样使用只读映射](index.html#mmap-readonly)
   当前补充：[映射数据写入是否会保存到文件](index.html#mmap-modes)。原轮分数保持。

### 第 8 轮 · 随机采样与线性代数组合

原题第 1、3、4、9 题已去重，以下为替换后的有效题。

1. **同步随机排列特征与标签** · 0 分。生成一次permutation(len(y))，再共用索引X[order]、y[order]。冻结课件没有permutation及整数参数生成排列的规则。 [重现连续两次抽样](index.html#random-state) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
   当前补充：[用同一随机排列同步重排关联数组](index.html#shuffle-pairs)。原轮分数保持。
2. **无放回约束候选位置** · 1 分。两个A可以来自两个不同位置，抽4个超过3个位置抛ValueError。冻结choice已说明重复值与总体数量限制。 [按行或按列无放回抽样](index.html#random-choice)
3. **相对权重与抽奖期望** · 0 分。概率[0.4,0.6,0]，灰不出现；红色次数期望20，有限样本不保证20。冻结课件只讲省略p的等概率，缺p归一化及频数期望。 [按行或按列无放回抽样](index.html#random-choice)
   当前补充：[设置候选位置的抽样概率](index.html#weighted-choice)。原轮分数保持。
4. **二项分布模拟点击次数** · 0 分。binomial(n=8,p=.25,size=100)返回100个0到8的计数。冻结课件没有二项分布和n/p含义。 [生成均匀样本和正态样本](index.html#random-distributions)
   当前补充：[用二项分布模拟多次独立试验的成功次数](index.html#binomial-count)。原轮分数保持。
5. **正态方差与各列样本均值** · 1 分。用normal(loc=0,scale=2,size=(30,4))，mean(axis=0)留下4个均值。分布方差4，样本均值可偏离0。冻结正态和轴归约规则支持组合。 [为每列指定不同的正态分布](index.html#normal-broadcast) · [生成均匀样本和正态样本](index.html#random-distributions) · [用 axis 选择合计方向](index.html#sum-axis)
6. **加权总分与逐元素乘法** · 1 分。A@w=[12,34]；A*w=[[10,2],[30,4]]。矩阵与向量内积会累加，逐元素乘法只广播权重。 [预测矩阵与向量相乘的形状](index.html#matmul-shapes) · [区分逐元素乘法和矩阵乘法](index.html#multiply-matmul)
7. **批次矩阵输出对应输入** · 1 分。C形状(2,5,3,6)，C[1,4]=A[1,0]@B[0,4]。新判断是广播批次坐标如何映射回输入。 [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [两组数两两组合成表](index.html#broadcast-grid)
8. **归一化保留零行** · 1 分。范数[5,0,13]保留(3,1)。主答用np.zeros(x.shape,dtype=float)准备输出，再divide(...,where=d!=0)，得到[[.6,.8],[0,0],[-5/13,12/13]]。原课件已讲零范数策略和受控除法。 [逐行归一化时防止广播悄悄改了列](index.html#row-normalization) · [只在指定位置做除法](index.html#ufunc-where) · [先按形状准备初值](index.html#filled-arrays)
9. **转置方程求右乘未知矩阵** · 0 分。X=solve(A.T,B.T).T，结果[[2,5],[1,4],[3,0]]。冻结课件缺矩阵乘积转置交换因子次序、solve多个右端矩阵。 [解方程并验算残差](index.html#linear-solve) · [交换行轴和列轴](index.html#transpose)
   当前补充：[把右乘方程转为 solve 的左乘形式](index.html#right-solve) · [用一组系数矩阵解多个右端](index.html#solve-multiple-rhs)。原轮分数保持。
10. **常数拟合与残差平方和** · 1 分。全1列的最小二乘解c=3，残差[2,1,-3]，平方和14。冻结课件已讲最小二乘目标与全1列残差和为0，结合mean可推导常数。 [用最小二乘拟合直线](index.html#least-squares) · [计算平均值和标准差](index.html#mean-std-ddof)

### 第 9 轮 · 布局、填充与数据校准

原题第 1、2、7 题已去重，以下为替换后的有效题。

1. **门槛分档与插入边界** · 1 分。left=[1,0,0,1,2]，right=[2,0,1,1,2]，right将等于门槛的值分到新档。新增判断是插入位置与明确分档区间的对应。 [查找有序数组的插入位置](index.html#searchsorted)
2. **用边缘值填充图块** · 0 分。顶部1行右侧1列，得到[[1,2,3,3],[1,2,3,3],[4,5,6,6]]。冻结课件没有pad宽度及edge模式。 [分别选择行与列](index.html#two-axis-index)
   当前补充：[用边缘值补齐图块](index.html#pad-edge)。原轮分数保持。
3. **反向转置视图转为 C 连续** · 0 分。t.strides=(2,6)，b=(2,-6)，c=(4,2)；c=[[3,0],[4,1],[5,2]]并复制。冻结课件没有ascontiguousarray，也未明确负步长的字节步长。 [用 strides 和 flags 读出内存布局](index.html#array-strides)
   当前补充：[需要 C 连续时判断是否会复制](index.html#contiguous-copy) · [用 strides 和 flags 读出内存布局](index.html#array-strides)。原轮分数保持。
4. **广播视图复用已修改源值** · 1 分。源第2项改90，v两行均[10,90,30]，步长(0,4)；写只读v抛ValueError。冻结广播存储课已讲只读和共享。 [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [修改切片会影响原数组吗](index.html#view-copy)
5. **empty 分块写入后才能读** · 0 分。两次块赋值覆盖所有位置后[[1,10],[2,20],[3,30]]。第二次前末行无可依赖的值。冻结课件讲empty未初始化，但未讲二维切片赋值如何匹配目标块。 [先按形状准备初值](index.html#filled-arrays) · [分别选择行与列](index.html#two-axis-index)
   当前补充：[未初始化缓冲区先分块写完再读取](index.html#empty-block-fill)。原轮分数保持。
6. **筛出值与 where 保留形状** · 1 分。索引结果[-3,-1,-2]形状(3,)；where得到[[0,2,11],[0,0,8]]形状(2,3)。where返回新结果，题面中的“原位”不表示写回x。 [布尔掩码怎样选行或选值](index.html#mask-axes) · [用 where 查找位置和选择值](index.html#where)
7. **无符号 diff 与先拓宽** · 0 分。uint8为[11,10,241]；先转int16为[-245,10,-15]。冻结课件无diff默认轴、结果长度和类型规则。 [在整数运算前扩大范围](index.html#integer-overflow)
   当前补充：[无符号读数的差值为何变成正数](index.html#diff-dtype)。原轮分数保持。
8. **首列基准和列系数组合校准** · 1 分。[:,:1]保留(2,1)，相减后按列缩放得到[[0,8,8],[0,8,12]]；[:,0]降为(2,)导致末轴冲突。 [分别选择行与列](index.html#two-axis-index) · [给每行加不同偏移](index.html#broadcast-rows) · [给每列加不同偏移](index.html#broadcast-columns)
9. **count_nonzero 与全缺失列均值** · 0 分。计数[2,0,1]，nanmean为[3,nan,8]并在全缺失列警告。冻结课件已讲nanmean边界，但没有count_nonzero沿轴计数。 [筛选可用的有限读数](index.html#nan-finite-mask) · [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[沿轴统计满足条件的位置](index.html#count-nonzero) · [筛选可用的有限读数](index.html#nan-finite-mask)。原轮分数保持。
10. **重复索引写回与逐次累加** · 1 分。普通高级索引+=得到[1,0,1]，add.at得到[2,0,1]。冻结课件明确临时数组写回与重复下标逐次更新。 [按重复下标累加每一笔](index.html#add-at)

### 第 10 轮 · 数组数据处理与常见统计

原题第 2、3、4、5、6、8、10 题已去重，以下为替换后的有效题。

1. **构造类型与元素赋值截断** · 0 分。a仍是整数[1,2,3]，混入3.5的b为浮点[1,2,3.5]。需要保存1.8应先建浮点数组。98节快照未讲普通元素赋值允许截断且不升级dtype。 [混合整数和小数时怎样得到统一 dtype](index.html#dtype-inference) · [预测 NumPy 2 的运算类型](index.html#numpy2-promotion)
   当前补充：[元素赋值按已有 dtype 转换](index.html#assignment-casting)。原轮分数保持。
2. **只读数值列并保留单行轴** · 0 分。loadtxt用usecols=(1,2)、ndmin=2得到[[1.7,65]]、形状(1,2)。98节快照讲ndmin但未讲loadtxt的usecols可避开未选中文字列。 [读取带表头的数值文本](index.html#loadtxt) · [单行输入也保留行列轴](index.html#loadtxt-ndmin) · [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols)
   当前补充：[只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols) · [单行输入也保留行列轴](index.html#loadtxt-ndmin)。原轮分数保持。
3. **忽略NaN与填零后的均值** · 0 分。普通mean为nan；nanmean为15；nan_to_num填0后mean为10。98节快照没有nan_to_num转换，虽然已讲有效观测分母。 [筛选可用的有限读数](index.html#nan-finite-mask)
   当前补充：[分别替换 NaN 与正负无穷](index.html#nan-to-num) · [筛选可用的有限读数](index.html#nan-finite-mask)。原轮分数保持。
4. **按设备检查任一或始终异常** · 1 分。沿日期axis0，any为[True,True,True]，all为[False,True,False]。98节快照已有any/all与指定轴；多元素数组无法作单一真假判断在mask-combine解释。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [组合两个筛选条件](index.html#mask-combine)
5. **找出全部最大值坐标** · 0 分。最大值9，argwhere返回[[0,1],[1,0],[1,2]]；全局argmax为1，只取首个。98节快照没有argwhere与未指定axis的全局索引规则。 [查询最大值的位置](index.html#argmax-axis) · [用 where 查找位置和选择值](index.html#where)
   当前补充：[找出所有并列最大值的坐标](index.html#max-coordinates)。原轮分数保持。
6. **前缀累计和计算移动平均** · 0 分。prefix为[0,2,6,12,20,30]，长度3窗口总和[12,18,24]，均值[4,6,8]。98节快照虽讲cumsum，未解释前缀和相减的区间和规则及完整窗口数量。 [查看每天的累计值](index.html#cumsum-axis) · [沿已有轴连接数据](index.html#concatenate)
   当前补充：[组合应用 · 用累计和计算窗口均值](index.html#moving-average)。原轮分数保持。
7. **有限且非负的筛选** · 1 分。isfinite(x)&(x>=0)取出[0,2]。98节快照明确有限值排除NaN/inf及数组布尔组合。 [筛选可用的有限读数](index.html#nan-finite-mask) · [组合两个筛选条件](index.html#mask-combine)
8. **直方图边界与范围外值** · 0 分。两箱分别[0,2)、[2,4]，counts=[2,3]，-1和5忽略。98节快照没有histogram、末箱右闭与范围外忽略规则。 [按非负整数分组做计数或求和](index.html#bincount-groups)
   当前补充：[直方图的末箱包含右端点](index.html#histogram-counts)。原轮分数保持。
9. **unique 编号后按类别求均值** · 1 分。keys=[1,2]，inverse=[1,0,1,0]，totals=[60,40]，counts=[2,2]，means=[30,20]。98节快照已讲inverse恢复、加权bincount与类别对应关系，可组合求均值。 [统计每种标签并恢复原顺序](index.html#unique) · [按非负整数分组做计数或求和](index.html#bincount-groups)
10. **线性分位数与范围截断** · 0 分。位置(4-1)*q分别.75、2.25，分位数7.5、40，clip后[7.5,10,20,40]。98节快照未讲quantile插值与clip保持记录数量。 [计算平均值和标准差](index.html#mean-std-ddof)
   当前补充：[分位数可以位于两个观测值之间](index.html#quantile-linear) · [范围截断与删除越界记录不同](index.html#clip-filter)。原轮分数保持。

### 第 11 轮 · 跨主题实务与数值检验

原题第 7 题已去重，以下为替换后的有效题。

1. **CSV 缺失字段读取** · 1 分。loadtxt跳过表头后仍不能转换空白；genfromtxt显式filling_values=np.nan得到[[1,2],[3,nan]]。原快照已讲缺失字段。 [读取带表头的数值文本](index.html#loadtxt) · [读入缺失字段并保留位置](index.html#genfromtxt)
2. **文本不保留dtype与单列形状** · 0 分。默认loadtxt返回float64、(2,)；npy保留int16和(2,1)。原快照未明确loadtxt默认类型及单列压缩规则。 [读取带表头的数值文本](index.html#loadtxt) · [单行输入也保留行列轴](index.html#loadtxt-ndmin) · [在内存中读写 .npy 和 .npz](index.html#numpy-binary)
   当前补充：[读取带表头的数值文本](index.html#loadtxt) · [单行输入也保留行列轴](index.html#loadtxt-ndmin)。原轮分数保持。
3. **每组独立无放回抽样** · 0 分。二维size一次要求12个不同位置，超过6。各组须分别调用并stack。原快照没有多维size的全局样本数约束。 [按行或按列无放回抽样](index.html#random-choice) · [用新轴保存批次](index.html#stack)
   当前补充：[每组无放回抽样需要独立调用](index.html#choice-batches)。原轮分数保持。
4. **圆面积均匀采样** · 0 分。R=sqrt(U)，半径<=.5的理论概率为.25；均匀半径为.5。原快照没有面积概率关系。 [生成均匀样本和正态样本](index.html#random-distributions)
   当前关联接口：[生成均匀样本和正态样本](index.html#random-distributions)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
5. **残差计算的意外广播** · 1 分。x=[2,3]，A@x为(2,)，减(2,1)的b广播成(2,2)。应改b[:,0]使形状一致。原快照的solve、索引与方阵误广播可支持组合。 [解方程并验算残差](index.html#linear-solve) · [分别选择行与列](index.html#two-axis-index) · [逐行归一化时防止广播悄悄改了列](index.html#row-normalization)
6. **直线拟合用最小二乘** · 1 分。设计矩阵(3,2)不满足solve方阵要求；lstsq系数[7/6,1/2]，不保证残差逐项为零。原快照已完整解释。 [用最小二乘拟合直线](index.html#least-squares) · [解方程并验算残差](index.html#linear-solve)
7. **中间平方溢出与归约dtype** · 1 分。int16平方为[-25536,24464]，int64归约仍得-1072。先astype(int64)再平方得到130000。原快照已讲先转换与累加dtype，组合判断中间表达式。 [在整数运算前扩大范围](index.html#integer-overflow) · [用小整数存储时，求和在哪种类型中累计](index.html#sum-accumulator)
8. **链式高级索引修改副本** · 1 分。a[[0,2]][:]=-1不改原a；a[[0,2]]=-1直接写回。原快照mask-assignment讲读取与左侧直接赋值，fancy-index讲整数索引副本。 [直接掩码赋值与修改筛选副本](index.html#mask-assignment) · [一次取多个指定位置](index.html#fancy-index)
9. **转置共享与按C顺序展平复制** · 1 分。a/t共享，t/flat不共享；ascontiguousarray得到C连续副本。原快照已有布局、ravel及连续转换。 [用 strides 和 flags 读出内存布局](index.html#array-strides) · [摊平后是否仍共享内存](index.html#flatten-ravel) · [需要 C 连续时判断是否会复制](index.html#contiguous-copy) · [按行或按列遍历后摊平](index.html#layout-orders)
10. **有限值行均值及空行策略** · 1 分。计数[2,0]，总和[4,0]；初始化nan并用where=count>0的divide得到[2,nan]。原快照的isfinite、受控除法与阶段练习支持行方向迁移。 [筛选可用的有限读数](index.html#nan-finite-mask) · [只在指定位置做除法](index.html#ufunc-where) · [练习三 · 统计每列的有效读数](index.html#practice-quality)

### 第 12 轮 · 数组构造、赋值与存储

原题第 1、4、8、9 题已去重，以下为替换后的有效题。

1. **不规则列表与 object 引用** · 0 分。默认array报ValueError；object结果(2,)存列表引用，原列表append后b[0]=[1,2,9]。126节未讲ragged输入和object引用不是深复制。 [形状、维数和元素数](index.html#shape) · [数组中的元素是什么类型](index.html#array-dtype)
   当前补充：[多维数组为什么要求各行一样长](index.html#ragged-array) · [object 数组保存的是 Python 对象引用](index.html#object-reference)。原轮分数保持。
2. **禁止复制与列表转数组** · 1 分。array(list,copy=False)报ValueError；asarray允许必要复制得到(3,)整型数组。原课件明确NumPy2的copy=False必须避免复制，否则报错。 [把输入作为数组使用](index.html#asarray-reuse) · [第一个 NumPy 数组](index.html#array-first)
3. **视图写入后变量重新绑定** · 1 分。a=[0,10,2,3,4,5]；b加100后新建数组，最终b=[110,200]。基本切片共享与普通运算新建/重新绑定规则已讲，可组合判断两阶段写入。 [修改切片会影响原数组吗](index.html#view-copy) · [用一行运算校准读数](index.html#vector-arithmetic) · [普通广播能扩张结果，原地赋值要能写回](index.html#inplace-broadcast)
4. **普通赋值广播的目标限制** · 0 分。(2,1)赋值扩为[[1,1,1],[2,2,2]]；(2,)不匹配末轴而报ValueError，内容保持。126节只讲同形块赋值与ufunc写回，未讲普通赋值也广播且不调整目标形状。 [未初始化缓冲区先分块写完再读取](index.html#empty-block-fill) · [普通广播能扩张结果，原地赋值要能写回](index.html#inplace-broadcast)
   当前补充：[赋值也可以广播，但不能扩张目标形状](index.html#assign-broadcast)。原轮分数保持。
5. **预计算掩码不会随源数组更新** · 0 分。a=[1,2,-1,-1]；b=[30,40]；mask仍[False,False,True,True]。原课件讲副本和直接赋值，未明确掩码是已求值数据、不会自动重算。 [直接掩码赋值与修改筛选副本](index.html#mask-assignment) · [用布尔数组按条件筛选](index.html#mask-select)
   当前补充：[存好的条件数组不会自动重新计算](index.html#mask-snapshot)。原轮分数保持。
6. **NumPy 标量与零维数组** · 0 分。x是np.int64标量5、shape=()，y为(2,)[2,5]，z为(2,1)[[2],[5]]。原课件讲整数索引降维，未区分NumPy标量、Pythonint和零维ndarray。 [用位置取一个值](index.html#index-first) · [分别选择行与列](index.html#two-axis-index) · [一个数也可以是零维数组](index.html#zero-dimensional-array)
   当前补充：[取出一个数时，NumPy 标量是什么](index.html#numpy-scalar)。原轮分数保持。
7. **reshape 共享与推断轴个数** · 0 分。b=(2,3)共享，写入后a=[0,1,2,99,4,5]；4与6不整除及两个-1都ValueError。原课件未明确最多一个-1的限制，整题不计分。 [相同的值换一种形状](index.html#reshape) · [非连续切片摊平时是否复制](index.html#reshape-strided)
   当前补充：[相同的值换一种形状](index.html#reshape)。原轮分数保持。
8. **视图逻辑字节数不是底层存储总量** · 1 分。b=(3,2)，size6、itemsize2、nbytes12，非C连续；a仍保留24字节，不能用b.nbytes推断底层大小。原课件定义逻辑字节数，并讲视图和步长。 [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [用 strides 和 flags 读出内存布局](index.html#array-strides) · [修改切片会影响原数组吗](index.html#view-copy)
9. **reshape 的 F 读取与填入顺序** · 0 分。C=[[1,2],[3,4],[5,6]]；F=[[1,5],[4,3],[2,6]]，不等于转置。原课件只解释reshape默认C和ravel的F，未说明reshape的order同时控制读取和填入。 [相同的值换一种形状](index.html#reshape) · [按行或按列遍历后摊平](index.html#layout-orders)
   当前补充：[reshape 按同一种索引顺序读取和填入](index.html#reshape-orders)。原轮分数保持。
10. **链式索引的中间对象** · 1 分。高级索引先得到副本，第一条不写回；基本切片先得视图，之后直接高级索引赋值写回，a=[8,2,3,4]。原课件规则支持逐步判断。 [直接掩码赋值与修改筛选副本](index.html#mask-assignment) · [修改切片会影响原数组吗](index.html#view-copy) · [一次取多个指定位置](index.html#fancy-index)

### 第 13 轮 · 归约边界、算术和数值稳定性

原题第 1、2、3、4、5、7、8、9、10 题已去重，以下为替换后的有效题。

1. **ufunc 重叠输入输出的等价保证** · 0 分。add结果a=[1,3,5,7]，不会逐项读新写入值；Python循环才为[1,3,6,10]。原课件只说重叠可能需要临时缓冲，没有说明保证与无重叠结果等价。 [用 out 复用结果数组](index.html#ufunc-out)
   当前补充：[重叠输入输出仍按等价逐项结果计算](index.html#ufunc-overlap)。原轮分数保持。
2. **空轴最小值与空输出** · 0 分。shape(2,0)沿axis1求min报ValueError；axis0没有输出位置，得到(0,)空数组。原课件没有min的无单位元边界及输出位置判断。 [先按形状准备初值](index.html#filled-arrays) · [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[没有元素的最小值与没有输出位置不同](index.html#min-empty)。原轮分数保持。
3. **var 的默认分母与 ddof** · 0 分。np.var([1,3])=1；ddof1为2。原课件讲std的数学公式，但未讲var函数和它的默认ddof。 [计算平均值和标准差](index.html#mean-std-ddof)
   当前补充：[直接计算方差并核对分母](index.html#variance)。原轮分数保持。
4. **负数整除和余数符号** · 0 分。q=[-3,2]，r=[2,1]，q*3+r=a。原课件没有数组//向下取整及非零余数与除数同号的规则。 [向下取整与转换为整数的方向不同](index.html#floor-truncate)
   当前补充：[负数整除与余数的方向](index.html#floor-modulo)。原轮分数保持。
5. **round 中点舍入保持浮点dtype** · 0 分。float64结果[-2,-2,2,2]，中点取偶数。原课件讲浮点运算的中点舍入，未说明np.round的取整与输出dtype。 [数值变大后，加一可能被舍入掉](index.html#float32-spacing)
   当前补充：[取最近整数时，中点取偶数](index.html#round-ties)。原轮分数保持。
6. **整数 mean 默认 float64** · 0 分。int16输入mean返回np.float64，值7/3。原课件未明确整数平均的默认计算与结果类型。 [计算平均值和标准差](index.html#mean-std-ddof)
   当前补充：[整数输入的平均值默认用什么类型](index.html#mean-dtype)。原轮分数保持。
7. **cumsum 默认展平与指定轴** · 1 分。默认(4,)[1,3,6,10]；axis1为(2,2)[[1,3],[3,7]]。原课件明确axis=None先按行展开，指定轴保留每个累计位置。 [查看每天的累计值](index.html#cumsum-axis)
8. **NaN 大小比较与逻辑取反** · 0 分。a>=0为[True,False,False]；~(a<0)为[True,True,False]。原课件只讲NaN相等比较，未说明大小比较均False及条件不能按实数逻辑互换。 [筛选可用的有限读数](index.html#nan-finite-mask) · [组合两个筛选条件](index.html#mask-combine)
   当前补充：[有 NaN 时不能按实数逻辑交换条件](index.html#nan-comparisons)。原轮分数保持。
9. **实数平方根不自动提升复数** · 0 分。实数sqrt为[nan,0,2]、原生默认RuntimeWarning；复数输入为[1j,0j,2+0j]。原课件未讲complex类型及该域规则。 [用不同范数度量向量](index.html#vector-norm) · [局部设置浮点异常处理](index.html#errstate)
   当前补充：[负数平方根需要显式选择复数类型](index.html#complex-sqrt)。原轮分数保持。
10. **指数归一化先减最大值** · 0 分。原生直接exp得到inf再除为nan；平移后约[.268941,.731059]。原课件没有exp与稳定指数归一化的等价变换。 [避免中间平方溢出](index.html#stable-hypot)
   当前补充：[指数归一化先减去最大值](index.html#stable-exponential)。原轮分数保持。

### 第 14 轮 · 记录整理与文件语义

原题第 1、3、4、5、7、8、9 题已去重，以下为替换后的有效题。

1. **rint 后转换与直接截断** · 0 分。astype为[1,2,-1,-2]，rint后astype为[2,2,-2,-2]。原课件未讲rint的最近整数和中点取偶数规则。 [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[取最近整数时，中点取偶数](index.html#round-ties)。原轮分数保持。
2. **稳定重排后同步筛选** · 1 分。最终姓名[乙,甲,丙]、分数[95,80,80]。原课件的稳定排序和共同索引、布尔筛选可支持新组合，保持关联列。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [用布尔数组按条件筛选](index.html#mask-select)
3. **空筛选的 sum 与 min** · 0 分。selected=(0,)，sum0；min ValueError，业务返回None需先查size。原课件未明确空sum单位元与min需要非空范围的区别。 [练习一 · 筛出达标读数](index.html#practice-threshold) · [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[没有元素的最小值与没有输出位置不同](index.html#min-empty)。原轮分数保持。
4. **用 any 与 all 选择整行** · 1 分。any选[[0,3,0],[1,0,2],[2,4,1]]，all只选[[2,4,1]]。原课件包含按轴布尔归约和行掩码选择，可推断整行条件。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [布尔掩码怎样选行或选值](index.html#mask-axes)
5. **缺失填零前保存标记** · 0 分。a=[[101,0],[102,nan],[103,5]]，missing=[False,True,False]；填零后两种零不可区分。原课件未明确此调用未传filling_values时浮点缺失默认NaN。 [读入缺失字段并保留位置](index.html#genfromtxt) · [分别替换 NaN 与正负无穷](index.html#nan-to-num) · [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols)
   当前补充：[读入缺失字段并保留位置](index.html#genfromtxt) · [分别替换 NaN 与正负无穷](index.html#nan-to-num) · [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols)。原轮分数保持。
6. **整行 unique 与首次顺序** · 0 分。u=[[1,8],[2,7],[2,9]]，first=[1,3,0]，按first排序恢复[[2,9],[1,8],[2,7]]。原课件没有return_index和axis0按整行判重排序。 [统计每种标签并恢复原顺序](index.html#unique)
   当前补充：[按完整记录去重并恢复首次出现顺序](index.html#unique-rows)。原轮分数保持。
7. **bincount 保留无记录类别** · 1 分。count=[2,1,2,0]，total=[12,4,18,0]。minlength至少4而非截断，原课件说明最少长度、空组为0与权重按位置累计。 [按非负整数分组做计数或求和](index.html#bincount-groups)
8. **loadtxt 跳过非选文字列** · 0 分。usecols=(2,0)得到[[3,101],[5,102]]；不选列时文字转换报ValueError。原课件只在genfromtxt讲usecols，未明确loadtxt的该行为。 [读取带表头的数值文本](index.html#loadtxt) · [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols)
   当前补充：[只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols)。原轮分数保持。
9. **npz 不具有统一的 shape** · 0 分。具名两数组形状都是(2,)，各自为U1和int16；data.shape报AttributeError，savez不校验关联长度。原课件只讲归档按键读取，未明确这些对象与关联约束。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary)
   当前补充：[在内存中读写 .npy 和 .npz](index.html#numpy-binary)。原轮分数保持。
10. **保存视图不保留原内存关系** · 1 分。加载b=(3,2)、int16，修改后[[99,2],[4,6],[8,10]]，原a不变。原课件说明npy保存值、形状与dtype，再加载得到独立数据，结合视图规则可判断。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [修改切片会影响原数组吗](index.html#view-copy)

### 第 15 轮 · 随机变量、统计性质与矩阵诊断

原题第 3、4、5 题已去重，以下为替换后的有效题。

1. **复现不等于独立实验** · 0 分。同种子同调用数组完全相同，不能代表独立重复实验。原课件讲复现与状态，但未解释实验独立性的概率含义。 [重现连续两次抽样](index.html#random-state)
   当前关联接口：[重现连续两次抽样](index.html#random-state)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
2. **相关正态变量的理论矩** · 0 分。y均值0、方差.8²+.6²=1，与x相关系数.8。原课件未讲标准正态线性组合、协方差与相关系数。 [为每列指定不同的正态分布](index.html#normal-broadcast)
   当前关联接口：[生成均匀样本和正态样本](index.html#random-distributions) · [corrcoef返回相关矩阵](index.html#correlation-coefficient)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
3. **多项分类计数的关联** · 0 分。counts=(1000,3)，各行和10，均值[2,3,5]；两类协方差-10*.2*.3=-.6，不独立。原课件没有multinomial及固定总数计数模型。 [用二项分布模拟多次独立试验的成功次数](index.html#binomial-count)
   当前关联接口：[生成分类计数数组](index.html#multinomial-counts)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
4. **裁剪不同于截断分布** · 0 分。clip在±1积累端点质量，P(y=1)=P(Z>=1)约.1587；条件截断重新归一化区间内概率。原课件未讲clip与截断分布。 [生成均匀样本和正态样本](index.html#random-distributions)
   当前关联接口：[范围截断与删除越界记录不同](index.html#clip-filter)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
5. **协方差与 Cholesky 正定要求** · 0 分。cov=[[1,2],[2,4]]秩1；原生Cholesky抛LinAlgError，半正定不能满足正定条件。原课件没有cov的变量轴、正定与Cholesky规则。 [解方程并验算残差](index.html#linear-solve)
   当前关联接口：[cov的变量轴与返回矩阵](index.html#covariance-columns) · [Cholesky接口的输入与返回值](index.html#cholesky-api)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
6. **二项比例的方差与离散性** · 0 分。比例均值.3，方差.3*.7/20=.0105，只取有限个值，不是严格正态。原课件只讲二项计数范围与均值，不讲方差及比例分布。 [用二项分布模拟多次独立试验的成功次数](index.html#binomial-count)
   当前关联接口：[用二项分布模拟多次独立试验的成功次数](index.html#binomial-count)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
7. **正态样本均值的波动** · 0 分。均值分布N(10,.4²)，标准差2/sqrt25=.4；±1.96个标准差理论覆盖约95%。原课件没有样本均值分布与覆盖概率。 [生成均匀样本和正态样本](index.html#random-distributions) · [计算平均值和标准差](index.html#mean-std-ddof)
   当前关联接口：[生成均匀样本和正态样本](index.html#random-distributions) · [整数输入的平均值默认用什么类型](index.html#mean-dtype)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
8. **一组系数求多个右端** · 1 分。X=(2,2)，[[.2,-.2],[.6,.4]]；应A@X验算B，不能用A*X。原课件已讲多个右端列及矩阵乘法校验。 [用一组系数矩阵解多个右端](index.html#solve-multiple-rhs) · [区分逐元素乘法和矩阵乘法](index.html#multiply-matmul)
9. **最小二乘 rank 与唯一性** · 0 分。x=[7/6,.5]，rank2，残差[-1/6,1/3,-1/6]且A.T@r≈0。原课件解释残差正交，却没讲rank返回值与列满秩解唯一。 [用最小二乘拟合直线](index.html#least-squares)
   当前关联接口：[最小二乘返回的 rank 是数值秩](index.html#lstsq-rank) · [用最小二乘拟合直线](index.html#least-squares)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
10. **条件数与小残差误判** · 0 分。默认allclose通过，但真实解[1,1]与guess第二项误差1；cond=1e10。原课件只有接近奇异的定性说明，未讲diag、cond与误差放大。 [解方程并验算残差](index.html#linear-solve) · [按容差比较浮点数](index.html#float-isclose)
   当前补充：[把一维值放到矩阵对角线上](index.html#diagonal-matrix) · [小残差不总意味着解误差小](index.html#condition-residual) · [按容差比较浮点数](index.html#float-isclose)。原轮分数保持。

### 第 16 轮 · 综合数据处理的规则迁移

原题第 1、2、4、5、6、7、8、9 题已去重，以下为替换后的有效题。

1. **保留整条有效记录** · 1 分。全元素mask得(6,)[1,2,3,4,5,6]；每行all得到(2,2)[[1,2],[5,6]]。原课件有isfinite、all与行掩码，可选择保留完整记录。 [筛选可用的有限读数](index.html#nan-finite-mask) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [布尔掩码怎样选行或选值](index.html#mask-axes)
2. **合并批次后归约轴的意义** · 1 分。concat得(4,2)，axis0均值[4,5]；stack得(2,2,2)，axis0均值[[3,4],[5,6]]。原课件解释新/旧轴和归约，组合判断各轴代表的记录关系。 [沿已有轴连接数据](index.html#concatenate) · [用新轴保存批次](index.html#stack) · [用 axis 选择合计方向](index.html#sum-axis)
3. **列偏移与行增益组合** · 1 分。y=[[4.5,9,13.5],[4.75,9.5,14.25]]；直接除gain末轴冲突。原课件按列/按行广播支持连续两种校准。 [给每列加不同偏移](index.html#broadcast-columns) · [给每行加不同偏移](index.html#broadcast-rows)
4. **方差的单位换算与 ddof** · 0 分。p=[8/3,8/3]，s=[4,4]，t=[16,16]；乘2使方差乘4，加10不变。原课件未讲var API与方差线性变换规律。 [计算平均值和标准差](index.html#mean-std-ddof)
   当前关联接口：[直接计算方差并核对分母](index.html#variance)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
5. **平方根输出转换按 dtype 判断** · 0 分。int64的sqrt写入整型out会TypeError，浮点out得到[1,2,3]。原课件讲out转换限制，未明确整型sqrt的浮点输出规则，不凭数学值为整数推断。 [用 out 复用结果数组](index.html#ufunc-out) · [用已有数组的形状和 dtype 创建零数组](index.html#array-like-initialization)
   当前补充：[数学结果是整数也不能决定输出 dtype](index.html#sqrt-output-type) · [用 out 复用结果数组](index.html#ufunc-out)。原轮分数保持。
6. **IQR 截断与删除的统计区别** · 0 分。分位数0、10，边界[-15,25]；clip=[-5,0,5,10,25]均值7，筛选均值2.5。原课件没有quantile、IQR与clip策略。 [计算平均值和标准差](index.html#mean-std-ddof) · [用布尔数组按条件筛选](index.html#mask-select)
   当前关联接口：[分位数可以位于两个观测值之间](index.html#quantile-linear) · [范围截断与删除越界记录不同](index.html#clip-filter)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
7. **不等宽直方图的密度归一化** · 0 分。counts=[2,2]，density=[.5,.25]；相加.75，乘箱宽后面积1。原课件没有histogram边界与密度公式。 [按非负整数分组做计数或求和](index.html#bincount-groups)
   当前补充：[直方图的末箱包含右端点](index.html#histogram-counts) · [密度按箱宽计算面积而非直接相加](index.html#histogram-density)。原轮分数保持。
8. **二项分布按列参数与均匀整数** · 0 分。同形(1000,3)及范围0..10；binomial理论均值[1,3,8]，均匀整数[5,5,5]。原课件未明确binomial数组p广播和离散均匀的均值规则。 [用二项分布模拟多次独立试验的成功次数](index.html#binomial-count) · [用生成器模拟掷骰子](index.html#random-generator)
   当前关联接口：[随机分布参数按列广播](index.html#binomial-columns)。按用户要求，主线讲相关NumPy接口及必要背景，不以统计推断、分布理论或数学证明作为后续要求。原题与原分数保持。
9. **秩不足返回空残差不代表无误差** · 0 分。系数[1.5,1.5]，rank1，residuals=[]，实际平方误差2。原课件只取lstsq第一项，没讲秩不足的残差返回条件与最小范数解。 [用最小二乘拟合直线](index.html#least-squares)
   当前补充：[最小二乘返回的 rank 是数值秩](index.html#lstsq-rank) · [空 residuals 不代表拟合没有误差](index.html#lstsq-residual-info) · [非唯一拟合中选择系数范数最小的解](index.html#lstsq-minimum-norm)。原轮分数保持。
10. **C 与 F 展平的存储共享** · 1 分。原c=[0,3,1,4,2,5]，f=[0,1,2,3,4,5]；c复制、f共享，最终a=[[0,9,2],[3,4,5]]。原课件有转置F连续、C/F取值顺序与ravel复制条件，可组合推断。 [用 strides 和 flags 读出内存布局](index.html#array-strides) · [按行或按列遍历后摊平](index.html#layout-orders) · [摊平后是否仍共享内存](index.html#flatten-ravel)

### 第 17 轮 · 数组索引、类型与存储边界

原题第 1、3、5、7、9 题已去重，以下为替换后的有效题。

1. **按大端字节重新解释视图** · 0 分。b=[1,2,3,4]、shape=(4,)，与a共享。修改第二字节后 a=[265,772]。 未讲 view(dtype) 重解释字节、显式字节序和元素宽度改变时末轴的变化。 [数组中的元素是什么类型](index.html#array-dtype)
   当前补充：[用 dtype 视图按字节读同一段数据](index.html#view-dtype)。原轮分数保持。
2. **全 False 掩码的轴匹配** · 0 分。行掩码长度应为2；长度3即使全False也报IndexError。用于列轴时合法，形状(2,0)。 课件示例都使用正确长度，没有说明空命中不免除尺寸检查与 IndexError。 [布尔掩码怎样选行或选值](index.html#mask-axes)
   当前补充：[布尔掩码怎样选行或选值](index.html#mask-axes)。原轮分数保持。
3. **take 的 wrap、clip 与 raise** · 0 分。wrap得到[30,10]；clip得到[10,30]；默认在3处报IndexError。clip把负下标截成0。 课件没介绍 take 的三种越界模式。 [用位置取一个值](index.html#index-first)
   当前补充：[用 take 明确指定越界下标的处理方式](index.html#take-modes)。原轮分数保持。
4. **被切片隔开的高级下标** · 0 分。两个下标广播为(2,2)，中间长度3的轴排在后面，r.shape=(2,2,3)，r[1,0]=[13,17,21]。 未讲高级下标与基本切片混用时，不相邻的高级下标把广播轴放到最前。 [行列下标配对与交叉取值](index.html#index-pairs)
   当前补充：[切片隔开两个高级索引时，结果轴怎样排列](index.html#advanced-index-axis-order)。原轮分数保持。
5. **已创建的视图保留写标志** · 0 分。v创建在设只读之前，仍可写；a和后来创建的w不能写，报ValueError。v修改后a为[9,1,2]。 未讲 writeable 标志与创建视图的先后关系。 [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[将原数组设为只读后，再比较新旧视图](index.html#view-writeable)。原轮分数保持。
6. **reshape 的零长与 -1 推断** · 0 分。reshape(-1,3) 得到(0,3)。reshape(0,-1) 的已知轴乘积为0，未知维不唯一，抛ValueError。 未讲给定轴乘积是零时推断失败。 [相同的值换一种形状](index.html#reshape)
   当前补充：[相同的值换一种形状](index.html#reshape)。原轮分数保持。
7. **数组同时满足 C 和 F 连续** · 0 分。a 和 b 都是 C、F 连续。c 有步长间隔，两种都不是。 未讲长度为1的轴不影响连续性以及 C、F 标志可同时成立。 [用 strides 和 flags 读出内存布局](index.html#array-strides)
   当前补充：[用 strides 和 flags 读出内存布局](index.html#array-strides)。原轮分数保持。
8. **astype 和 asarray 的 copy=False** · 0 分。astype产生独立int64数组；asarray禁止复制与实际需要冲突，报ValueError。 未讲 astype 的 copy=False 允许在必要时分配。 [把输入作为数组使用](index.html#asarray-reuse)
   当前补充：[转换类型并核对取值范围](index.html#astype-range) · [把输入作为数组使用](index.html#asarray-reuse)。原轮分数保持。
9. **同源视图与实际地址重叠** · 0 分。shares_memory=False，may_share_memory=True。x、y访问原数组交错位置，写x不会改y。 课件未对比两种内存重叠检查，也未说明同一底层数组的两个视图可完全不重叠。 [用区间取一段](index.html#slicing) · [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[区分共享同一来源与字节实际重叠](index.html#memory-overlap)。原轮分数保持。
10. **普通定宽 Unicode 数组的赋值** · 0 分。a 的 dtype 为 U2，值[ab,he]；b的dtype是object，赋值后[ab,hello]。 结构化字段使用显式 U2。普通字符串数组默认按输入最大长度推断 U2 的规则未讲。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype)
   当前补充：[查看普通字符串数组的固定长度](index.html#unicode-width)。原轮分数保持。

### 第 18 轮 · 归约顺序、缓冲和数值行为

原题第 4、5、10 题已去重，以下为替换后的有效题。

1. **max 使用 where 与 initial** · 0 分。首行比较0、-5、-2，次行只剩初始值0，返回[0,0]。该where调用缺initial报ValueError。 未讲 max 的 where 参数和 initial 参与每组比较的行为。 [没有元素的最小值与没有输出位置不同](index.html#min-empty)
   当前补充：[带条件求最大值时怎样选 initial](index.html#masked-max)。原轮分数保持。
2. **subtract.reduce 的顺序和轴限制** · 0 分。按顺序得到[(10-3)-2,(20-5)-4]=[5,11]。同时指定两条轴会报ValueError。 未讲 ufunc.reduce 的逐项顺序或 subtract 不支持多轴归约。 [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[用 reduce 观察减法归约的次序](index.html#ufunc-reduce-order)。原轮分数保持。
3. **显式 out 的广播形状限制** · 1 分。输入广播得到(2,3)，out=(2,1)不能装结果，报ValueError。合适的形状是(2,3)。 [两组数两两组合成表](index.html#broadcast-grid) · [用 out 复用结果数组](index.html#ufunc-out) · [普通广播能扩张结果，原地赋值要能写回](index.html#inplace-broadcast)
4. **divmod 的两个输出及 out 元组** · 0 分。商[2,2]、余数[1,1]，均为int32，q is out_q 为真。将out换成单数组触发TypeError。 未讲 divmod 的多返回值、out 元组及其中 None 的分配规则。 [负数整除与余数的方向](index.html#floor-modulo)
   当前补充：[同时要商和余数时怎样提供输出](index.html#divmod-out)。原轮分数保持。
5. **布尔 add 的逐元素与归约 dtype** · 0 分。x=[True,True,False]为bool，y是平台默认整数2，z是bool的True。 未讲布尔逐项 add 保持布尔、add.reduce 默认转平台整数与显式 bool 的区别。 [布尔值与数值共用一个 dtype](index.html#bool-numeric)
   当前补充：[布尔加法怎样得到整数计数](index.html#bool-add-reduce)。原轮分数保持。
6. **uint64 加 int64 转浮点并丢精度** · 0 分。结果dtype=float64，int(c[0])=9223372036854775808。数学结果2**63-1因浮点精度舍入。 未讲 int64 和 uint64 的共同类型为 float64 及该精度边界。 [预测 NumPy 2 的运算类型](index.html#numpy2-promotion) · [数值变大后，加一可能被舍入掉](index.html#float32-spacing)
   当前补充：[混用 int64 和 uint64 时查看实际精度](index.html#mixed-int64)。原轮分数保持。
7. **maximum 和 fmax 对 NaN 的差异** · 0 分。maximum返[nan,nan,nan]；fmax返[2,3,nan]。双侧都是NaN时仍为NaN。 未讲 maximum、fmax 和单侧或双侧 NaN 的返回规则。 [有 NaN 时不能按实数逻辑交换条件](index.html#nan-comparisons)
   当前补充：[逐项选较大值时怎样处理 NaN](index.html#nan-maximum)。原轮分数保持。
8. **errstate 区分 divide 和 invalid** · 0 分。原生1/0的divide已忽略；0/0触发invalid的FloatingPointError，x未完成赋值。课程WASM需另验。 未讲 0/0 属于 invalid，独立于非零除以零的 divide。 [局部设置浮点异常处理](index.html#errstate)
   当前补充：[局部设置浮点异常处理](index.html#errstate)。原轮分数保持。
9. **整数负指数与 float_power** · 0 分。power 的整数底数配负整数指数报ValueError。float_power 得 float64 的[0.5,0.25]。 课件没有 power 与 float_power 的负指数及结果类型规则。 [预测 NumPy 2 的运算类型](index.html#numpy2-promotion)
   当前补充：[用浮点幂计算整数数组的倒数](index.html#negative-power)。原轮分数保持。
10. **归约前乘布尔掩码与实际跳过** · 0 分。x=nan；sum(where=mask)和先where填零再sum都得2.0，均为float64。 未讲 NaN 或 inf 乘以零的结果，以及 sum 的 where 如何排除被掩码元素。 [用 where 查找位置和选择值](index.html#where) · [NaN 求和与缺失值的计数需要分开](index.html#nansum-missing)
   当前补充：[对有限值求和时直接使用 where](index.html#masked-sum)。原轮分数保持。

### 第 19 轮 · 排列、按轴取值与文件读写

原题第 5 题已去重，以下为替换后的有效题。

1. **转置后按 K 顺序展平** · 0 分。c=[99,3,1,4,2,5]不共享，d=[88,1,2,3,4,5]共享，a=[[88,1,2],[3,4,5]]。 未讲 order=K 的含义和此布局下的内存复用。 [摊平后是否仍共享内存](index.html#flatten-ravel) · [按行或按列遍历后摊平](index.html#layout-orders)
   当前补充：[按行或按列遍历后摊平](index.html#layout-orders)。原轮分数保持。
2. **部分布尔掩码保留尾轴** · 0 分。b、m、r 的 shape 分别为(2,3,2)、(2,3)、(3,2)。r=[[3,13],[4,14],[5,15]]。 布尔掩码课只对照一维按行筛选与同形选元素，没有解释一般的前缀掩码和尾轴保留。 [用新轴保存批次](index.html#stack)
   当前补充：[布尔掩码怎样选行或选值](index.html#mask-axes) · [用新轴保存批次](index.html#stack)。原轮分数保持。
3. **take_along_axis 对照多维整型索引** · 0 分。i=[[1,0,1],[0,1,0]]，b=[[2,1,0],[4,5,3]]。a[i] 从第一轴取整行，结果(2,3,3)，c[0,0]=[2,5,0]。 未讲单个二维整数索引取首轴时，索引的二维形状后接未被索引的尾轴。 [按每行各自的列下标取值](index.html#take-along-axis)
   当前补充：[用二维整数下标选取整行](index.html#integer-index-shape)。原轮分数保持。
4. **按首次位置同步重排 unique 计数** · 1 分。u[p]=[[2,1],[1,2],[1,1]]，count[p]=[2,1,1]。不能保留排序前的计数位置。 [按完整记录去重并恢复首次出现顺序](index.html#unique-rows) · [统计每种标签并恢复原顺序](index.html#unique) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
5. **分列 savetxt 格式及注释表头** · 0 分。文本是 # x,y 换行、0012,0.13 换行、0008,0.99 换行。读得float64 (2,2) 的[[12,0.13],[8,0.99]]。a保持，去掉注释前缀时需skiprows=1。 未解释 fmt 元组逐列设置、整数格式与小数精度以及注释前缀的读写配合。 [写出保留指定小数位的文本](index.html#savetxt) · [读取带表头的数值文本](index.html#loadtxt)
   当前补充：[写出保留指定小数位的文本](index.html#savetxt)。原轮分数保持。
6. **全缺失列的有条件除法与 nanmean** · 1 分。s=[1,0]、n=[1,0]、r=[1,0]；nanmean=[1,nan]并发出RuntimeWarning。r第二项是手工填值。 [NaN 求和与缺失值的计数需要分开](index.html#nansum-missing) · [只在指定位置做除法](index.html#ufunc-where) · [筛选可用的有限读数](index.html#nan-finite-mask)
7. **loadtxt 展开为列再拼回** · 0 分。x=[100,200]、y=[1,2]，r=[[1,100],[2,200]]，(2,2) int64。 未讲 loadtxt 的 unpack=True 如何转置并供变量逐列解包。 [只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols) · [用最小二乘拟合直线](index.html#least-squares)
   当前补充：[只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols)。原轮分数保持。
8. **读入定宽姓名后发生同名匹配** · 0 分。shape=(3,)，姓名[Li,Wan,Wan]，r=[2,3]，dtype=int32。 未讲 genfromtxt 的 names=True、复合 dtype 和按字段读取的组合。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype)
   当前补充：[将带表头的文本读成结构化记录](index.html#genfromtxt-names)。原轮分数保持。
9. **原始字节流的端序与 .npy 对比** · 0 分。x=(4,)[1,2,3,4]，y=(4,)[256,512,768,1024]，z=(2,2)[[1,2],[3,4]]。 未讲 tofile/fromfile 的裸字节写入和端序解释。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary)
   当前补充：[按正确的端序读取原始二进制数组](index.html#raw-binary-byte-order)。原轮分数保持。
10. **结构化 argsort 的默认后续键** · 0 分。i=[2,1,0]得到ID[3,1,2]；j=[2,0,1]得到[3,2,1]。结构化排序会继续比较未列出的字段。 未讲结构化 argsort 的 order 和未指定字段参与比较。 [用同一组索引重排姓名和分数](index.html#argsort-stable)
   当前补充：[控制结构化记录排序时的比较键](index.html#structured-sort)。原轮分数保持。

### 第 20 轮 · 随机参数、生成器状态与线代接口

1. **uniform 的数组边界和 size** · 0 分。low/high 各为 (3,)。省略 size 返回 (3,)，size=(2,3) 使区间逐行复用，size=(2,) 无法容纳三个区间而报 ValueError。 课件只讲 random、normal、integers 的样本形状及兼容参数，没有 uniform 的接口及省略 size 的规则。 [生成均匀样本和正态样本](index.html#random-distributions) · [为每列指定不同的正态分布](index.html#normal-broadcast)
   当前补充：[用数组指定均匀采样的上下界](index.html#uniform-bounds)。原轮分数保持。
2. **两种正态生成方法的 dtype** · 0 分。standard_normal(4,dtype=float32) 输出 (4,) float32。normal(size=4) 输出 float64，传入 dtype 时 TypeError。 课件没讲 standard_normal，也未交代 normal 的 dtype 与不支持的参数。 [生成均匀样本和正态样本](index.html#random-distributions)
   当前补充：[生成 float32 的标准正态样本](index.html#normal-dtype)。原轮分数保持。
3. **概率总和与无放回可选位置** · 0 分。两次均报 ValueError。前一组 p 之和为 4。后一组只允许选择位置 0、1，第三个位置概率为 0，无法抽出三个不同位置。 课件只给候选轴长的上限及概率为 1 的有放回例，未讲带权重时的有效候选上限及异常。 [设置候选位置的抽样概率](index.html#weighted-choice) · [按行或按列无放回抽样](index.html#random-choice)
   当前补充：[设置候选位置的抽样概率](index.html#weighted-choice)。原轮分数保持。
4. **shuffle 原地修改步长视图** · 1 分。shuffle 返回 None，改写 a[0]、a[2]、a[4] 这组三个位置中的排列。a[1] 和 a[3] 不受影响。合法排列可以恰好为原顺序。  [修改切片会影响原数组吗](index.html#view-copy) · [随机重排时保留原数组](index.html#permutation-shuffle)
5. **保存并恢复随机状态** · 0 分。恢复 bit_generator.state 后按同一调用重新生成 4 个数，数组与 x 完全一致。中间抽样推进的状态已被覆盖。 课件仅演示读取状态和重新设同一种子，未讲用属性写回状态与恢复条件。 [重现连续两次抽样](index.html#random-state)
   当前补充：[用状态检查点重放后续抽样](index.html#random-checkpoint)。原轮分数保持。
6. **定宽整数 matmul 的结果类型** · 0 分。数学上的单个结果为 400。两个 int8 操作数的 matmul 得到 int8 的 [[-112]]。先把两个操作数拓宽到 int64 后得到 [[400]]，dtype 是 int64。 整数课讲逐项定宽溢出，矩阵课讲乘加公式，但未讲 matmul 结果类型。 [区分逐元素乘法和矩阵乘法](index.html#multiply-matmul) · [在整数运算前扩大范围](index.html#integer-overflow)
   当前补充：[整数矩阵相乘时先选择足够宽的类型](index.html#matmul-integer-dtype)。原轮分数保持。
7. **复数向量的 @、vdot 和范数** · 0 分。v@v 为 0j；np.vdot(v,v) 先对第一个 v 取共轭，结果 (2+0j)。范数把每个分量的模平方相加再开方，约 1.41421356。 课件讲矩阵向量形状，未讲两个一维复数向量无共轭点积或 vdot。 现有向量范数使用实数，直接写各分量的平方和，未交代复数须使用模。 [预测矩阵与向量相乘的形状](index.html#matmul-shapes) · [用不同范数度量向量](index.html#vector-norm)
   当前补充：[复向量内积时确认是否需要取共轭](index.html#complex-inner-product)。原轮分数保持。
8. **solve 的整数输入与奇异条件** · 0 分。正常整数输入解是 float64 的 [1.5,2.0]。第二个矩阵两行成倍数，虽然方程组有解，却不满秩；本机 NumPy 报 LinAlgError。课程的 WASM 构建存在奇异诊断差异。 冻结的 solve 课只用浮点数，没有告诉读者整数输入的结果 dtype，也未讲奇异的具体异常。 [解方程并验算残差](index.html#linear-solve)
   当前补充：[整数系数也能求出小数解](index.html#solve-dtype)。原轮分数保持。
9. **eig 的复数结果与按列对应** · 0 分。w 为 (2,)，v 为 (2,2)，两者 dtype 都是 complex128。特征值 ±1j；向量 v[:,i] 对应 w[i]，顺序与向量的复数相位无须固定。 冻结线代章没有 eig 接口。 [预测矩阵与向量相乘的形状](index.html#matmul-shapes)
   当前补充：[把 eig 返回的特征值和向量按列对应](index.html#eig-columns)。原轮分数保持。
10. **矩形矩阵 SVD 的返回形状及重建** · 0 分。默认输出形状为 (3,3)、(2,)、(2,2)。s=[3,2]。u*s 的末轴 3 和 2 不相容。取 u[:,:2] 按列乘 s，再 @ vh。精简分解 u 已是 (3,2)，可直接广播。 lstsq-rank 提到奇异值，课件没有 SVD 三项输出、形状和重建的规则。 [最小二乘返回的 rank 是数值秩](index.html#lstsq-rank) · [两组数两两组合成表](index.html#broadcast-grid)
   当前补充：[从 SVD 的三个返回值重建矩形矩阵](index.html#svd-shapes)。原轮分数保持。

### 第 21 轮 · 组合使用中的记录选择、分区和分解

原题第 2、4、5、7、9 题已去重，以下为替换后的有效题。

1. **按 argmax 结果读取另一张表** · 1 分。每行首次最大值位置为[0,2]，与行号[0,1]配对得到[10,60]。 [查询最大值的位置](index.html#argmax-axis) · [行列下标配对与交叉取值](index.html#index-pairs)
2. **按相邻变化提取连续区段** · 0 分。变化后起点为[0,2,5]，值为[3,1,4]；补数组长6后差分，区段长[2,3,1]。 未讲 flatnonzero 接口、展平位置及其与差分起点的对应。 [沿指定轴计算相邻记录的变化](index.html#diff-axis)
   当前补充：[用相邻变化标出连续区段](index.html#flatnonzero-runs)。原轮分数保持。
3. **按行折扣后筛选整单** · 1 分。单价沿列、折扣沿行广播，订单金额[50.,55.]，按52门槛保留[[0,1,3]]。 [给每行加不同偏移](index.html#broadcast-rows) · [给每列加不同偏移](index.html#broadcast-columns) · [用 axis 选择合计方向](index.html#sum-axis) · [布尔掩码怎样选行或选值](index.html#mask-axes)
4. **argpartition 选前两名并同步排序** · 0 分。先按列轴分区，保留两个最大项位置。局部降序重排后分数[[9,7],[8,6]]，列号[[2,0],[1,3]]。 未讲 argpartition 的 kth 与分区边界无序、并列时不固定的规则。 [按每行各自的列下标取值](index.html#take-along-axis)
   当前补充：[用 argpartition 取出每行的前 k 个候选](index.html#argpartition-topk)。原轮分数保持。
5. **带掩码 copyto 的转换限制** · 0 分。掩码只有第二项为True。直接 copyto 报TypeError，因为默认same_kind检查数组dtype。显式转换后得到[9,2,9]。 未讲 copyto 的 where 与默认 casting 约束。 [向下取整与转换为整数的方向不同](index.html#floor-truncate) · [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[用 copyto 按布尔条件写入目标缓冲](index.html#copyto-where)。原轮分数保持。
6. **首次出现类别的逆映射** · 1 分。unique 得u=[a,b,c]、first=[1,0,3]、inverse=[1,0,1,2]。按first重排后类别[b,a,c]；以旧类别编号查新编号得[0,1,0,2]。 [按完整记录去重并恢复首次出现顺序](index.html#unique-rows) · [统计每种标签并恢复原顺序](index.html#unique) · [用同一组索引重排姓名和分数](index.html#argsort-stable) · [一次取多个指定位置](index.html#fancy-index) · [按重复下标累加每一笔](index.html#add-at)
7. **缺失字段、真实零与状态联合筛选** · 1 分。保留 id=[10,13] 和 value=[2.5,0.]。NaN != 0 为真，真实零反而被排除。应组合有限掩码与状态等于1。 [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols) · [读入缺失字段并保留位置](index.html#genfromtxt) · [筛选可用的有限读数](index.html#nan-finite-mask) · [有 NaN 时不能按实数逻辑交换条件](index.html#nan-comparisons) · [组合两个筛选条件](index.html#mask-combine) · [布尔掩码怎样选行或选值](index.html#mask-axes) · [转换类型并核对取值范围](index.html#astype-range)
8. **一次随机排列切成互斥两组** · 1 分。order是0至7各一次，order[:5]与order[5:]分别取5项3项，互斥且覆盖全部。分别choice无放回不保证跨调用互斥。 [用同一随机排列同步重排关联数组](index.html#shuffle-pairs) · [用区间取一段](index.html#slicing) · [每组无放回抽样需要独立调用](index.html#choice-batches)
9. **精简 SVD 与单分量重建** · 0 分。默认Vh为(3,3)，(2,2) @ (3,3)冲突。精简分解Vh为(2,3)能重建；三组数据取第一分量后近似[[3,0,0],[0,0,0]]。 旧版没有 SVD、full_matrices 与同步截取分量重建。 [区分逐元素乘法和矩阵乘法](index.html#multiply-matmul) · [给每列加不同偏移](index.html#broadcast-columns)
   当前补充：[从 SVD 的三个返回值重建矩形矩阵](index.html#svd-shapes)。原轮分数保持。
10. **广播计算全部点对的平方距离** · 1 分。x[:,None,:]-y[None,:,:] 是(2,2,2)，每对保留两个坐标差。将diff逐项平方再沿末轴求和得[[1,8],[4,1]]。 [插入一个长度为 1 的轴](index.html#axis-insert) · [两组数两两组合成表](index.html#broadcast-grid) · [区分逐元素乘法和矩阵乘法](index.html#multiply-matmul) · [用 axis 选择合计方向](index.html#sum-axis)

### 第 22 轮 · 索引、形状和数组存储的迁移

原题第 5、10 题已去重，以下为替换后的有效题。

1. **亮度先减后裁剪的回绕** · 1 分。原式得到[246,254,0,245]。先转int16再减10、clip到0..255并转回uint8得[0,0,0,245]；也可先maximum(x,10)再减。新增判断是裁剪来不及挽回已经回绕的亮度。 [先区分标量超范围与计算回绕](index.html#integer-scalar-range) · [在整数运算前扩大范围](index.html#integer-overflow) · [范围截断与删除越界记录不同](index.html#clip-filter) · [转换类型并核对取值范围](index.html#astype-range)
2. **为每行创建浮点权重** · 0 分。full_like(x[:,0],.5)返回(2,)的int16零数组。对x[:,:1]调用full_like并指定float32，乘回得到[[1,2,3],[4,5,6]]。实际需同时判断创建输入的轴和 dtype。 冻结课件只讲 zeros_like 和 empty_like，未教 full_like 默认沿用 dtype 并转换填充值。 [分别选择行与列](index.html#two-axis-index) · [给每行加不同偏移](index.html#broadcast-rows)
   当前补充：[用已有数组的形状和 dtype 创建零数组](index.html#array-like-initialization)。原轮分数保持。
3. **倒数第二条反向抽样后恢复顺序** · 1 分。x[-2::-3][::-1]依次选入17、14、11后反转，结果[11,14,17]。x[-2:-1:-3]起点7、终点8，负步长不能进入区间。新增判断是显式-1与省略终点不同。 [用位置取一个值](index.html#index-first) · [用区间取一段](index.html#slicing)
4. **前缀掩码筛选或保持布局** · 1 分。x[mask]得到(3,2)的[[0,1],[4,5],[8,9]]。where(mask[...,None],x,-1)保留(2,3,2)，未选记录成[-1,-1]。新判断是条件轴必须为字段补一维。 [布尔掩码怎样选行或选值](index.html#mask-axes) · [插入一个长度为 1 的轴](index.html#axis-insert) · [给每列加不同偏移](index.html#broadcast-columns) · [用 where 查找位置和选择值](index.html#where)
5. **逐时段差分后从首读数恢复** · 1 分。首列用x[:,:1]保留。diff(axis=1,prepend=start)得到[[0,3,4],[0,1,4]]；start+cumsum(delta,axis=1)恢复x。新判断是差分与累计在同一条轴上互逆。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [分别选择行与列](index.html#two-axis-index) · [查看每天的累计值](index.html#cumsum-axis) · [给每行加不同偏移](index.html#broadcast-rows)
6. **用最大值位置沿轴读取 ID** · 1 分。pos=[[0],[1]]，chosen=[[101],[202]]，都为(2,1)。这题指定保轴并用沿轴读取，输出维数是新要求。 [查询最大值的位置](index.html#argmax-axis) · [按每行各自的列下标取值](index.html#take-along-axis)
7. **把日期放在传感器与字段之间** · 1 分。stack((a,b),axis=0).swapaxes(0,1)得到要求的(3,2,2)，首组[[1,2],[7,8]]；也可直接stack(axis=1)。直接拼接后reshape首组为[[1,2],[3,4]]，同形数组的分组语义不同。 [用新轴保存批次](index.html#stack) · [只交换两个轴后再展开](index.html#swapaxes-reshape) · [沿已有轴连接数据](index.html#concatenate) · [相同的值换一种形状](index.html#reshape)
8. **只读广播视图和先拍的副本** · 1 分。b两行都为[10,99,30]。c为[[10,-1,30],[10,20,30]]，写b抛ValueError。新增判断是复制先于源数据变更，且副本的两行可分别写。 [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [修改切片会影响原数组吗](index.html#view-copy)
9. **两种抽样后 reshape 的共享关系** · 1 分。p[1,1]对应原偏移8，所以a[2,0]变99。q此时仍为8。q的行首偏移0、2、8、10没有固定步长，reshape需复制，写q不会修改a。新判断是两个非连续源能否用新的步长表达。 [用 strides 和 flags 读出内存布局](index.html#array-strides) · [用区间取一段](index.html#slicing) · [相同的值换一种形状](index.html#reshape) · [非连续切片摊平时是否复制](index.html#reshape-strided) · [按行或按列遍历后摊平](index.html#layout-orders)
10. **reflect 与 symmetric 的双轴边缘** · 0 分。两者形状(3,6)，原左上角移至(1,2)。reflect首行[6,5,4,5,6,5]；symmetric首行[2,1,1,2,3,3]。题目要判断两种镜像是否包含原边界。 冻结课件只讲 constant 与 edge，未讲 reflect/symmetric 的边界与角点。 [用边缘值补齐图块](index.html#pad-edge)
   当前补充：[镜像补边时选择是否重复边界](index.html#pad-mirror)。原轮分数保持。

### 第 23 轮 · ufunc 的计算类型、归约及掩码

原题第 1、4 题已去重，以下为替换后的有效题。

1. **带条件的按位与和空行单位元** · 0 分。按位与得uint8[10,0,255]。只有第一行有有效记录且8这一位为1。空行会得到全一的单位元，所以要另查 any(valid)。 未讲 bitwise_and.reduce 的无输入单位元，以及 uint8 的全一表示。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
   当前补充：[用按位归约检查所有有效状态](index.html#bitwise-reduction)。原轮分数保持。
2. **reduceat 的重复边界** · 0 分。直接归约得[8,7,18]。相邻起止相同会取x[2]而非产生空段。按边界索引补零的前缀和再差分得到[8,0,18]。 未讲 reduceat 对重复或逆序相邻起点的约定，及最后一段延伸到末尾。 [组合应用 · 用累计和计算窗口均值](index.html#moving-average) · [查看每天的累计值](index.html#cumsum-axis)
   当前补充：[区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments)。原轮分数保持。
3. **计算精度和输出精度分两步** · 0 分。三次分别得16777216、16777217、16777216。第一式先在float32舍入；第二式dtype指定float64计算且宽缓冲保存；第三式写回float32时再次舍入。 未讲逐元素 add 的 dtype 参数决定运算精度及与 out dtype 的独立关系。 [数值变大后，加一可能被舍入掉](index.html#float32-spacing) · [用 out 复用结果数组](index.html#ufunc-out)
   当前补充：[同时检查 ufunc 的计算类型和输出存储类型](index.html#ufunc-dtype-out)。原轮分数保持。
4. **相邻时间顺序与比较 ufunc 归约** · 0 分。less.reduce 对给定int64抛TypeError。对齐相邻切片后逐项比较，再按行all，严格递增[False,False,True]，非递减[True,False,True]。 未讲 less 返回布尔值，指定输入没有可连续累积同型结果的归约循环。 [用区间取一段](index.html#slicing) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [用 reduce 观察减法归约的次序](index.html#ufunc-reduce-order)
   当前补充：[先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison)。原轮分数保持。
5. **mean 使用广播掩码后的样本数** · 0 分。sum[12,0]，mean[4,nan]且原生有RuntimeWarning。原掩码每行和[1,0]；广播到(2,3)后统计[3,0]。 未讲 mean 的 where 如何广播并计入分母，以及均值空切片诊断。 [给每行加不同偏移](index.html#broadcast-rows) · [没有元素的最小值与没有输出位置不同](index.html#min-empty)
   当前补充：[用广播后的掩码计算样本数](index.html#masked-mean)。原轮分数保持。
6. **modf 的两个掩码输出** · 0 分。小数部分[-.25,nan,.75]、整数部分[-1.,-99.,3.]，两结果均与对应缓冲同一对象。跳过位置各自保留旧值。 未教 modf 的结果顺序以及负数拆分后的符号。 [同时要商和余数时怎样提供输出](index.html#divmod-out) · [只在指定位置做除法](index.html#ufunc-where)
   当前补充：[拆分小数时给两个分量分别指定缓冲](index.html#modf-where)。原轮分数保持。
7. **isclose 的参考侧和双 NaN** · 0 分。正向[True,False,True,False]，交换后[False,True,True,False]。有限值分母的尺度取右侧，且仅两边同为NaN时equal_nan让该项通过。 未讲 equal_nan=True 对一侧或两侧为 NaN 的行为。 [按容差比较浮点数](index.html#float-isclose)
   当前补充：[按容差比较浮点数](index.html#float-isclose)。原轮分数保持。
8. **add.reduce 初值按输出应用** · 0 分。每行[18,50]再求和68，全表直接归约得到58。有效数据和48，按行将10计入两次，全表只计一次。 冻结课件只对 max 解释 initial 比较，未教 add.reduce 的 initial 按每组累计一次。 [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[初值对每个归约结果应用一次](index.html#reduce-initial)。原轮分数保持。
9. **where 的分支 dtype 与已有缓冲限制** · 0 分。a为float64的[20,nan,24]，b为int16的[20,-1,24]。全False也不能禁用copyto的类型检查，调用抛TypeError且x不变。 未讲三参数 where 对两个值分支选共同 dtype，以及整数数组配 NaN 或 Python 小整数时的规则。 [用 copyto 按布尔条件写入目标缓冲](index.html#copyto-where)
   当前补充：[用 where 查找位置和选择值](index.html#where) · [用 copyto 按布尔条件写入目标缓冲](index.html#copyto-where)。原轮分数保持。
10. **equal.outer 后分别找命中和计数** · 0 分。match=[[T,F],[F,F],[T,F]]，hit=[T,F,T]，count=[2,0]。比较所有记录与目标组合，然后沿对应轴归约。 未讲 equal.outer 的全配对结果与 logical_or.reduce 的逻辑规则。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [沿轴统计满足条件的位置](index.html#count-nonzero)
   当前补充：[用 outer 比较两组元素的所有配对](index.html#ufunc-outer)。原轮分数保持。

### 第 24 轮 · 记录组织、文件保存与统计汇总

1. **带引号分隔符与分组键** · 0 分。字段为[rack,west；rack#east；rack,west]，匹配两条且计数和11。没有quotechar时，第一条中的内嵌逗号会额外切列，抛ValueError。 未讲 loadtxt 的 quotechar、注释字符在引号内的处理，及用 dtype 读此类结构化文本。 [读取带表头的数值文本](index.html#loadtxt) · [用结构化 dtype 表示传感器记录](index.html#structured-dtype)
   当前补充：[读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records)。原轮分数保持。
2. **缺测掩码与真实零的均值** · 0 分。count=[2,1,0]，mean转列表为[2.,0.,None]；满足条件的设备是行1。缺测行保留掩码而非等同真实零。 未教 genfromtxt(usemask=True)、MaskedArray 全掩码归约、tolist 与 filled。 [读入缺失字段并保留位置](index.html#genfromtxt)
   当前补充：[用缺失掩码区分实测零和缺测](index.html#masked-array-input)。原轮分数保持。
3. **npy 恢复列优先布局与扁平坐标** · 0 分。pos=[3,5]。F 坐标对应[5,6]，unravel_index默认C时命中[4,6]。新判断是文件恢复的布局和索引解释需要一致。 未讲 .npy 保存 Fortran 布局标志或 unravel_index 的 order。 [按行或按列遍历后摊平](index.html#layout-orders)
   当前补充：[恢复 .npy 布局后用匹配的顺序还原坐标](index.html#npy-layout-indices)。原轮分数保持。
4. **结构化多字段视图保留偏移** · 0 分。itemsize=12，原score第一项=5。view按原偏移读取到[[11,9,5],[12,8,7]]；按列提取后[[11,5],[12,7]]。 未讲结构化多字段索引保留字节偏移和记录大小，以及 structured_to_unstructured。 [用 dtype 视图按字节读同一段数据](index.html#view-dtype)
   当前补充：[选多个结构化字段时检查记录偏移](index.html#structured-field-projection)。原轮分数保持。
5. **筛选后保留所有设备的汇总** · 1 分。total=[8,0,10,0]、count=[2,0,2,0]、mean=[4,nan,5,nan]。用同一掩码同步筛数据，累加重复编号并让空设备槽继续存在。 [按重复下标累加每一笔](index.html#add-at) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [只在指定位置做除法](index.html#ufunc-where) · [用布尔数组按条件筛选](index.html#mask-select)
6. **lexsort 主键与无符号取负** · 0 分。p=[2,4,1,0,3]，入选[29,35]。直接对uint8取负使0排在回绕后的249前，A站变20。 未讲 lexsort 以最后一个键为主、次键与稳定性。 [在整数运算前扩大范围](index.html#integer-overflow) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
   当前补充：[按站点分组并稳定排列组内分数](index.html#lexsort-keys)。原轮分数保持。
7. **searchsorted sorter 的时间段** · 0 分。p=[1,4,0,2,3]，edge=[0,2,2,4]，三段[b,e]、[]、[a,c]。边界针对排序序列，应切 p 再读原记录。 未讲传 sorter 时函数使用虚拟有序数据，返回插入位置而非原下标。 [查找有序数组的插入位置](index.html#searchsorted) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
   当前补充：[从插入位置换回未排序表的记录下标](index.html#searchsorted-sorter)。原轮分数保持。
8. **合并两组 average 返回的权重和** · 0 分。m=[[15],[60]]、s=[[2],[4]]，合并得45。任何切片权重和为0抛ZeroDivisionError。新判断是合并应使用权重总和而非行数。 未教 average 的 returned=True、输出权重和形状及 keepdims 行为。 [沿一个轴给观测分配权重](index.html#weighted-average)
   当前补充：[用返回的权重和合并加权均值](index.html#average-weight-totals)。原轮分数保持。
9. **quantile 的分位数轴和逐行比较** · 0 分。q形状(2,3,1)，上下界[4,8,10]、[12,14,18]；正确只有每行的中间分位数样本被选中。去掉keepdims后变成按列比较，第一行额外选16，第三行不再选16。 未教 quantile 多个 q 时领先的分位数轴，与指定 axis 及 keepdims 的组合。 [分位数可以位于两个观测值之间](index.html#quantile-linear) · [给每列加不同偏移](index.html#broadcast-columns)
   当前补充：[读懂多个分位数产生的新轴](index.html#quantile-axes)。原轮分数保持。
10. **按箱宽恢复占比再筛直方图** · 1 分。计数[1,2,3]，边界[0,1,2,4]，density=[1/6,1/3,1/4]。乘相邻边界的差后与0.5比较，只有末箱命中。 [直方图的末箱包含右端点](index.html#histogram-counts) · [密度按箱宽计算面积而非直接相加](index.html#histogram-density) · [沿指定轴计算相邻记录的变化](index.html#diff-axis)

### 第 25 轮 · 随机批次与线性代数接口

原题第 1 题已去重，以下为替换后的有效题。

1. **批量偏移对角线的默认轴** · 0 分。两个结果 shape 都是(3,2)，沿末轴后分别为[18,20,22]和[6,24,42]。diagonal(...,axis1=-2,axis2=-1)与后一种等价。 未讲 np.diagonal 默认头两轴、linalg.diagonal 默认末两轴及结果对角线轴的位置。 [按行列尺寸生成对角线数组](index.html#eye-offset) · [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal)。原轮分数保持。
2. **多维 size 替换一条候选轴** · 0 分。按五列抽四个不同位置，shape=(3,2,2)，两个检查恒真。第一行原值各异，并且同一位置第三行总比首行大200。 未讲多维 size 的所有维度会插到被采样轴的位置，课件仅有标量 size 与多维请求的数量约束。 [按行或按列无放回抽样](index.html#random-choice) · [每组无放回抽样需要独立调用](index.html#choice-batches)
   当前补充：[按行或按列无放回抽样](index.html#random-choice)。原轮分数保持。
3. **掩码最大值去中心后的空行** · 1 分。初值0使m=(3,1)且全0。改成-13后空行m=-13，其余行m为真实极值。居中后空行、非空行最大值都为0，应看mask.any(1)。 [带条件求最大值时怎样选 initial](index.html#masked-max) · [保留聚合后的轴](index.html#keepdims) · [给每行加不同偏移](index.html#broadcast-rows) · [用 where 查找位置和选择值](index.html#where) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
4. **多项计数按两种轴汇总** · 1 分。counts、score、total的形状为(2,4,3)、(2,4)、(2,3)。每批total末轴求和为20，每个score在[5,45]。 [用生成器模拟掷骰子](index.html#random-generator) · [生成分类计数数组](index.html#multinomial-counts) · [预测矩阵与向量相乘的形状](index.html#matmul-shapes) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [用 axis 选择合计方向](index.html#sum-axis)
5. **Generator.random 写入缓冲及后续类型** · 0 分。默认float64不能写给这个float32 out。传dtype=float32后成功，z形状(4,)，float64且每项满足0≤z<2。 未讲 random 的 dtype 和 out 参数、两者需匹配，以及混合浮点矩阵乘法的结果类型。 [生成均匀样本和正态样本](index.html#random-distributions) · [预测矩阵与向量相乘的形状](index.html#matmul-shapes)
   当前补充：[生成随机数组时让 dtype 匹配输出缓冲](index.html#random-out-dtype) · [预测矩阵与向量相乘的形状](index.html#matmul-shapes)。原轮分数保持。
6. **批量乘法后逐批选指标** · 1 分。m=(3,4,5)。m[:,:,k]形状(3,4,3)对每批均选三列；配对批索引和k得到(3,4)，每批各自选一列。 [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [行列下标配对与交叉取值](index.html#index-pairs) · [切片隔开两个高级索引时，结果轴怎样排列](index.html#advanced-index-axis-order)
7. **批量 Cholesky 的上三角和下三角** · 0 分。g、lower、upper都为(2,3,3)。lower@交换末两轴的lower、交换末两轴的upper@upper均重建g；lower.T反转全轴导致原批轴长度2与3冲突。 未讲 upper=True 返回上三角以及批量 Cholesky 的上三角重建顺序。 [Cholesky接口的输入与返回值](index.html#cholesky-api) · [只交换两个轴后再展开](index.html#swapaxes-reshape) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul)
   当前补充：[逐批核对上三角或下三角 Cholesky 因子](index.html#cholesky-batch-upper)。原轮分数保持。
8. **从 slogdet 还原带符号的值** · 0 分。shape各(3,)，符号[1,-1,0]，对数[ln6,ln2,-inf]。对非零符号掩码做exp再乘符号，结果近似[6,-2,0]。 未教 slogdet 的两个输出以及奇异矩阵的符号和对数返回约定。 [只在指定位置做除法](index.html#ufunc-where)
   当前补充：[用符号和对数读一批矩阵的行列式](index.html#slogdet-sign)。原轮分数保持。
9. **eigvalsh 按指定三角部分读输入** · 0 分。L得到[True,False]，选择后(1,2,2)；U得到[False,True]。三角部分决定重建的对称矩阵。 未讲 eigvalsh、UPLO 与批量特征值形状。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [布尔掩码怎样选行或选值](index.html#mask-axes)
   当前补充：[让 eigvalsh 读取可信的半边矩阵](index.html#eigvalsh-triangle)。原轮分数保持。
10. **一批矩阵按相同整数指数合组** · 0 分。matrix_power(a,powers)抛TypeError，指数要求标量。按unique分组筛选，逐组求幂后写回，结果(3,2,2)，三个矩阵依次为[[1,2],[0,1]]、[[0,1],[1,0]]、[[1,0],[2,1]]。 未讲 matrix_power 支持批矩阵与每次仅接受一个整数指数。 [统计每种标签并恢复原顺序](index.html#unique) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
   当前补充：[按指数分批计算矩阵幂后写回](index.html#matrix-power-groups)。原轮分数保持。

### 第 26 轮 · 跨操作场景与 NumPy 规则组合

原题第 8 题已去重，以下为替换后的有效题。

1. **排序后查有无精确编号** · 1 分。先用 o=argsort(codes) 同步排列 codes[o] 及读数，再对已排序编号 searchsorted。排除插入末尾的下标，核对候选键相等后取值，结果[300,-1,-1,100,-1]。题面只要求searchsorted，直接使用已排序数组可解。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [查找有序数组的插入位置](index.html#searchsorted) · [用布尔数组按条件筛选](index.html#mask-select)
2. **交叉选区后按行上限写回** · 1 分。ix_生成两行两列并保存原选区。用where(block>cap[:,None],cap[:,None],block)算上限后写入a[ix_]，得[[5,10,5],[6,11,3],[2,12,2]]。新判断是选区支持按行广播。 [行列下标配对与交叉取值](index.html#index-pairs) · [给每行加不同偏移](index.html#broadcast-rows) · [用 where 查找位置和选择值](index.html#where) · [按重复下标累加每一笔](index.html#add-at)
3. **受控除法后排除哨兵再筛行** · 1 分。valid=[True,False,False,True]，ratio=[2,-1,-1,0]。找有效且≤1必须用valid复筛，命中[3]。 [筛选可用的有限读数](index.html#nan-finite-mask) · [组合两个筛选条件](index.html#mask-combine) · [只在指定位置做除法](index.html#ufunc-where) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
4. **有符号差值再按幅度筛选** · 1 分。先将两输入转int16后相减为[-245,245,-10]，绝对值筛出下标[0,1]，报告[-245,245]。用uint8直接相减会出现[11,245,246]。 [无符号读数的差值为何变成正数](index.html#diff-dtype) · [用不同范数度量向量](index.html#vector-norm) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
5. **逐字段解析大整数编号并兼容单行** · 1 分。用genfromtxt按dtype=[(device,u8),(reading,f8)]直接读，reshape(-1)把单条记录也展开成一维；按device值筛reading得到[2.5]。两种输入已实测。默认浮点读取会把相邻的两个编号混在一起。 [将带表头的文本读成结构化记录](index.html#genfromtxt-names) · [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [相同的值换一种形状](index.html#reshape) · [用布尔数组按条件筛选](index.html#mask-select)
6. **通过切片修正本机 .npy 映射列** · 1 分。本机 np.load(path,mmap_mode="r+") 后对 column=table[:,1] 使用column[column<0]=0，table.flush()，重新加载就读到修改。浏览器已知flush限制单列记录。 [修改切片会影响原数组吗](index.html#view-copy) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment) · [映射数据写入是否会保存到文件](index.html#mmap-modes)
7. **每批生成自己的排列并带上标签** · 1 分。对每一批单独生成 rng.permutation(4)。同一批的x[i]和y[i]共享该排列，两组结果各用stack恢复批轴。输出(2,4,3)与(2,4)。题面没有限定禁止按批循环。 [用同一随机排列同步重排关联数组](index.html#shuffle-pairs) · [用新轴保存批次](index.html#stack)
8. **矩阵批次内按位置和阈值选点对** · 1 分。令ids=arange(n)，上三角掩码为ids[:,None]<ids，与a>=0合并。对掩码nonzero再column_stack可得[[0,0,2],[0,1,2],[1,0,2]]，直接布尔取值[0,4,2]。该解保留真实零并排除对角。 [两组数两两组合成表](index.html#broadcast-grid) · [组合两个筛选条件](index.html#mask-combine) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [用最小二乘拟合直线](index.html#least-squares) · [布尔掩码怎样选行或选值](index.html#mask-axes)
9. **按 histogram 的末端约定逐值分箱** · 1 分。可以对有效值求searchsorted(edges,x,side=right)-1并限制到最后一箱。bin_id=[-1,0,1,1,2,2,-1]，bincount=[1,2,2]。先过滤范围才能只把最后端点夹回末箱。 [查找有序数组的插入位置](index.html#searchsorted) · [直方图的末箱包含右端点](index.html#histogram-counts) · [范围截断与删除越界记录不同](index.html#clip-filter) · [按非负整数分组做计数或求和](index.html#bincount-groups)
10. **把F顺序位置恢复为翻转前坐标** · 1 分。hits=[1,2,5]。F顺序中行先变化，所以行=hits%2，翻转后列=hits//2，原列=2-翻转后列，得到[[1,2],[0,1],[1,0]]。题面允许用商和余数替代unravel_index。 [按行或按列遍历后摊平](index.html#layout-orders) · [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [负数整除与余数的方向](index.html#floor-modulo) · [用区间取一段](index.html#slicing)

### 第 27 轮 · 批量读数、文件与线代的规则核对

原题第 2、3、6、10 题已去重，以下为替换后的有效题。

1. **相邻与分隔的索引如何改变后继取值** · 1 分。p=(3,2)，p[:,1]读同一组时间和通道在三台设备的[19,39,59]。q=(2,4)，q[:,1]读一个时段在两组索引对上的[5,49]。 [行列下标配对与交叉取值](index.html#index-pairs) · [切片隔开两个高级索引时，结果轴怎样排列](index.html#advanced-index-axis-order) · [分别选择行与列](index.html#two-axis-index)
2. **报文尾标记与 frombuffer 的读取边界** · 0 分。初始[258,772]。最后live=[261,2571]且snapshot=[258,772]，字节为AA 01 05 0A 0B 55。偏移后剩5字节，count=-1要求读全，与双字节宽度冲突，报ValueError。 未讲 frombuffer 的 offset 和 count 单位、缓冲共享、count=-1 的整除限制。 [用 dtype 视图按字节读同一段数据](index.html#view-dtype) · [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame)。原轮分数保持。
3. **经过的分钟与跨日数量** · 0 分。elapsed为timedelta64[m]的[10,70,NaT]，day_diff为timedelta64[D]的[1,0,NaT]。isnat定位第三项，达到30分钟的只有第二项。 未教 datetime64 与 timedelta64 的作差和单位转换，以及 NaT/isnat。 [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[分清经过时间与跨过的日期](index.html#datetime-duration)。原轮分数保持。
4. **扩张结果后创建可写目标** · 1 分。广播相加给(2,3)的[[12,22,32],[15,25,35]]。a的原形状不能原地写入，抛ValueError。先 broadcast_to 到目标尺寸再复制，给新数组原地加 b。 [两组数两两组合成表](index.html#broadcast-grid) · [普通广播能扩张结果，原地赋值要能写回](index.html#inplace-broadcast) · [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [修改切片会影响原数组吗](index.html#view-copy)
5. **用最小初值并保留是否有效的标记** · 1 分。初值0时每批结果为0。int16最小值作初值时peak=[-2,-32768,-32768]，has_reading=[True,False,True]；第三批确有合法最小值。 [带条件求最大值时怎样选 initial](index.html#masked-max) · [转换类型并核对取值范围](index.html#astype-range) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
6. **按右插入点找到最近已生效配置** · 1 分。pos=[-1,0,0,1,2,2]。只用非负下标读取，结果[-1,2,2,4,3,3]。下标-1会读最后一个，空配置时全部pos=-1所以全保留填充值。 [查找有序数组的插入位置](index.html#searchsorted) · [用位置取一个值](index.html#index-first) · [用布尔数组按条件筛选](index.html#mask-select)
7. **对象成员是在访问时被拒绝** · 0 分。打开归档成功，count能读取int32[3,8]，取label时才抛ValueError。改存定宽Unicode U5后，不开pickle也可读出两个成员。 未教 NpzFile 的惰性成员读取、对象成员何时需要 pickle，以及整份归档内安全和受限成员的区别。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [查看普通字符串数组的固定长度](index.html#unicode-width)
   当前补充：[判断 NPZ 的对象成员何时需要 pickle](index.html#npz-object-members)。原轮分数保持。
8. **整列随机排列对照各行独立排列** · 0 分。permutation沿列轴用整列共同排列，差必为[100,100,100]。permuted沿该轴各行独立，只有同序时差才全100。 未教 Generator.permuted 的逐切片独立重排，以及它和按轴置换整体的差异。 [随机重排时保留原数组](index.html#permutation-shuffle) · [用同一随机排列同步重排关联数组](index.html#shuffle-pairs)
   当前补充：[区分整列共用排列与每行单独排列](index.html#permuted-axis)。原轮分数保持。
9. **批次点积是逐批还是跨批对应** · 1 分。@ 返回(2,1,1)，指定元素为[4,7]。dot保留双方批轴，shape=(2,1,2,1)，指定表为[[4,6],[5,7]]。 [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [批量输入时 dot 和矩阵乘法的轴规则不同](index.html#dot-or-matmul)
10. **上下三角输入不一致时的 Cholesky 行为** · 0 分。两次均成功。L@L.T还原[[4,0],[0,5]]，U.T@U还原[[4,2],[2,5]]。仅下半有效时用默认分解。 冻结课件未讲 upper 还决定读取输入的哪一侧，且例程不会检查两个三角是否一致。 [逐批核对上三角或下三角 Cholesky 因子](index.html#cholesky-batch-upper)
   当前补充：[逐批核对上三角或下三角 Cholesky 因子](index.html#cholesky-batch-upper)。原轮分数保持。

### 第 28 轮 · 记录整理、文件和矩阵接口

原题第 3、4、7、8、9、10 题已去重，以下为替换后的有效题。

1. **从报文读取原生字节序的快照** · 0 分。最初[258,3]。live最终[260,513]，snapshot仍为[258,3]，报文[170,1,4,2,1]。bytes构造的视图不可写。 冻结课件未讲 frombuffer 的 offset/count、对 bytearray 或 bytes 的共享与写权限。 [用 dtype 视图按字节读同一段数据](index.html#view-dtype) · [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame)。原轮分数保持。
2. **对重复的二维坐标累加** · 1 分。普通坐标+=得到[[4,2],[1,5]]。从原始库存重新开始，将(row,col)换成C顺序扁平下标 row*2+col；对共享的 reshape(-1) 用add.at，得到[[4,3],[1,5]]，已实跑。 [行列下标配对与交叉取值](index.html#index-pairs) · [按重复下标累加每一笔](index.html#add-at) · [相同的值换一种形状](index.html#reshape)
3. **按每行各自的列位置读写** · 1 分。用r=arange(2)[:,None]与slots配对，stock[r,slots]读出[[8,9],[5,6]]。对原数组对应索引赋counts后得到[[90,1,80,2],[50,7,4,60]]。题面允许用配对索引。 [行列下标配对与交叉取值](index.html#index-pairs) · [按重复下标累加每一笔](index.html#add-at)
4. **空批次最低值与重复起点** · 1 分。直接 minimum.reduceat 给[4,9,1]。删掉空批起点得到[0,2]，最小值[4,1]按非空掩码放回，得到[4.,nan,1.]。 [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments) · [用布尔数组按条件筛选](index.html#mask-select) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
5. **有限读数均值时先拓宽再累加** · 1 分。计数为[2,0,2]。先转float64，按isfinite掩码求每行和，预填NaN后只对非零计数做除法，得[8388608.5,nan,4.0]。nanmean会保留无穷，不能替代。 [筛选可用的有限读数](index.html#nan-finite-mask) · [数值变大后，加一可能被舍入掉](index.html#float32-spacing) · [对有限值求和时直接使用 where](index.html#masked-sum) · [只在指定位置做除法](index.html#ufunc-where)
6. **每个 SKU 取最后生效且最后到达的记录** · 1 分。lexsort以SKU为主、tick次序，同键保持到达顺序。沿排序结果取各组末项得到[(A,3,2),(B,4,2)]。结构化sort还比qty，B会变成8。 [按站点分组并稳定排列组内分数](index.html#lexsort-keys) · [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [控制结构化记录排序时的比较键](index.html#structured-sort)
7. **任选列时遇到行尾字段缺失** · 0 分。usecols=(2,1)读得(3,2)的[[5,2],[4,0],[3,3]]。改读列3时第二行缺列，loadtxt报ValueError。 未讲 loadtxt 在使用 usecols 时允许原始行宽不同，但每行必须存在所选各列。 [只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols)
   当前补充：[只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols)。原轮分数保持。
8. **泊松参数数组的输出形状** · 0 分。省略size得(2,)，首项恒为0。size=(4,2)得到四行，每行首项恒为0。size=4不能接收长度2的lam，报ValueError。 未讲 Generator.poisson 的 lam 参数、零均值和省略 size 时的形状。 [用数组指定均匀采样的上下界](index.html#uniform-bounds)
   当前补充：[让泊松参数按列或按行生成计数](index.html#poisson-size)。原轮分数保持。
9. **每台设备的矩阵 Frobenius 范数** · 0 分。norm(error,ord="fro",axis=(-2,-1))为[5,13]，设备均超标。只给axis=-1时结果变为[[3,4],[0,13]]。 未教 norm 的轴元组按矩阵解释与 ord="fro" 的求法。 [用不同范数度量向量](index.html#vector-norm) · [逐行归一化时防止广播悄悄改了列](index.html#row-normalization)
   当前补充：[按批次计算整张矩阵的 Frobenius 范数](index.html#matrix-frobenius)。原轮分数保持。
10. **用 slogdet 比极大绝对值** · 1 分。slogdet给符号-1与1，logabs约921.034和460.517。直接比较两个对数，第一项绝对值更大；不取exp以避免先生成溢出的行列式。 [用符号和对数读一批矩阵的行列式](index.html#slogdet-sign)

### 第 29 轮 · 数据轴和数值工作流迁移

原题第 2、4、5、6、7、8 题已去重，以下为替换后的有效题。

1. **moveaxis 后选到的是原通道** · 0 分。两结果形状都是(2,2,3)。a[1,0]=[6,8,10]保持同一通道；b[1,0]=[6,7,8]混入不同通道。 题面指定调用 moveaxis，冻结课件只教 transpose/swapaxes，没有讲 moveaxis 的调用及索引归一化。 [相同的值换一种形状](index.html#reshape) · [只交换两个轴后再展开](index.html#swapaxes-reshape)
   当前补充：[移动一条轴时保持其他轴的相对顺序](index.html#moveaxis)。原轮分数保持。
2. **差分对齐到时刻区间的右端** · 1 分。默认diff按最后的通道轴得[[40],[30],[15],[-5]]。沿0轴先做差，用diff(t)[:,None]除每个区间，得到三行[2.,-3.]，标为t[1:]=[2,5,9]。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [给每行加不同偏移](index.html#broadcast-rows) · [用区间取一段](index.html#slicing)
3. **即使无小数也会被 safe 转换拒绝** · 0 分。用有限掩码与逐项整值检查得到[3,0]并可显式astype到int64；casting="safe"按dtype拒绝浮点转整数，抛TypeError。 未讲 astype 的 casting="safe" 不依据各实际元素值，以及对浮点转整数的异常。 [筛选可用的有限读数](index.html#nan-finite-mask) · [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[转换类型并核对取值范围](index.html#astype-range)。原轮分数保持。
4. **压缩到 float32 后再舍入** · 1 分。先round为[-2,2,2,3]；先存float32时最后一项进入2.5的相邻舍入区间，随后也按中点取偶数，结果[-2,2,2,2]。再拓宽仍是这个值。 [数值变大后，加一可能被舍入掉](index.html#float32-spacing) · [取最近整数时，中点取偶数](index.html#round-ties) · [转换类型并核对取值范围](index.html#astype-range)
5. **精确查找时排除尾部并确认重复键** · 1 分。pos=[3,1,3,4,0,1]，合法候选中再核对键值。side=left挑最先的4，原查询次序保留，输出[70,41,41]。 [查找有序数组的插入位置](index.html#searchsorted) · [用布尔数组按条件筛选](index.html#mask-select)
6. **窗口视图的形状与多处同步更新** · 0 分。窗口shape=(2,2,2)，w[0,1]=[1,3]，写x[1,0]后w[0,0,1]与w[1,0,0]均为20。写前copy可保留旧值。 未讲 sliding_window_view 缩短原轴、把窗口轴加至末尾、默认只读且窗口地址复用。 [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[查看重叠的窗口如何读取同一位置](index.html#sliding-window-view)。原轮分数保持。
7. **CSV 单行或单列都因默认而变一维** · 1 分。默认两个shape为(3,)。ndmin=2分别是(3,1)与(1,3)，逐行结果[1,2,3]和[6]。原来的数据方向需要在加载时保持。 [读取带表头的数值文本](index.html#loadtxt) · [单行输入也保留行列轴](index.html#loadtxt-ndmin) · [用 axis 选择合计方向](index.html#sum-axis)
8. **随机整数行范围含相同上下界** · 1 分。用lo[:,None]、hi[:,None]和size=(3,4)、endpoint=True。首行只能是0。未经升维的(3,)与(3,4)的尾轴不匹配而失败。 [每列用不同的随机整数范围](index.html#integers-per-column) · [给每行加不同偏移](index.html#broadcast-rows) · [用生成器模拟掷骰子](index.html#random-generator)
9. **批矩阵与批向量分别相乘** · 1 分。直接相乘(2,2,2)，将两行右操作数看成共享矩阵。v[...,None]变成(2,2,1)后逐批做乘法并取唯一末列，得[[11,4],[10,23]]。 [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [插入一个长度为 1 的轴](index.html#axis-insert) · [分别选择行与列](index.html#two-axis-index)
10. **QR 的精简和完整因子投影** · 0 分。reduced=(3,2)，complete=(3,3)。前者q@(q.T@y)得到约[3,3,9]，完整q的全列给回y。检查可用allclose。 未教 QR 的 mode、Q 的形状、列空间及投影操作。 [预测矩阵与向量相乘的形状](index.html#matmul-shapes) · [按容差比较浮点数](index.html#float-isclose)
   当前补充：[使用精简 QR 取向量在原列空间中的分量](index.html#qr-projection)。原轮分数保持。

### 第 30 轮 · 多维数据及跨阶段 NumPy 接口

原题第 1、3、5、8 题已去重，以下为替换后的有效题。

1. **linspace 的区间数组和新轴** · 0 分。endpoint=False，axis=1给(2,3)的[[0,2,4],[10,14,18]]。省略axis把采样轴放在0，得(3,2)的[[0,10],[2,14],[4,18]]。 未教 linspace 的数组端点以及默认axis=0和显式axis所放的采样轴。 [固定点数并包含端点](index.html#linspace)
   当前补充：[按多个区间生成同样数量的采样点](index.html#linspace-array-axis)。原轮分数保持。
2. **先调换轴再把通道展开为行** · 1 分。a.swapaxes(1,2).reshape(4,3) 的四行是[0,2,4]、[1,3,5]、[6,8,10]、[7,9,11]。这种写法先把时间留在末轴，再合并批次和通道。 [只交换两个轴后再展开](index.html#swapaxes-reshape) · [相同的值换一种形状](index.html#reshape)
3. **沿每个中心取跨边界窗口** · 1 分。生成每个中心的三个相对下标。可逐个中心用take(axis=1,mode="wrap")取值，将列表stack(axis=0).swapaxes(0,1)。输出为[[[14,10,11],[13,14,10]],[[24,20,21],[23,24,20]]]。clip使首窗[10,10,11]。 [用 take 明确指定越界下标的处理方式](index.html#take-modes) · [两组数两两组合成表](index.html#broadcast-grid) · [用新轴保存批次](index.html#stack) · [只交换两个轴后再展开](index.html#swapaxes-reshape)
4. **按参考值容差逐字段验收一整行** · 1 分。按题面参数得[False,True,False]。交换参考方后得[False,True,True]，只改变第三行。equal_nan让第二行缺失对通过。 [按容差比较浮点数](index.html#float-isclose) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
5. **按位置查询剩余时段的峰值** · 1 分。把readings[:,None,:]广播为(设备,开始位置,候选位置)，用候选位置>=开始位置的二维掩码在末轴做max，initial用整型下界。得到[[5,4,4,2],[3,3,2,1]]，代码无循环。此解是平方规模的逻辑比较，题面未指定接口或复杂度。 [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [两组数两两组合成表](index.html#broadcast-grid) · [带条件求最大值时怎样选 initial](index.html#masked-max) · [转换类型并核对取值范围](index.html#astype-range)
6. **每组选择最高两位并稳定处理同分** · 1 分。每行用argsort(-scores,axis=1,stable=True)后只读前两列，逐行take_along_axis从id取出[[11,12],[48,50]]。不能通过倒转升序索引保留同分输入顺序。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [按站点分组并稳定排列组内分数](index.html#lexsort-keys) · [按每行各自的列下标取值](index.html#take-along-axis)
7. **只读取整数列并保留单行和大编号** · 1 分。loadtxt(...,skiprows=1,usecols=(0,2),dtype=int64,ndmin=2)给[[9007199254740993,7]]。浮点读取把大编号舍入到9007199254740992，不能再恢复。 [只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols) · [读取带表头的数值文本](index.html#loadtxt) · [混用 int64 和 uint64 时查看实际精度](index.html#mixed-int64) · [数值变大后，加一可能被舍入掉](index.html#float32-spacing)
8. **连续写两段npy时从当前游标读取** · 0 分。两次save后seek(0)，两次load依次返回(2,2) int16 与(3,) float32。第二次前再seek(0)就会重读第一段。 未教对同一流可以连续写多份npy，且一次load只消费当前一份，留下游标供后续读取。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary)
   当前补充：[在同一个二进制流里顺序写入数组](index.html#npy-stream-sequence)。原轮分数保持。
9. **令一个模拟的抽样量不污染另一段** · 1 分。从固定根种子的生成器先抽两个子种子，再为两段分别构造各自的default_rng；先选出两子种子与A的样本数无关，B每次都从同一初态生成五项。用此方案实跑run(3)与run(8)的B相同。 [重现连续两次抽样](index.html#random-state) · [用生成器模拟掷骰子](index.html#random-generator)
10. **列满秩拟合和降秩后的实际误差** · 1 分。首次coef约[2.5,2.5]、rank=2、残差和[1.5]。改为相同列后rank=1、residuals为空；回代得到残差平方和约14。 [最小二乘返回的 rank 是数值秩](index.html#lstsq-rank) · [空 residuals 不代表拟合没有误差](index.html#lstsq-residual-info) · [用最小二乘拟合直线](index.html#least-squares)

### 第 31 轮 · 设备读数、筛选与区间归约

原题第 2、3、10 题已去重，以下为替换后的有效题。

1. **定宽字段在分组前已截断** · 1 分。U2保存S0、S0、T0，去重及计数为[S0,T0]与[2,1]。转为U3只加容量，需要用原始编号重建。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [查看普通字符串数组的固定长度](index.html#unicode-width) · [统计每种标签并恢复原顺序](index.html#unique)
2. **用上一班末值起算变化** · 1 分。delta=[[1,3,-1],[4,-1,4]]；坐标[[0,1],[1,0],[1,2]]。prepend=0额外触发[0,0]。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [分别选择行与列](index.html#two-axis-index) · [找出所有并列最大值的坐标](index.html#max-coordinates)
3. **短条件 compress 的截断行为** · 0 分。两项条件只考虑前两列，选出(2,1)的[[11],[21]]。以True补齐到四列后得到(2,3)的[[11,13,14],[21,23,24]]。 未讲 compress 的短条件只覆盖轴的前缀，不能套用不匹配布尔索引的规则。 [布尔掩码怎样选行或选值](index.html#mask-axes)
   当前补充：[短条件只筛选轴的前缀](index.html#compress-axis)。原轮分数保持。
4. **行列双重有效掩码控制除法** · 1 分。passed[:,None]与ref!=0逐位置相与。divide只写有效位置，得[[4,-1,3],[-1,-1,-1]]。普通np.where在原生raise下提前除零。 [给每行加不同偏移](index.html#broadcast-rows) · [两组数两两组合成表](index.html#broadcast-grid) · [组合两个筛选条件](index.html#mask-combine) · [where 选择结果前会先算好参数](index.html#where-eager) · [只在指定位置做除法](index.html#ufunc-where)
5. **同时聚合天和采样点的有效极值** · 1 分。已实跑的另一解：把传感器移到首轴并展平另外两轴，取按行掩码max和any。结果[-2,-inf,-4]与[True,False,True]。初值0会得到全0。 [只交换两个轴后再展开](index.html#swapaxes-reshape) · [相同的值换一种形状](index.html#reshape) · [带条件求最大值时怎样选 initial](index.html#masked-max) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
6. **掩码数组保留原行对齐** · 0 分。底层[0,0,7]，mask=[False,True,False]；压缩后[0,7]。结合底层值和掩码才能保留三行对应。 未讲 MaskedArray 的 data、mask、compressed 三种读取接口与压缩行为。 [读入缺失字段并保留位置](index.html#genfromtxt) · [用缺失掩码区分实测零和缺测](index.html#masked-array-input)
   当前补充：[分别读取缺失掩码、底层值和紧凑结果](index.html#masked-array-access)。原轮分数保持。
7. **择最新记录后恢复源序** · 1 分。按设备、负时间和负原下标排序，取组首得到原下标[3,2,4]；再按原下标升序为[2,3,4]，读数[70,51,10]。 [按站点分组并稳定排列组内分数](index.html#lexsort-keys) · [排序时保留原数组还是就地修改](index.html#sort-copy-inplace) · [一次取多个指定位置](index.html#fancy-index)
8. **分档过滤后保留空档** · 1 分。右插位置减1为[-1,0,0,1,2,4]。保留0到3，再bincount(minlength=4)，得[2,1,1,0]。 [查找有序数组的插入位置](index.html#searchsorted) · [按非负整数分组做计数或求和](index.html#bincount-groups)
9. **按行独立无放回并用行内下标取值** · 1 分。逐行choice(3,2,replace=False)再stack与take_along_axis。每两组至少重合一列，单次(2,2)需要四个不同列，报ValueError。 [每组无放回抽样需要独立调用](index.html#choice-batches) · [按每行各自的列下标取值](index.html#take-along-axis)
10. **矩阵整体缩放与秩阈值** · 0 分。matrix_rank(cal,tol=2)为[1,2]，rtol=.125为[1,1]。相对阈值按每个矩阵最大奇异值缩放，恰好等于阈值不计。 未讲 matrix_rank 的 tol 和 rtol 参数、批次形状及严格大于阈值。 [最小二乘返回的 rank 是数值秩](index.html#lstsq-rank)
   当前补充：[对照绝对与相对阈值判断矩阵秩](index.html#matrix-rank-threshold)。原轮分数保持。

### 第 32 轮 · 表示边界、读写条件和对称求解

原题第 2、4、5、10 题已去重，以下为替换后的有效题。

1. **linspace整数dtype的取整方向** · 0 分。a=[-3,-2,0,1,3]，b=[-3,-1,0,1,3]，c=[-3,-2,0,2,3]。中点取偶数应选c。 未讲 linspace 连续采样后直接指定整数 dtype 会向负无穷取整。 [固定点数并包含端点](index.html#linspace) · [取最近整数时，中点取偶数](index.html#round-ties)
   当前补充：[区分整型采样点的三种取整方式](index.html#linspace-integer-rounding)。原轮分数保持。
2. **先差分还是先降精度** · 0 分。先降精度得[0.,2.]，先整数差分得[1.,1.]。nextafter沿正方向的下一float32为16777218。 题面要求用 nextafter，冻结版没有该接口的第二个参数与邻点语义。 [数值变大后，加一可能被舍入掉](index.html#float32-spacing) · [沿指定轴计算相邻记录的变化](index.html#diff-axis)
   当前补充：[用 nextafter 确认降精度后的相邻点](index.html#nextafter-difference)。原轮分数保持。
3. **等长批次和通道造成静默误广播** · 1 分。两者均广播到(2,3,2)。原式第二批首样本[99,201]；batch[:,None,None]+channel正确为[199,201]。 [给每列加不同偏移](index.html#broadcast-columns) · [插入一个长度为 1 的轴](index.html#axis-insert) · [两组数两两组合成表](index.html#broadcast-grid)
4. **delete中的True与保留索引相反** · 0 分。delete(axis=1)去湿度，得[[10,30],[11,31]]；列名取反掩码。直接布尔索引取湿度列。delete无axis会按展平数组操作，掩码不匹配报错。 未教 np.delete(axis=None) 的展平语义，以及 bool True 删除，与布尔索引相反。 [布尔掩码怎样选行或选值](index.html#mask-axes) · [按行或按列遍历后摊平](index.html#layout-orders)
   当前补充：[用布尔掩码删除故障列](index.html#delete-mask)。原轮分数保持。
5. **按行打包九位并去掉该行的填充位** · 1 分。沿列补7个零，再reshape为(2,2,8)，8个小端位权成组求和并转uint8得[[129,1],[2,0]]。用字节整除各位权再取模2，按行取前9位。已实跑，整流取18位保留了第一行补位，缺第二行有效位。 [给数组边缘补上固定值](index.html#pad-constant) · [相同的值换一种形状](index.html#reshape) · [给每列加不同偏移](index.html#broadcast-columns) · [用 axis 选择合计方向](index.html#sum-axis) · [负数整除与余数的方向](index.html#floor-modulo)
6. **用观测值达到规定经验覆盖率** · 0 分。linear的80%阈值约52，仅3/4达标；inverted_cdf给100，4/4。75%该方法给20，<=是3/4，<仅1/4。 未教 inverted_cdf 取达到覆盖率的离散实测值。 [分位数可以位于两个观测值之间](index.html#quantile-linear)
   当前补充：[用观测值选择满足覆盖率的阈值](index.html#quantile-observed)。原轮分数保持。
7. **上报nan与没有上报的字段** · 0 分。A空字段带掩码，B文本nan无掩码但非有限，C有限。须联合缺失掩码和底层数值，不可只用isfinite。 未讲结构化掩码列的 data 与 getmaskarray，以及本配置下显式 nan 与空字段的掩码区别。 [读入缺失字段并保留位置](index.html#genfromtxt) · [用缺失掩码区分实测零和缺测](index.html#masked-array-input) · [筛选可用的有限读数](index.html#nan-finite-mask)
   当前补充：[分别读取缺失掩码、底层值和紧凑结果](index.html#masked-array-access)。原轮分数保持。
8. **报文整除只检查元素对齐** · 1 分。修改前[258,-2]，写后live=[514,-2]，独立快照不变。多1字节报错，多2字节可合法读入第三个值，所以协议长度和报头需单独检查。 [从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame)
9. **按批次编号生成自己的可复现样本** · 1 分。为每批用default_rng(2026+batch_id)，同一编号始终使用同一初态。在每批单独抽2，换批次调用顺序不影响结果。单次(2,2)要求四个不同值而失败。已验证不需SeedSequence。 [重现连续两次抽样](index.html#random-state) · [每组无放回抽样需要独立调用](index.html#choice-batches)
10. **eigh的上下三角和最小特征向量** · 0 分。下三角特征值约[1,3]，上三角约[0,4]；两次均取v[:,0]作为最小值对应的方向。输入不严格对称应拒绝。 未教指定的 eigh 读取策略与其排序后特征值和列向量的对应。 [让 eigvalsh 读取可信的半边矩阵](index.html#eigvalsh-triangle) · [把 eig 返回的特征值和向量按列对应](index.html#eig-columns)
   当前补充：[用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors)。原轮分数保持。

### 第 33 轮 · 坐标、分组及批量线代的应用

原题第 1、3、5、6、7、8、9 题已去重，以下为替换后的有效题。

1. **累加器宽度决定首次命中** · 1 分。uint16运行和为[[100,180,270,290],[120,180,190,195],[200,200,200,210]]，位置[2,-1,0]；uint8第一组发生回绕，永不到阈值。 [累计值也需要足够宽的类型](index.html#cumsum-dtype) · [用 argmax 找命中位置时先确认存在命中](index.html#first-hit)
2. **有效下标和缺测哨兵分别处理** · 1 分。将-1按掩码换为0后逐行take，再用NaN还原缺测，得[[25,nan,15],[30,80,nan]]。x[:,slots]把同一张二维位置表用于每行，shape=(2,2,3)。 [用二维整数下标选取整行](index.html#integer-index-shape) · [切片隔开两个高级索引时，结果轴怎样排列](index.html#advanced-index-axis-order) · [按每行各自的列下标取值](index.html#take-along-axis) · [用位置取一个值](index.html#index-first) · [用 where 查找位置和选择值](index.html#where)
3. **窗口峰值标记须有独立存储** · 1 分。窗口[[1,4,4],[4,4,5],[4,5,2]]，首次峰值标记[[F,T,F],[F,F,T],[F,T,F]]。同一源x[1]在前两窗需要互相冲突的值，即使开放写权限也不能在共享位址保存两份。 [查看重叠的窗口如何读取同一位置](index.html#sliding-window-view) · [查询最大值的位置](index.html#argmax-axis) · [两组数两两组合成表](index.html#broadcast-grid) · [逐项取较大的值](index.html#ufunc-elementwise)
4. **按通道校准再按空间中心化** · 1 分。广播通道暗电平和增益，曝光升到(2,1,1,1)。把中间空间轴合为一轴，mean/keepdims中心化再reshape。两组空间值分别是[2,1.5,-1]及负值、[1,1.5,-1.5]及负值。 [给每列加不同偏移](index.html#broadcast-columns) · [给每行加不同偏移](index.html#broadcast-rows) · [相同的值换一种形状](index.html#reshape) · [保留聚合后的轴](index.html#keepdims)
5. **select按条件优先级分类** · 0 分。原结果[[-1,-1,-1,2],[1,0,2,0]]；把关注放在告警前会误标80和100。 题面要求 np.select，冻结版未讲条件列表先匹配即优先和默认值。 [筛选可用的有限读数](index.html#nan-finite-mask) · [组合两个筛选条件](index.html#mask-combine)
   当前补充：[按优先级给多种条件赋状态码](index.html#select-priority)。原轮分数保持。
6. **按两轴分箱并按显示行列计数** · 1 分。先过滤任一坐标范围外，分别右插减一，夹回末箱。把iy*3+ix交给bincount，reshape为(2,3)的[[1,0,1],[1,1,1]]。两点(1,10)、(3,20)分别在[1,1]和[1,2]。开放题未要求histogram2d。 [查找有序数组的插入位置](index.html#searchsorted) · [直方图的末箱包含右端点](index.html#histogram-counts) · [范围截断与删除越界记录不同](index.html#clip-filter) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [相同的值换一种形状](index.html#reshape)
7. **CSV保留前导零与已格式化缺测** · 1 分。先将编号和 Python 格式化的浮点字符串组织为同形表，savetxt用%s与无注释表头；文本为id,voltage、007,1.24、042,nan三行。loadtxt按具名dtype读出。已实跑此替代写法。 [写出保留指定小数位的文本](index.html#savetxt) · [查看普通字符串数组的固定长度](index.html#unicode-width) · [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records)
8. **按权重抽选完整样品记录** · 1 分。按初检把不合格权重置0再归一化。抽一概率[2/3,0,0,1/3]。无放回抽2按编号归序后只有101和104两条；抽3报错。 [按行或按列无放回抽样](index.html#random-choice) · [设置候选位置的抽样概率](index.html#weighted-choice) · [用 where 查找位置和选择值](index.html#where)
9. **用对数行列式保留极小阈值** · 1 分。符号[1,-1,1,0]；比较logabs与-410*ln(10)并检查正号，得[True,False,False,False]。直接构造门限与行列式会下溢。 [用符号和对数读一批矩阵的行列式](index.html#slogdet-sign)
10. **从可信上三角恢复主方向** · 1 分。用行列坐标比较生成上三角掩码，对其余位置从转置复制每张表的上半部分。逐张eig，按最大特征值位置取列，然后投影平方。已实跑得[3,4]、[2,4]。题面未指定eigh。 [两组数两两组合成表](index.html#broadcast-grid) · [只交换两个轴后再展开](index.html#swapaxes-reshape) · [用 where 查找位置和选择值](index.html#where) · [把 eig 返回的特征值和向量按列对应](index.html#eig-columns) · [查询最大值的位置](index.html#argmax-axis) · [用 axis 选择合计方向](index.html#sum-axis)

### 第 34 轮 · 构造、编码、表格和随机区间

原题第 8 题已去重，以下为替换后的有效题。

1. **取整后指令位置变少** · 1 分。六点约[-2,-1.2,-.4,.4,1.2,2]，rint后转换得[-2,-1,0,0,1,2]。两个0使指令不能对应不同位置。 [固定点数并包含端点](index.html#linspace) · [取最近整数时，中点取偶数](index.html#round-ties) · [统计每种标签并恢复原顺序](index.html#unique)
2. **抽查快照不随源列更新** · 1 分。步长切片取两列；高级行索引快照[[31,33],[11,13]]。原表第3列更新为[113,123,133]。如果第一次取列用整数数组，更新只作用于副本。 [用区间取一段](index.html#slicing) · [修改切片会影响原数组吗](index.html#view-copy) · [一次取多个指定位置](index.html#fancy-index)
3. **交叉选取后逐设备扣零点** · 1 分。交叉表=[[305,302,300],[104,102,101]]。zero[devices,None]沿列广播，结果[[5,2,0],[4,2,1]]。直接下标两向量长度不兼容。 [行列下标配对与交叉取值](index.html#index-pairs) · [先找出冲突的轴](index.html#broadcast-mismatch) · [给每行加不同偏移](index.html#broadcast-rows)
4. **比率先聚合分母再计算每日值** · 1 分。班次[[.5,nan,.75],[nan,nan,nan],[1,.5,.6]]。每天按行加和保轴后受控除法得到[[4/6],[nan],[.625]]。 [用 axis 选择合计方向](index.html#sum-axis) · [保留聚合后的轴](index.html#keepdims) · [只在指定位置做除法](index.html#ufunc-where)
5. **用模差还原单段脉冲增量** · 1 分。先转int16再差分和对256取模得到[4,4,3,254]。应用十次上限后[4,4,3,nan]。若真实增量绕过一整圈，仅靠两次读数无法区分。 [无符号读数的差值为何变成正数](index.html#diff-dtype) · [负数整除与余数的方向](index.html#floor-modulo) · [在整数运算前扩大范围](index.html#integer-overflow) · [用 where 查找位置和选择值](index.html#where)
6. **五位巡检记录按行编码为字节** · 1 分。可用布尔表按列乘位权2**arange(5)，按行求和保轴并转uint8，得到(2,1)的[[13],[18]]。用字节除各位权取模2即复原原布尔行。开放题没有强制packbits。 [给每列加不同偏移](index.html#broadcast-columns) · [用 axis 选择合计方向](index.html#sum-axis) · [保留聚合后的轴](index.html#keepdims) · [负数整除与余数的方向](index.html#floor-modulo) · [布尔值与数值共用一个 dtype](index.html#bool-numeric)
7. **筛除左右越界的费率位置** · 1 分。idx=[-1,0,0,1,1,2,2,3]，有效范围先筛选，所得[-1,5,5,8,8,11,11,-1]。直接查时负下标读末项、上端下标报错。 [查找有序数组的插入位置](index.html#searchsorted) · [用位置取一个值](index.html#index-first)
8. **混合整数编号和电压的CSV往返** · 0 分。savetxt以结构化输入写%d与%.3f保留9007199254740993。loadtxt按结构dtype读回两条。column_stack会统一float64，第一编号变为9007199254740992。 课件未明示结构化记录可直接传给savetxt的逐字段格式，亦未讲column_stack对两种dtype的统一行为。 [写出保留指定小数位的文本](index.html#savetxt) · [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [混用 int64 和 uint64 时查看实际精度](index.html#mixed-int64)
   当前补充：[按字段保存大整数编号和小数](index.html#savetxt-structured) · [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype)。原轮分数保持。
9. **闭区间让停用整型列固定为零** · 1 分。用整数数组边界和endpoint=True生成(4,3)，可再显式转int16。每列分别[3,5]、[10,12]、[0,0]；默认半开导致第三列空区间，调用失败。 [每列用不同的随机整数范围](index.html#integers-per-column) · [用生成器模拟掷骰子](index.html#random-generator) · [转换类型并核对取值范围](index.html#astype-range)
10. **三角求解成功不能确认对称** · 1 分。默认下半得到[1,3]，上半得到[-1,5]。两边不同，需先按协议比较原矩阵与转置。 [让 eigvalsh 读取可信的半边矩阵](index.html#eigvalsh-triangle) · [交换行轴和列轴](index.html#transpose) · [逐批核对上三角或下三角 Cholesky 因子](index.html#cholesky-batch-upper)

### 第 35 轮 · 计算与输入输出顺序

原题第 1、2、3、4 题已去重，以下为替换后的有效题。

1. **等距采样拼接不重复接缝** · 1 分。输出(2,6)为[0,2,4,6,8,10]、[10,13,16,19,22,25]。要包含终点而不改步长，右段增加到四点且endpoint=True。 [固定点数并包含端点](index.html#linspace) · [按多个区间生成同样数量的采样点](index.html#linspace-array-axis) · [沿已有轴连接数据](index.html#concatenate)
2. **掩码整型和先转dtype再填NaN** · 0 分。totals=[10,被掩码,0]，dtype=int64。直接filled(nan)抛TypeError，先转float64后填得到[10,nan,0]。先填0再转换会合并两种零。 未讲整数 MaskedArray 的 sum、filled按当前dtype检验以及astype保留掩码。 [用缺失掩码区分实测零和缺测](index.html#masked-array-input)
   当前补充：[整型掩码求和后先转换类型再填 NaN](index.html#masked-sum-fill)。原轮分数保持。
3. **滑窗只读但会看到源更新** · 1 分。源[1,20,3,4]；窗口[[1,20,3],[20,3,4]]，更新后复制并改复制的第一窗，快照[[1,99,3],[20,3,4]]。对视图直接写抛ValueError。 [查看重叠的窗口如何读取同一位置](index.html#sliding-window-view) · [将原数组设为只读后，再比较新旧视图](index.html#view-writeable)
4. **广播边界冲突时clip仍成功** · 0 分。clip得到[[3,8],[6,7]]；(1,0)下界7大于上界6。直接比较广播后的lo>hi即可定位。 未教 clip 在某位置下限大于上限时取上限，或两边界广播后才决定冲突。 [给每行加不同偏移](index.html#broadcast-rows) · [两组数两两组合成表](index.html#broadcast-grid) · [找出所有并列最大值的坐标](index.html#max-coordinates)
   当前补充：[裁剪之前检查广播后每组上下界](index.html#clip-bounds)。原轮分数保持。
5. **拼接转换后不同的大整数被去重** · 0 分。concatenate产生float64且两者都变9007199254740992，unique计[2]。先用any查负数再将有符号ID转uint64，保留两个值与两个计数1。 未讲 concatenate 的混合dtype默认使用共同类型，这是题面的触发点。 [混用 int64 和 uint64 时查看实际精度](index.html#mixed-int64) · [统计每种标签并恢复原顺序](index.html#unique)
   当前补充：[为拼接指定能保留整数编号的类型](index.html#concatenate-dtype)。原轮分数保持。
6. **不等样本量的组均值和全体均值** · 1 分。组均值[3,20]，等权平均11.5；应按总和66除以有效个数5，得13.2。全NaN时检查计数为零并显式报错。 [筛选可用的有限读数](index.html#nan-finite-mask) · [NaN 求和与缺失值的计数需要分开](index.html#nansum-missing) · [用返回的权重和合并加权均值](index.html#average-weight-totals)
7. **按读出的列次序导出单行CSV** · 1 分。用usecols=(2,0)、ndmin=2得到[[3.5,17.0]]。写出score,id换行、3.5,17换行。表头和fmt顺序以新列顺序为准。 [只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols) · [写出保留指定小数位的文本](index.html#savetxt)
8. **空字段与短行不同** · 0 分。2,保留第二字段，被掩码，第三行实测零仍参与，均值5。2少整列，默认 invalid_raise=True 报ValueError。 未讲 genfromtxt 的短行列数检查和默认 invalid_raise；它与空字段分属不同情况。 [读入缺失字段并保留位置](index.html#genfromtxt) · [用缺失掩码区分实测零和缺测](index.html#masked-array-input)
   当前补充：[读入缺失字段并保留位置](index.html#genfromtxt)。原轮分数保持。
9. **权重筛选后先归一化再核对候选数** · 1 分。原p总和3/7非法。先按同一掩码选ID和权重，归一化为[1/3,0,2/3]，抽2只得10、30。抽3前应发现只有两个正权重并拒绝。 [用布尔数组按条件筛选](index.html#mask-select) · [用同一组索引重排姓名和分数](index.html#argsort-stable) · [设置候选位置的抽样概率](index.html#weighted-choice)
10. **把系数按正确方向用于批量测点** · 1 分。raw@weights.T得到(2,2,2)：[[[7,8],[3,6]],[[7,1],[7,9]]]。raw@weights收缩3和2不兼容，报错。 [交换行轴和列轴](index.html#transpose) · [区分逐元素乘法和矩阵乘法](index.html#multiply-matmul) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul)

### 第 36 轮 · 观测表的形状、校验与采样

原题第 3、5、6、7 题已去重，以下为替换后的有效题。

1. **整数刻度与生成步长** · 0 分。ticks=[-3,-2,-1,0]，step=1.25，diff=[1,1,1]。步长来自原浮点网格，后续向下取整改变了输出间隔。 冻结版未教 retstep=True 的双输出及步长不受整数转换影响。 [按多个区间生成同样数量的采样点](index.html#linspace-array-axis) · [区分整型采样点的三种取整方式](index.html#linspace-integer-rounding)
   当前补充：[区分整型采样点的三种取整方式](index.html#linspace-integer-rounding)。原轮分数保持。
2. **时间轴补齐后构造设备轴** · 1 分。直接stack抛ValueError。给B的行轴前端补一行-1，再stack(axis=1)，形状(3,2,2)，B第二通道[-1,21,23]。 [给数组边缘补上固定值](index.html#pad-constant) · [用新轴保存批次](index.html#stack) · [只交换两个轴后再展开](index.html#swapaxes-reshape)
3. **place按命中次序，putmask按原位置** · 0 分。a=[[10,100,200],[20,30,100]]，b=[[10,200,100],[20,30,200]]，p和q都是None。补值循环分别使用命中位次和整个扁平下标。 未讲 place、putmask 的循环补值对齐以及原地返回None。 [布尔掩码怎样选行或选值](index.html#mask-axes)
   当前补充：[按筛选命中次序或扁平位置循环补值](index.html#place-putmask)。原轮分数保持。
4. **按行选择通道，使用同一索引取增益** · 1 分。校准[[30,5],[20,120],[200,200]]，超过阈值[[T,F],[F,T],[T,T]]。x[:,idx]跨每个时间点重用整个索引表，shape=(3,3,2)。 [按每行各自的列下标取值](index.html#take-along-axis) · [切片隔开两个高级索引时，结果轴怎样排列](index.html#advanced-index-axis-order) · [用二维整数下标选取整行](index.html#integer-index-shape) · [一次取多个指定位置](index.html#fancy-index) · [给每行加不同偏移](index.html#broadcast-rows)
5. **非零真值统计与有效变化** · 1 分。直接计数[3,2]。NaN和无穷均为非零真值，正负零为假。isfinite后按行数有效项得[2,4]，与非零条件相与得[1,2]。 [沿轴统计满足条件的位置](index.html#count-nonzero) · [筛选可用的有限读数](index.html#nan-finite-mask) · [有 NaN 时不能按实数逻辑交换条件](index.html#nan-comparisons) · [组合两个筛选条件](index.html#mask-combine)
6. **rint的舍入结果不能直接放进整数out** · 1 分。astype给[-3,-2,2,3]。rint的浮点结果写入int16 out触发TypeError。先rint再转类型得[-4,-2,2,4]。 [取最近整数时，中点取偶数](index.html#round-ties) · [用 out 复用结果数组](index.html#ufunc-out) · [数学结果是整数也不能决定输出 dtype](index.html#sqrt-output-type)
7. **用最后生效记录并检查有效期** · 1 分。pos=[2,-1,3,0,2,3]，排除负位置后再检查时间差<=2，得[25,-1,-1,10,25,30]。重复生效时刻取最后一个，相差两格仍有效。 [查找有序数组的插入位置](index.html#searchsorted) · [用位置取一个值](index.html#index-first) · [用布尔数组按条件筛选](index.html#mask-select) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
8. **单条缺测记录保留两个轴** · 0 分。genfromtxt(usemask=True,ndmin=2)给(1,3)，掩码[[F,F,T]]；填nan后[[0,0,nan]]。原生loadtxt即使ndmin=2也会因空字段报ValueError。 冻结版没有直接讲 loadtxt 对空数值字段的报错，ndmin 只影响形状。 [缺失值读取也可以保留单行轴](index.html#genfromtxt-single-row) · [用缺失掩码区分实测零和缺测](index.html#masked-array-input)
   当前补充：[读取带表头的数值文本](index.html#loadtxt) · [读入缺失字段并保留位置](index.html#genfromtxt)。原轮分数保持。
9. **两组互斥抽样且组内恢复时间** · 1 分。同一随机排列切成两组，各组排序后同步索引x和labels。permuted沿axis=0分别打乱两列，不能保证配对。 [用同一随机排列同步重排关联数组](index.html#shuffle-pairs) · [排序时保留原数组还是就地修改](index.html#sort-copy-inplace) · [区分整列共用排列与每行单独排列](index.html#permuted-axis)
10. **一个特征方向重建两路读数** · 1 分。按列做样本协方差得[[1,1],[1,1]]，eigh的值[0,2]。选末列投影再映回，加上原均值后allclose为真，符号翻转不会改变结果。 [cov的变量轴与返回矩阵](index.html#covariance-columns) · [用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors) · [使用精简 QR 取向量在原列空间中的分量](index.html#qr-projection)

### 第 37 轮 · 参考位置、字段类型与矩阵分解

原题第 1、3、5、6、7、9 题已去重，以下为替换后的有效题。

1. **矩形对角掩码选择备用探头** · 1 分。mask=[[F,F,T,F],[F,F,F,T],[F,F,F,F]]，按探头轴乘掩码后求和得[[2,7,0],[14,19,0]]。 [按行列尺寸生成对角线数组](index.html#eye-offset) · [给每列加不同偏移](index.html#broadcast-columns) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [用 axis 选择合计方向](index.html#sum-axis)
2. **按日转换和有效期窗口** · 1 分。age为timedelta64[D]，[2,NaT,-1,3]。缺失仅第二条；有效第一、四条。用日期转换后作差，再以0～3天比较并排除NaT。 [分清经过时间与跨过的日期](index.html#datetime-duration)
3. **短条件只覆盖前缀，普通布尔索引报错** · 1 分。compress得[[10],[11]]、shape=(2,1)。x[:,mask]抛IndexError，可暴露输入少一列。 [短条件只筛选轴的前缀](index.html#compress-axis) · [布尔掩码怎样选行或选值](index.html#mask-axes)
4. **为每条坐标轴设置不同越界方式** · 0 分。ravel_multi_index(mode=(clip,wrap))给[2,3,4]，取值[12,20,21]。默认模式因越界抛ValueError。 冻结版没有 ravel_multi_index 及逐轴 mode 参数，不能借 take 推断其默认异常。 [用 take 明确指定越界下标的处理方式](index.html#take-modes) · [按行或按列遍历后摊平](index.html#layout-orders)
   当前补充：[把多轴坐标映成扁平下标](index.html#ravel-multi-index-modes)。原轮分数保持。
5. **最大前缀值遇到NaN时的传播** · 0 分。fmax.accumulate为[[nan,7,7,7],[2,2,8,8]]。maximum.accumulate在遇到NaN后后续前缀都被污染。 题面明确问 maximum.accumulate 的结果，冻结版只教reduce和加法累计，未讲ufunc的accumulate方法。 [逐项选较大值时怎样处理 NaN](index.html#nan-maximum)
   当前补充：[从含缺测数据的前缀取峰值](index.html#fmax-prefix)。原轮分数保持。
6. **np.nan_to_num直接作用于视图** · 0 分。本机返回对象就是reading，原第2列变[-999,100,-100,120]，设备号不动。 未讲 nan_to_num(copy=False) 的允许原地修正、对象身份及可写要求。 [分别替换 NaN 与正负无穷](index.html#nan-to-num) · [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[用可写读数视图就地替换非有限值](index.html#nan-to-num-view)。原轮分数保持。
7. **保留大编号与浮点率的独立字段** · 1 分。column_stack产生float64，两条ID都变为2**53。创建结构化数组后分别写id与rate即可保留原两种类型。 [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype) · [按字段保存大整数编号和小数](index.html#savetxt-structured) · [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [字段视图可以修改原记录](index.html#structured-field-view)
8. **两列读数保留缺失掩码再导出** · 1 分。掩码[[F,F],[T,F]]，filled(-1)为[[0,12],[-1,9]]。实测0不参与缺测替换。 [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols) · [用缺失掩码区分实测零和缺测](index.html#masked-array-input) · [分别读取缺失掩码、底层值和紧凑结果](index.html#masked-array-access) · [整型掩码求和后先转换类型再填 NaN](index.html#masked-sum-fill)
9. **按商品总数给唯一候选权重** · 1 分。直接按库存位置可重复获得A。unique得A/B/C的[3,1,2]，按这些数归一化从类别抽选。已抽到C时其余权重重新归一化，A的概率3/4。 [统计每种标签并恢复原顺序](index.html#unique) · [按行或按列无放回抽样](index.html#random-choice) · [设置候选位置的抽样概率](index.html#weighted-choice)
10. **缩减SVD批量取第一项** · 0 分。u,s,vh形状(2,3,2)、(2,2)、(2,2,2)。首列缩放再乘首行，分别保留4在第一列和3在第二列的两张截断表。 冻结SVD课节只讲2D输入，未教 svd 如何保留批轴以及奇异值与两个因子的批次对齐。 [从 SVD 的三个返回值重建矩形矩阵](index.html#svd-shapes) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul)
   当前补充：[保留各批次自己的首个 SVD 分量](index.html#svd-batch-truncate)。原轮分数保持。

### 第 38 轮 · 批处理中的前缀归约、坐标与记录

原题第 3、5、6、7 题已去重，以下为替换后的有效题。

1. **定宽与变长字符串的赋值差异** · 0 分。fixed=[N,SS]、itemsize=8；variable=[N,SSE]。固定U2截断，StringDType可变长。 未教 np.dtypes.StringDType 与定宽数组的差异。 [查看普通字符串数组的固定长度](index.html#unicode-width) · [数组中的元素是什么类型](index.html#array-dtype)
   当前补充：[在定宽和可变长字符串之间选择](index.html#variable-strings)。原轮分数保持。
2. **保留横纵坐标轴及末轴字段** · 1 分。用 broadcast_to 把 x[:,None] 和 y 分别扩展到(3,2)，stack(axis=-1)得(3,2,2)。grid[1,0]=[5,10]，grid[:,1]=[[2,20],[5,20],[8,20]]，已实跑此可用替代解法。 [两组数两两组合成表](index.html#broadcast-grid) · [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [用新轴保存批次](index.html#stack)
3. **按数量复制记录并恢复原行号** · 0 分。repeat给[[8,80],[8,80],[7,70]]，同形也不逐行对应。对arange(3)沿同一规则重复，得[0,0,2]。 冻结版未讲 repeat 可对每项指定次数，指定轴后复制整行及0次跳过。 [从起点按步长生成整数](index.html#arange) · [形状、维数和元素数](index.html#shape)
   当前补充：[按次数展开记录和对应下标](index.html#repeat-counts)。原轮分数保持。
4. **正确偏移落在批次与通道上** · 1 分。raw-offset把偏移第一轴对齐时刻，得[[[1,2],[-17,-16]],[[25,26],[7,8]]]。加中轴后得[[[1,2],[3,4]],[[5,6],[7,8]]]。 [给每列加不同偏移](index.html#broadcast-columns) · [插入一个长度为 1 的轴](index.html#axis-insert) · [给每行加不同偏移](index.html#broadcast-rows)
5. **根据业务条件设置各值的容差** · 1 分。原比较[T,T,F]，交换后[F,T,F]。设 abs(actual-target)<=.125*abs(target)+.125*(target==0) 得[T,T,T]，无需使用未指定的参数机制。 [按容差比较浮点数](index.html#float-isclose) · [逐项取较大的值](index.html#ufunc-elementwise) · [布尔值与数值共用一个 dtype](index.html#bool-numeric)
6. **每个时刻与此前峰值严格比较** · 1 分。开放题可广播为(设备,当前时刻,候选时刻)，用候选<=当前的掩码沿末轴max。前缀峰值[[3,3,3,4,4],[-2,-2,0,0,2]]，比较前一列峰值得[[T,F,F,T,F],[T,F,T,F,T]]。 [两组数两两组合成表](index.html#broadcast-grid) · [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [带条件求最大值时怎样选 initial](index.html#masked-max) · [用区间取一段](index.html#slicing) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison)
7. **闭区间计数及回到原始行** · 1 分。左插[0,1,2,5]，右插[2,4,4,5]，相减[2,3,2,0]。第三段在排序位置2到4之间，对应原下标{0,3}；并列排列不承诺顺序。 [查找有序数组的插入位置](index.html#searchsorted) · [从插入位置换回未排序表的记录下标](index.html#searchsorted-sorter)
8. **结构化缺价数据筛选和加权货值** · 1 分。genfromtxt按字段类型并跳过表头，空浮点字段默认NaN。保留001、003，货值11。用默认填充已实跑，题面未强制列号字典。 [将带表头的文本读成结构化记录](index.html#genfromtxt-names) · [查看普通字符串数组的固定长度](index.html#unicode-width) · [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols) · [读入缺失字段并保留位置](index.html#genfromtxt) · [筛选可用的有限读数](index.html#nan-finite-mask) · [组合两个筛选条件](index.html#mask-combine) · [逐项取较大的值](index.html#ufunc-elementwise) · [用 axis 选择合计方向](index.html#sum-axis)
9. **按组抽一条且取完整行** · 1 分。对每组flatnonzero求原位置，分别choice一项。检查组标识仍为A、B且每行第二项为首项十倍。单次全体抽二不限制每组各一条。 [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [按行或按列无放回抽样](index.html#random-choice) · [用同一随机排列同步重排关联数组](index.html#shuffle-pairs)
10. **归一化复内积找到最接近一行** · 1 分。逐行用vdot(ref,row)再除两范数，内积[2,0,1-i]，分数[1,0,约.70710678]。最大下标0。@省略共轭、首项给0。 [复向量内积时确认是否需要取共轭](index.html#complex-inner-product) · [查询最大值的位置](index.html#argmax-axis)

### 第 39 轮 · 创建接口及定量表示边界

原题第 1、2、3、4、5、6、9、10 题已去重，以下为替换后的有效题。

1. **用一组固定偏移构造多路arange** · 0 分。直接给array start/stop报ValueError。starts[:,None]+3*arange(count)在count=4得到[[5,8,11,14],[8,11,14,17]]，count=0为(2,0)。 未讲 arange 的 start/stop 是标量，不能接收向量端点。 [从起点按步长生成整数](index.html#arange) · [两组数两两组合成表](index.html#broadcast-grid)
   当前补充：[从起点按步长生成整数](index.html#arange)。原轮分数保持。
2. **布尔、整型编码和按位压缩字节数** · 0 分。mask=[F,T,T]占3字节，codes=[0,1,1]占24，packed=[96]占1。unpackbits的count=3去掉五个补位。 未讲 packbits 默认高位优先、尾部补零和 unpackbits(count=...)。 [数组中的元素是什么类型](index.html#array-dtype) · [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [布尔值与数值共用一个 dtype](index.html#bool-numeric)
   当前补充：[把每行布尔标记编码成字节](index.html#mask-packbits)。原轮分数保持。
3. **roll的展平环移与逐行环移** · 0 分。默认[[22,10,11],[12,20,21]]，末轴[[12,10,11],[22,20,21]]。要非环形，用填-1数组，切片前两列复制到后两列。 未教 roll 默认先展平再恢复，axis=-1时沿每行环绕。 [分别选择行与列](index.html#two-axis-index) · [用已有数组的形状和 dtype 创建零数组](index.html#array-like-initialization) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
   当前补充：[沿指定轴环移，或为移出的端点预填缺测](index.html#roll-axis)。原轮分数保持。
4. **不等分分组中的视图写回** · 0 分。split报ValueError。array_split得[10,20]、[30,40]、[50]，写第二块首项使原a=[10,20,99,40,50]。 冻结课件未说明 np.array_split 返回共享输入的分块视图。 [沿已有轴拆分成多个数组](index.html#split-batches)
   当前补充：[沿已有轴拆分成多个数组](index.html#split-batches)。原轮分数保持。
5. **极小输入加1后再求对数丢精度** · 0 分。log(1+x)得[0,0]，log1p(x)约[-1e-20,1e-20]。后者避免先舍入成1。 未讲 log1p 及其小量输入的保持精度方式。 [数值变大后，加一可能被舍入掉](index.html#float32-spacing)
   当前补充：[保留极小输入的对数增量](index.html#log1p-small)。原轮分数保持。
6. **累计告警状态与归约的形状** · 0 分。prefix=[[F,T,T],[F,F,F]]，shape=(2,3)；daily=[T,F]，overall=T。prefix提供各时刻进入告警的状态。 未教 logical_or.accumulate 输出每个前缀并保留被操作轴。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
   当前补充：[沿时间轴保留每个前缀的布尔状态](index.html#logical-prefix)。原轮分数保持。
7. **按首次出现顺序恢复重复行编号** · 1 分。unique(axis=0)给排序行，按first重排；逆排列转换原inverse编号。keys=[[2,7],[3,5],[1,8]]，row_ids=[0,1,2,0]。 [按完整记录去重并恢复首次出现顺序](index.html#unique-rows) · [统计每种标签并恢复原顺序](index.html#unique) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
8. **单条混合CSV字段保留前导零** · 1 分。loadtxt使用[(id,U3),(price,f8)]和ndmin=1，shape=(1,)，id=[007]，price=[1.5]。 [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records) · [查看普通字符串数组的固定长度](index.html#unicode-width)
9. **uint8半开边界可用256** · 0 分。默认integers(254,256,dtype=uint8)合法，只有254、255；只打开endpoint=True会试图包含256并报ValueError。闭区间用high=255。 未讲收窄输出dtype时半开的排除端可以大一，而包含端必须可表示的API校验规则。 [用生成器模拟掷骰子](index.html#random-generator) · [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[每列用不同的随机整数范围](index.html#integers-per-column)。原轮分数保持。
10. **trace的默认轴未按批次对齐** · 0 分。默认[31,42]；指定axis1=1、axis2=2得[5,50]；再offset=1得[2,20]。 题面固定调用 trace，冻结课件没有 np.trace 的默认轴及归约输出。 [从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal)
   当前补充：[为批量 trace 选择每张矩阵的行列轴](index.html#trace-axes)。原轮分数保持。

### 第 40 轮 · 数组布局、输出类型及矩阵投影

原题第 1、3、4、5、8、9 题已去重，以下为替换后的有效题。

1. **同一个迭代器分批读取二元记录** · 0 分。前读[[1,10],[2,20]]形状(2,2)，后读[[3,30]]形状(1,2)，int16。count=4时迭代器长度不够，ValueError。 未讲 fromiter 的 count 进度、子数组dtype额外轴及过短输入。 [数组中的元素是什么类型](index.html#array-dtype) · [形状、维数和元素数](index.html#shape)
   当前补充：[用 fromiter 从同一迭代器分批读入](index.html#fromiter-records)。原轮分数保持。
2. **无符号校准链和负标量** · 1 分。raw*2-10给uint8[252,234]，先扩成int16后[-4,490]。raw+(-10)在Python标量转换时就抛OverflowError。 [在整数运算前扩大范围](index.html#integer-overflow) · [先区分标量超范围与计算回绕](index.html#integer-scalar-range) · [转换类型并核对取值范围](index.html#astype-range)
3. **用组条数扩展布尔筛选** · 0 分。repeat将组掩码扩为[F,F,T,F,F,F]，得到[20]。原组掩码长度4与明细6不匹配。 未讲 np.repeat 按每个元素指定次数以及0次跳过的语义。 [布尔掩码怎样选行或选值](index.html#mask-axes)
   当前补充：[按次数展开记录和对应下标](index.html#repeat-counts)。原轮分数保持。
4. **补值后整形与两种resize** · 0 分。np.resize循环补7，得[[7,8],[9,7]]；reshape元素数不匹配。owned.resize默认引用检查在本机2.4.6与2.5.5均报错，2.0.2实测成功，确认无其他引用的独立数组显式refcheck=False才展示补零。按题意用pad(...,-1)再reshape得[[7,8],[9,-1]]。 未讲 np.resize、ndarray.resize 与引用检查、重分配和扩容后的填充值。 [相同的值换一种形状](index.html#reshape) · [给数组边缘补上固定值](index.html#pad-constant)
   当前补充：[区分改形状、扩容和显式补值](index.html#resize-fill)。原轮分数保持。
5. **前缀逻辑与锁定首个失败** · 0 分。prefix_ok=[[T,T,F,F],[F,F,F,F],[T,T,T,T]]，通过计数[2,0,4]，起点[2,0,-1]。 未讲 logical_and.accumulate 的前缀语义，题面要求直接给出该调用输出。 [用 axis 选择合计方向](index.html#sum-axis) · [布尔加法怎样得到整数计数](index.html#bool-add-reduce) · [用 where 查找位置和选择值](index.html#where)
   当前补充：[沿时间轴保留每个前缀的布尔状态](index.html#logical-prefix)。原轮分数保持。
6. **单批零权重时用加权和合并** · 1 分。两批均值和权重分别([25,20],[4,2])与([49,68],[2,4])，合并[33,52]。第二批第2列权重全0时报错，但合并加权和与权重和得[33,20]。 [用返回的权重和合并加权均值](index.html#average-weight-totals) · [沿一个轴给观测分配权重](index.html#weighted-average) · [逐项取较大的值](index.html#ufunc-elementwise) · [用 axis 选择合计方向](index.html#sum-axis)
7. **报表半开末档与histogram末档** · 1 分。先筛[0,30)并按右插减一计数[2,1,2]，histogram最后一档含30，给[2,1,3]。NaN不满足任何区间比较。 [查找有序数组的插入位置](index.html#searchsorted) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [直方图的末箱包含右端点](index.html#histogram-counts) · [有 NaN 时不能按实数逻辑交换条件](index.html#nan-comparisons)
8. **底层填-1但依然区分实测-1** · 1 分。data=[-1,-1,3]，mask=[F,T,F]。掩码均值1，直接底层均值1/3。 [分别读取缺失掩码、底层值和紧凑结果](index.html#masked-array-access) · [读入缺失字段并保留位置](index.html#genfromtxt) · [用缺失掩码区分实测零和缺测](index.html#masked-array-input)
9. **各批多项分类计数的保证** · 1 分。shape=(3,3)，首列恒0，行和[4,4,4]。按行轴sum给各通道总量；所有12件都在第二通道是可能结果。 [生成分类计数数组](index.html#multinomial-counts) · [用 axis 选择合计方向](index.html#sum-axis) · [直方图的末箱包含右端点](index.html#histogram-counts)
10. **从有效下三角做原坐标投影** · 1 分。默认特征值[1,3]，投影[[1,-1],[0,0]]。上半计算为[-97,101]。取末列保留二维，再先乘得方向坐标、右乘转置映回。 [用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors) · [使用精简 QR 取向量在原列空间中的分量](index.html#qr-projection) · [预测矩阵与向量相乘的形状](index.html#matmul-shapes)

### 第 41 轮 · 设备小任务与输入边界

原题第 1、2、3、4、5、6、8、9、10 题已去重，以下为替换后的有效题。

1. **分钟时间与秒偏移** · 0 分。时间dtype为datetime64[s]，值23:58:59、23:59:30、次日00:00:15；分钟标签23:58、23:59、次日00:00。 冻结版未讲时间点加时长及混合单位采用共同较细刻度。 [分清经过时间与跨过的日期](index.html#datetime-duration)
   当前补充：[时间点加偏移时保留实际精度](index.html#datetime-offset-add)。原轮分数保持。
2. **按协议解释字节的符号** · 1 分。view(int8)再astype(int16)得到[0,127,-128,-1]；直接astype得到[0,127,128,255]。 [用 dtype 视图按字节读同一段数据](index.html#view-dtype) · [在整数运算前扩大范围](index.html#integer-overflow)
3. **squeeze只删通道轴** · 1 分。axis=-1得到(1,2,3)，省略axis得到(2,3)，axis=1长度为2，报ValueError。 [去掉长度为 1 的轴](index.html#squeeze-axis)
4. **差分掩码对应相邻时间段** · 1 分。diff为[-1,-5,-1,-6]。掩码要分别用于time[:-1]与time[1:]，得到[[20,35,5],[50,70,6]]。直接筛time报IndexError。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [布尔掩码怎样选行或选值](index.html#mask-axes) · [用最小二乘拟合直线](index.html#least-squares)
5. **带负坐标的divmod重建** · 1 分。商[-2,-1,-1,0,0,1]，余数[3,0,3,0,3,0]。乘回4并加余数即还原坐标。 [同时要商和余数时怎样提供输出](index.html#divmod-out) · [负数整除与余数的方向](index.html#floor-modulo)
6. **从运行峰值计算回落事件** · 1 分。峰值[6,9,9,12,12,12]；回落[0,0,2,0,7,4]，下标[4,5]。 [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
7. **稳定排序并反查原行新位置** · 1 分。order=[2,1,4,3,0]，position[order]=arange(5)得到[4,1,0,3,2]。 [按站点分组并稳定排列组内分数](index.html#lexsort-keys) · [按重复下标累加每一笔](index.html#add-at) · [统计每种标签并恢复原顺序](index.html#unique)
8. **loadtxt用转换回调解析带单位字段** · 0 分。按输入列号1、2提供转换器，结果结构化(2,)，[A07,1.25,True]和[B12,.8,False]。 未讲 converters 的列号、转换函数及在指定encoding下读到的文本。 [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records)
   当前补充：[读取文本时按不同转换器解析字段](index.html#loadtxt-converters)。原轮分数保持。
9. **随机产生规定字节数的帧** · 0 分。Generator.bytes(6)为bytes、载荷长度6；加一字节长度得到7字节、14个十六进制字符且以06开始，可无损hex往返。 冻结版未讲 Generator.bytes 的返回类型和长度单位。 [用生成器模拟掷骰子](index.html#random-generator)
   当前补充：[用生成器模拟掷骰子](index.html#random-generator)。原轮分数保持。
10. **qr的r模式直接返回R** · 0 分。R是(2,2)，R.T@R约[[2,1],[1,2]]。_,r解的是R两行，第二个变量shape=(2,)。 未讲 qr(mode="r") 的单ndarray返回和形状。 [使用精简 QR 取向量在原列空间中的分量](index.html#qr-projection) · [区分逐元素乘法和矩阵乘法](index.html#multiply-matmul)
   当前补充：[只取QR的R时直接接收一个数组](index.html#qr-r-only)。原轮分数保持。

### 第 42 轮 · 计算校验、字段宽度与按批生成

原题第 1、2、3、6、8、9、10 题已去重，以下为替换后的有效题。

1. **采样窗口使用左闭右开网格** · 1 分。原调用四点[0,1/3,2/3,1]且步长1/3；endpoint=False后每.25秒取一次，时刻[0,.25,.5,.75]。 [固定点数并包含端点](index.html#linspace) · [按多个区间生成同样数量的采样点](index.html#linspace-array-axis) · [区分整型采样点的三种取整方式](index.html#linspace-integer-rounding)
2. **不同时间刻度合并到公用dtype** · 0 分。result_type给datetime64[30m]，时间为纪元日02:00、04:00、01:30、03:00，整型刻度[4,8,3,6]。 未讲 result_type 接受dtype描述、带倍数时间刻度的共同单位及转整型表示纪元计数。 [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype) · [分清经过时间与跨过的日期](index.html#datetime-duration)
   当前补充：[让两种时间刻度能精确合并](index.html#datetime-common-unit)。原轮分数保持。
3. **putmask按位置对齐而布尔索引按命中对齐** · 1 分。a=[0,20,0,10,20,0]，b=[0,10,0,20,30,0]。b的三个命中位置赋两个元素且不可广播，报ValueError。 [按筛选命中次序或扁平位置循环补值](index.html#place-putmask) · [布尔掩码怎样选行或选值](index.html#mask-axes) · [赋值也可以广播，但不能扩张目标形状](index.html#assign-broadcast)
4. **修改原表的列视图同时对齐逐行偏移** · 1 分。v+=offset[:,None]后[[11,20,31,40],[52,60,72,80]]；直接v+=offset会错误按列，[[11,20,32,40],[51,60,72,80]]。 [修改切片会影响原数组吗](index.html#view-copy) · [给每列加不同偏移](index.html#broadcast-columns) · [给每行加不同偏移](index.html#broadcast-rows)
5. **nanargmax遇到全缺测切片** · 0 分。直接调用抛ValueError；先用any选出含有效值的行，再取列位置，得[1,-1,2]。 未讲 nanargmax 跳过NaN、全NaN切片报错。 [查询最大值的位置](index.html#argmax-axis) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [筛选可用的有限读数](index.html#nan-finite-mask)
   当前补充：[先筛出有输入的行，再找最大有效值](index.html#nanargmax-rows)。原轮分数保持。
6. **自由度耗尽时的方差** · 0 分。默认1，ddof=1得4/3；单条ddof=1返回NaN并产生RuntimeWarning。 未讲自由度不足时返回NaN及警告的实际行为。 [直接计算方差并核对分母](index.html#variance)
   当前补充：[直接计算方差并核对分母](index.html#variance)。原轮分数保持。
7. **降序仍保留等分的录入顺序** · 1 分。稳定排序负分数得到[102,104,101,103]；反转稳定升序索引则[104,102,103,101]，同分也反转。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [按站点分组并稳定排列组内分数](index.html#lexsort-keys) · [用区间取一段](index.html#slicing)
8. **固定宽字段要先对齐再选列** · 0 分。delimiter=(3,3,4)并选择(2,0)得到[[125,7],[30,42]]；delimiter=3得[[12,7],[3,42]]。 未讲 delimiter 的数字列宽参数及单个整数在整行重复分段。 [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols)
   当前补充：[固定字段长度时先划边界再选择列](index.html#genfromtxt-fixed-width)。原轮分数保持。
9. **按不同n和p一次生成多批分类计数** · 0 分。shape=(2,3)，两行和[3,5]，首行为[3,0,0]，末列全零。修改前两项概率和为1.2会抛ValueError。 未讲 multinomial 对n及p尾轴以外的维度做批次广播，也未讲前n-1项概率和超1的校验。 [生成分类计数数组](index.html#multinomial-counts)
   当前补充：[为每批订单给出独立的次数和类别概率](index.html#multinomial-batches)。原轮分数保持。
10. **分别取内积或把全部向量展平** · 1 分。可以逐行vdot得到[1+1j,-1j]、shape=(2,)。整体vdot为标量1+0j，不共轭逐项乘加为[1+3j,3j]。已实跑逐行解法。 [复向量内积时确认是否需要取共轭](index.html#complex-inner-product) · [用 axis 选择合计方向](index.html#sum-axis)

### 第 43 轮 · 批处理索引、字段和多列模型

原题第 1、3、4、9、10 题已去重，以下为替换后的有效题。

1. **向量化地组合复数实虚两列** · 1 分。可用(iq[:,0]+1j*iq[:,1]).astype(complex64)，得[3-4j,2j,-1+0j]，shape=(3,)，nbytes=24。 [负数平方根需要显式选择复数类型](index.html#complex-sqrt) · [逐项取较大的值](index.html#ufunc-elementwise) · [数组中的元素是什么类型](index.html#array-dtype) · [区分广播视图和运算结果的内存](index.html#broadcast-memory)
2. **固定微秒之外的毫秒网格跨过午夜** · 0 分。以整数偏移[0,125,250,375,500]ms加起点，第三条为2026-01-02T00:00:00.000；输出datetime64[ms]，相邻固定125ms。 未讲从整数构造指定单位的时长并加到时间点的类型行为。 [分清经过时间与跨过的日期](index.html#datetime-duration)
   当前补充：[时间点加偏移时保留实际精度](index.html#datetime-offset-add)。原轮分数保持。
3. **站点时间下标同时保留传感器** · 1 分。为批次、传感器、时间分别加可广播轴后一起索引。结果(2,2,2)，[[[13,11],[23,21]],[[32,32],[42,42]]]。已实跑该替代写法。 [切片隔开两个高级索引时，结果轴怎样排列](index.html#advanced-index-axis-order) · [行列下标配对与交叉取值](index.html#index-pairs) · [插入一个长度为 1 的轴](index.html#axis-insert)
4. **换元素宽度时只要求末轴连续** · 1 分。rows不C连续，view得[[1,2],[5,6]]；写入后raw[2]=[1,1,6,0]。转置将不连续行跨步放末轴，view报ValueError。 [用 strides 和 flags 读出内存布局](index.html#array-strides) · [用 dtype 视图按字节读同一段数据](index.html#view-dtype) · [按正确的端序读取原始二进制数组](index.html#raw-binary-byte-order)
5. **多输出整数商、余数和不同预填槽位** · 1 分。一次divmod按列广播规格，商[[3,-1,3],[6,-1,5]]，余数[[2,-2,2],[2,-2,1]]。零规格列不求值，也不写两个槽位。 [同时要商和余数时怎样提供输出](index.html#divmod-out) · [拆分小数时给两个分量分别指定缓冲](index.html#modf-where) · [给每列加不同偏移](index.html#broadcast-columns)
6. **由批次长度生成边界并保留空批** · 1 分。用int64前缀和并补首个0，边界[0,2,2,5,5,6]，取差得int64[140,0,3,0,7]。提前拓宽不让140回绕。 [累计值也需要足够宽的类型](index.html#cumsum-dtype) · [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments)
7. **重新打包字段后收紧记录并独立存储** · 0 分。selected的itemsize 7、packed为4。修改所选坐标的第一组第二项后，原表[[3,9],[5,6]]、packed仍[[3,4],[5,6]]。 未讲 repack_fields 重新布局字段的行为及这里的独立存储。 [选多个结构化字段时检查记录偏移](index.html#structured-field-projection)
   当前补充：[选择字段后按需要压紧记录布局](index.html#repack-fields)。原轮分数保持。
8. **读取部分结构化CSV列而保留记录轴** · 1 分。usecols=(0,2)加结构化dtype、ndmin=1得(1,)，站点[0042]、温度[18.5]。 [只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols) · [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records) · [查看普通字符串数组的固定长度](index.html#unicode-width)
9. **按权重抽完整设备列并校验三行对应** · 1 分。choice axis=1、无放回得(3,2)；编号来自102至104且互异。由ids-101回查所有原列。只有一台正概率设备时抽二会报错。 [按行或按列无放回抽样](index.html#random-choice) · [设置候选位置的抽样概率](index.html#weighted-choice) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
10. **同一设计矩阵拟合多个右端** · 1 分。x约[[2,1],[2,1]]，residuals shape=(0,)，rank1。回代后按列求平方和[0,2]，第一列精确拟合。 [空 residuals 不代表拟合没有误差](index.html#lstsq-residual-info) · [非唯一拟合中选择系数范数最小的解](index.html#lstsq-minimum-norm) · [用最小二乘拟合直线](index.html#least-squares) · [用 axis 选择合计方向](index.html#sum-axis)

### 第 44 轮 · 网格、文本计数和数值校验

原题第 1、2、4、7、8、9 题已去重，以下为替换后的有效题。

1. **稀疏坐标表只保存每个轴的一份** · 0 分。稀疏两个数组(2,1)与(1,3)，共5项，(1,2)读rows[1,0]与cols[0,2]；密集(2,2,3)共12项。 未讲 np.indices 稀疏和密集返回形式、首轴含义及对象数量。 [两组数两两组合成表](index.html#broadcast-grid) · [区分广播视图和运算结果的内存](index.html#broadcast-memory)
   当前补充：[先用稀疏坐标，再按需要拼成配对表](index.html#coordinate-tables)。原轮分数保持。
2. **UTF-8字节截断与定宽Unicode** · 0 分。S4的第一个标签截断到第二个汉字的半个字节序列，解码抛UnicodeDecodeError；第二项tea；U4的咖啡完整。原编码至少S6。 未讲固定宽字节串S的按字节容量和UTF-8中途截断。 [在定宽和可变长字符串之间选择](index.html#variable-strings) · [查看普通字符串数组的固定长度](index.html#unicode-width)
   当前补充：[在定宽和可变长字符串之间选择](index.html#variable-strings)。原轮分数保持。
3. **只读diagonal视图跟踪原矩阵更新** · 0 分。d直接赋值报ValueError；原矩阵用a[arange(2),arange(2)+1]=[20,60]后，已有d读到[20,60]。 未讲 ndarray.diagonal 当前返回共享的只读视图。 [从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal) · [行列下标配对与交叉取值](index.html#index-pairs) · [将原数组设为只读后，再比较新旧视图](index.html#view-writeable)
   当前补充：[从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal)。原轮分数保持。
4. **零长轴与1可以广播** · 1 分。(0,3)+(1,3)得到(0,3)；(0,3)+(2,3)第0轴不兼容而ValueError。 [给每列加不同偏移](index.html#broadcast-columns) · [先找出冲突的轴](index.html#broadcast-mismatch)
5. **有where时subtract需指定起算值** · 0 分。init=10得到[0,10]。省略initial会因subtract没有单位元而ValueError。 未讲使用where时，subtract没有单位元并要求显式initial。 [用 reduce 观察减法归约的次序](index.html#ufunc-reduce-order) · [初值对每个归约结果应用一次](index.html#reduce-initial)
   当前补充：[用 reduce 观察减法归约的次序](index.html#ufunc-reduce-order)。原轮分数保持。
6. **在对数域稳定合并权重** · 1 分。先取逐项最大值，只对有限pivot计算pivot+log(exp(x-pivot)+exp(y-pivot))，其它位置保留-inf。实跑[1000+ln2,-1000,-inf]；直接是[inf,-inf,-inf]。 [指数归一化先减去最大值](index.html#stable-exponential) · [逐项选较大值时怎样处理 NaN](index.html#nan-maximum) · [筛选可用的有限读数](index.html#nan-finite-mask)
7. **两次稳定排序实现主次键** · 1 分。先稳定按负分，再对重排组名做稳定排序并复用位置；结果[a1,a2,a4,b3,b0]，组首a1与b3。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [按站点分组并稳定排列组内分数](index.html#lexsort-keys)
8. **skiprows与max_rows分别按物理行和数据行** · 0 分。原读[[5,50],[7,70]]，最小skiprows=4时读[[7,70],[9,90]]。本机对相关空白/注释行会发UserWarning。 未讲 max_rows 跳过空行和注释的计数规则，和skiprows的计数口径不同。 [读取带表头的数值文本](index.html#loadtxt)
   当前补充：[区分物理行数和实际数据行数](index.html#loadtxt-line-limits)。原轮分数保持。
9. **有限库存分类无放回抽样** · 0 分。shape=(2,3)，只有[2,1,1]能成为一行。每行总数4且各类不超库存，轮间均还原初始库存。 未讲 multivariate_hypergeometric 的库存上界、返回分类形状和轮次语义。 [每组无放回抽样需要独立调用](index.html#choice-batches) · [生成分类计数数组](index.html#multinomial-counts)
   当前补充：[从有限库存按类返回无放回计数](index.html#hypergeometric-inventory)。原轮分数保持。
10. **使用eigh结果重建所选三角定义的矩阵** · 0 分。L的值[1,3]，重建[[2,1],[1,2]]；U为[2,2]，重建[[2,0],[0,2]]。 冻结版只说单位特征向量，未讲eigh返回的列正交归一及用特征对重建矩阵的保证。 [用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors)
   当前补充：[用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors)。原轮分数保持。

### 第 45 轮 · 轴对齐、格式精度与矩阵组合

原题第 3、4、5、6、7、8、9 题已去重，以下为替换后的有效题。

1. **同一字节的大小端视图与独立数值转换** · 1 分。be=[258,1286]，le=[513,1541]，converted=[258,772]，raw.hex=01020506。 [从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame) · [用 dtype 视图按字节读同一段数据](index.html#view-dtype)
2. **零拷贝与额外连续布局要求** · 0 分。原非连续v仍可零复制接收；指定C或不同dtype但禁止复制的两项均报ValueError；允许复制时返回C连续[0,2,4,6]独立数组。 未教 asarray 的 order="C" 如何与copy参数共同限制按需复制。 [把输入作为数组使用](index.html#asarray-reuse) · [用 strides 和 flags 读出内存布局](index.html#array-strides) · [需要 C 连续时判断是否会复制](index.html#contiguous-copy)
   当前补充：[把输入作为数组使用](index.html#asarray-reuse)。原轮分数保持。
3. **布尔前缀取完整像素与掩码轴不匹配** · 1 分。shape=(3,2)，[[2,3],[6,7],[10,11]]，原坐标[(0,1),(1,0),(1,2)]。掩码末轴补1后仍不能用布尔索引广播，抛IndexError。 [布尔掩码怎样选行或选值](index.html#mask-axes) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates)
4. **成对坐标的广播表与堆叠布局** · 0 分。broadcast_arrays返回两个(2,3)表，stack末轴得到(2,3,2)，每项是一对时刻与通道。axis=0得到(2,2,3)，第0轴区分字段。 题面要求np.broadcast_arrays，冻结版未教该API返回多张同形表。 [两组数两两组合成表](index.html#broadcast-grid) · [用新轴保存批次](index.html#stack)
   当前补充：[先用稀疏坐标，再按需要拼成配对表](index.html#coordinate-tables)。原轮分数保持。
5. **百分位数的higher与linear方法** · 0 分。两结果均(3,2)。linear=[[3.5,2.5],[5,3],[6.5,4.5]]，higher=[[4,3],[6,3],[8,9]]。第0轴为多个百分位，第1轴为批次。 未讲 np.percentile 的百分数参数及 higher 的向上取有序下标规则。 [分位数可以位于两个观测值之间](index.html#quantile-linear) · [读懂多个分位数产生的新轴](index.html#quantile-axes)
   当前补充：[按百分数选择插值或较高的实际位置](index.html#percentile-higher)。原轮分数保持。
6. **跌幅峰值及最早相等位置** · 1 分。两行最大跌幅[2,5]，最早下标[2,3]。先求每个前缀峰值，再减当前值，对结果按行max与argmax。 [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [查询最大值的位置](index.html#argmax-axis)
7. **内存CSV的补零与写出时舍入** · 1 分。文本为id,score、007,1.2、042,3.7。读回的int32 id是[7,42]、float64 score是[1.2,3.7]。 [写出保留指定小数位的文本](index.html#savetxt) · [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records)
8. **数值行去重与object的限制** · 0 分。rows=[[1,1],[1,2],[2,1]]为int16，counts=[1,2,1]。astype(object)后指定axis=0抛TypeError。 未讲 unique 的axis模式拒绝object数组。 [按完整记录去重并恢复首次出现顺序](index.html#unique-rows) · [统计每种标签并恢复原顺序](index.html#unique)
   当前补充：[按完整记录去重并恢复首次出现顺序](index.html#unique-rows)。原轮分数保持。
9. **随机权重按严格上三角配对写回** · 1 分。可广播np.arange构造row<col，nonzero给六对。抽六项闭区间[1,6]，在(r,c)和(c,r)写同一值，主对角为空的初始化0。已实跑此替代写法。 [两组数两两组合成表](index.html#broadcast-grid) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [行列下标配对与交叉取值](index.html#index-pairs) · [按重复下标累加每一笔](index.html#add-at) · [用生成器模拟掷骰子](index.html#random-generator)
10. **同批两组行向量的全部点积** · 1 分。用x@y.swapaxes(-1,-2)，结果(2,2,3)，[[[1,2,3],[0,1,1]],[[2,-2,4],[3,0,3]]]。 [逐批核对上三角或下三角 Cholesky 因子](index.html#cholesky-batch-upper) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul)

### 第 46 轮 · 观测表的字段、位置与前缀累积

原题第 1、3、7、8 题已去重，以下为替换后的有效题。

1. **单字段视图与具名子记录元数据** · 0 分。field=(names=None,itemsize=4,strides=(12,))，selected=(names=(value,),itemsize=12,strides=(12,))，value偏移仍4。 冻结版未说明普通dtype的names为None，以及用dtype.fields取字段偏移。 [选多个结构化字段时检查记录偏移](index.html#structured-field-projection) · [用 strides 和 flags 读出内存布局](index.html#array-strides) · [用结构化 dtype 表示传感器记录](index.html#structured-dtype)
   当前补充：[查看记录字段的类型和字节位置](index.html#structured-dtype-metadata)。原轮分数保持。
2. **向量端点的采样轴与步长** · 1 分。points为(2,3)的[[0,2,4],[10,14,18]]，step=[2,4]，每套边界各有对应间隔。 [按多个区间生成同样数量的采样点](index.html#linspace-array-axis) · [区分整型采样点的三种取整方式](index.html#linspace-integer-rounding)
3. **用flat将转置视图位置原地写回** · 0 分。flat位置1、5、9、7对应view的(0,1)(1,2)(3,0)(2,1)。原表对应(1,0)(2,1)(0,3)(1,2)，最终[[0,1,2,60],[40,5,70,7],[8,50,10,11]]。 未讲 ndarray.flat 的逻辑顺序和对非连续视图的扁平原地写入。 [按行或按列遍历后摊平](index.html#layout-orders) · [交换行轴和列轴](index.html#transpose) · [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[用 flat 按逻辑位置改写转置视图](index.html#flat-write)。原轮分数保持。
4. **独立对行排序并还原读数** · 1 分。各行排序后编号[[11,12,15],[21,22,23]]、读数[[30,31,32],[40,41,42]]。逐行对order再排序，或向原位置写回，可恢复原数组。 [按每行各自的列下标取值](index.html#take-along-axis) · [统计每种标签并恢复原顺序](index.html#unique) · [行列下标配对与交叉取值](index.html#index-pairs)
5. **布尔差分识别变化、整型差分分清方向** · 0 分。changed=[T,F,T,T]，delta=[1,0,-1,1]，打开[0,3]，关闭[2]。 未讲 np.diff 的布尔dtype特殊规则：相邻不同时为True，输出仍bool。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [布尔值与数值共用一个 dtype](index.html#bool-numeric)
   当前补充：[用布尔差分找相邻状态的变化](index.html#diff-bool)。原轮分数保持。
6. **按列只算一次前缀和后查询区间** · 1 分。沿行累计再补一行零，区间总量[[5,10],[7,9],[0,0]]。相同端点给零。 [查看每天的累计值](index.html#cumsum-axis) · [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments) · [沿已有轴连接数据](index.html#concatenate)
7. **先筛分数再按采样键去重和计数** · 1 分。keys=[[1,5],[2,7],[2,8]]，合格上报[1,2,1]；对原表设备[1,2,3]按配对布尔矩阵计数，得[1,2,0]。 [布尔掩码怎样选行或选值](index.html#mask-axes) · [按完整记录去重并恢复首次出现顺序](index.html#unique-rows) · [统计每种标签并恢复原顺序](index.html#unique) · [两组数两两组合成表](index.html#broadcast-grid) · [沿轴统计满足条件的位置](index.html#count-nonzero)
8. **整行fmt与逐列fmt的分隔符差别** · 0 分。整行模板输出id,rate后为3 0.75和8 1.50；逐列fmt时数据行改用逗号，均各带换行。 未讲单个fmt字符串含多个转换占位时按整行模板写出，并忽略delimiter。 [写出保留指定小数位的文本](index.html#savetxt)
   当前补充：[用一条格式字符串指定整行](index.html#savetxt-row-format)。原轮分数保持。
9. **随机子流的身份与根对象进度** · 0 分。新建相同根各派同样子流，两个比较均True，额外左抽不推进右。复用同根对象时spawn_key为(0,),(1,),(2,),(3,)而不是重头。 未讲SeedSequence.spawn消费子流编号及spawn_key含义。 [重现连续两次抽样](index.html#random-state)
   当前补充：[从一棵种子树创建多条随机流](index.html#seedsequence-spawn)。原轮分数保持。
10. **批量Gram按列核对对角线** · 1 分。x.swapaxes(-1,-2)@x得(2,2,2)的[[[5,2],[2,10]],[[5,1],[1,2]]]。逐批对角线[[5,10],[5,2]]等于平方沿样本轴的加总。 [逐批核对上三角或下三角 Cholesky 因子](index.html#cholesky-batch-upper) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal) · [用 axis 选择合计方向](index.html#sum-axis)

### 第 47 轮 · 记录组织、数值稳健与多次查询

原题第 1、2、3、4、5、6、7、9、10 题已去重，以下为替换后的有效题。

1. **结构化子数组字段的宽度计算** · 1 分。站点记录(3,)，bounds为(3,2) float32。区间宽[3,1,6]，符合条件站点[12,31]。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [用 fromiter 从同一迭代器分批读入](index.html#fromiter-records) · [选择字段后按需要压紧记录布局](index.html#repack-fields) · [用布尔数组按条件筛选](index.html#mask-select)
2. **显式批次轴便于求前后差** · 1 分。stack得(3,2,3)，concatenate得(3,6)。用批次轴两端相减，得到[[3,-4,2],[3,3,-2],[-1,-1,2]]。 [用新轴保存批次](index.html#stack) · [沿已有轴连接数据](index.html#concatenate) · [只交换两个轴后再展开](index.html#swapaxes-reshape)
3. **fill_diagonal用展平后的替换值循环写** · 0 分。ret为None；a=[[30,1,2,3],[4,70,6,7],[8,9,30,11]]，row=[4,70,6,7]。两个替换值产生30、70、30。 未讲fill_diagonal原地返回None及替换值展平并重复。 [修改切片会影响原数组吗](index.html#view-copy) · [把一维值放到矩阵对角线上](index.html#diagonal-matrix)
   当前补充：[直接填充已有矩阵的主对角线](index.html#fill-diagonal)。原轮分数保持。
4. **翻转多个axis后共享源元素** · 0 分。三种shape=(2,3)。首项为21、13、23；cols[1,0]=-1改a[1,2]，both[0,0]同时读到-1。 冻结课件未讲np.flip接受整数轴与轴元组，并返回可写共享视图。 [用区间取一段](index.html#slicing) · [修改切片会影响原数组吗](index.html#view-copy) · [用 strides 和 flags 读出内存布局](index.html#array-strides)
   当前补充：[沿一条或多条轴反转视图](index.html#flip-view)。原轮分数保持。
5. **在共同对数尺度上还原份额** · 1 分。direct=[-inf,-1.306853,inf]。将逐项最大值减掉再取exp并把最大值加回对数，得[-999.686738,-1.306853,1000.313262]，A比例约[.731059,.5,.731059]。已实跑移位法。 [指数归一化先减去最大值](index.html#stable-exponential) · [逐项选较大值时怎样处理 NaN](index.html#nan-maximum)
6. **nanmin的部分缺失和全缺失** · 0 分。最小值[-2,nan,6]；本机捕获RuntimeWarning，isnan找全缺失行[1]。 未讲nanmin跳过NaN，以及全NaN切片返回NaN和RuntimeWarning。 [筛选可用的有限读数](index.html#nan-finite-mask) · [用 axis 选择合计方向](index.html#sum-axis)
   当前补充：[跳过 NaN 求每行最小值](index.html#nanmin-rows)。原轮分数保持。
7. **排序后用两个插入点同时查数量和重量** · 1 分。闭区间在左插、右插之间；记录数[4,1,0]，沿同样排列取qty的前缀差得[49,13,0]。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [查找有序数组的插入位置](index.html#searchsorted) · [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments)
8. **按名称读回保持类型，然后筛出同批** · 1 分。npz读出的dtype保持uint16和float32。筛批次6得原行0和2，沿行axis=0求和[2.5,3.5]。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [布尔掩码怎样选行或选值](index.html#mask-axes) · [用 axis 选择合计方向](index.html#sum-axis)
9. **各活动用各自的次数和转化概率** · 1 分。逐活动按一对标量n与p生成四条，再用stack组合即可。shape=(4,3)，首列固定0、末列固定3，每轮合计3到8。已实跑该解法。 [用二项分布模拟多次独立试验的成功次数](index.html#binomial-count) · [随机分布参数按列广播](index.html#binomial-columns) · [用新轴保存批次](index.html#stack)
10. **伪逆截断的参数与残差限制** · 0 分。rcond=1e-8保留2，解[1,1e6]残差0，参数不合格；1e-4保留1，解[1,0]残差2，残差不合格。 未讲pinv的rcond、丢弃奇异值的伪逆，以及compute_uv=False只返回奇异值。 [对照绝对与相对阈值判断矩阵秩](index.html#matrix-rank-threshold) · [解方程并验算残差](index.html#linear-solve) · [用不同范数度量向量](index.html#vector-norm)
   当前补充：[用 rcond 决定伪逆保留哪些奇异值](index.html#pinv-cutoff)。原轮分数保持。

### 第 48 轮 · 采集、校准、匹配与小模型

原题第 2、3、7、8、10 题已去重，以下为替换后的有效题。

1. **从报文头确定形状再做定量缩放** · 1 分。按offset=1及count=rows*2取小端i2再整形为[[300,-2],[8,-16]]；先转float32乘.25得[[75,-.5],[2,-4]]。 [从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame) · [按正确的端序读取原始二进制数组](index.html#raw-binary-byte-order) · [相同的值换一种形状](index.html#reshape) · [转换类型并核对取值范围](index.html#astype-range) · [逐项取较大的值](index.html#ufunc-elementwise)
2. **转换成float32之后再检查有限性** · 0 分。第一组成功，第二组普通转换含nan/-inf，第三组由有限1e40转换为inf。checked函数对后两组抛ValueError。 未讲asarray_chkfinite先dtype转换再做有限性检查。 [筛选可用的有限读数](index.html#nan-finite-mask) · [局部设置浮点异常处理](index.html#errstate)
   当前补充：[先转换 dtype 再检查有限值](index.html#asarray-finite)。原轮分数保持。
3. **put_along_axis只允许替换值比目标低维** · 0 分。按(2,1,2)索引与values广播写入，读回两批均[[90,91],[80,81]]。索引降成二维时报ValueError，values降二维仍可广播。 未教put_along_axis对下标维数、其它轴与值的广播要求。 [按每行各自的列下标取值](index.html#take-along-axis) · [给每行加不同偏移](index.html#broadcast-rows)
   当前补充：[沿指定轴把值写到各行下标](index.html#put-along-axis)。原轮分数保持。
4. **交错视图不重叠但共享输入，各自可独立修改** · 1 分。快照[10,15]保留。原表变[5,9,8,8,11,7,14,6]，右路同原值，左右shares_memory=False。 [修改切片会影响原数组吗](index.html#view-copy) · [用 out 复用结果数组](index.html#ufunc-out) · [区分共享同一来源与字节实际重叠](index.html#memory-overlap)
5. **净变化为零也要确认有事件** · 1 分。net=[0,0,4,0]、count=[2,0,3,0]，只编号0满足count>0且净变化0。 [按重复下标累加每一笔](index.html#add-at) · [组合两个筛选条件](index.html#mask-combine) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
6. **运行最大值是否传播缺测决定首次达标** · 1 分。maximum沿行从首次NaN开始后续全NaN。fmax结果[[nan,3,3,3],[4,4,6,6],[-2,-2,-2,-2]]。按各行阈值比较，用any排除没达标行，首次[1,0,-1]。 [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [给每行加不同偏移](index.html#broadcast-rows) · [用 argmax 找命中位置时先确认存在命中](index.html#first-hit)
7. **共同商品及两侧首次行号** · 0 分。共同[7,15,42]；左右原下标[1,3,0]与[2,0,1]，匹配表[[7,70,4],[15,150,2],[42,420,3]]，未匹配原行[4]。 未教intersect1d的排序、去重和return_indices对重复键取首项。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [按完整记录去重并恢复首次出现顺序](index.html#unique-rows) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
   当前补充：[找共同值并定位两侧首次记录](index.html#intersect-first-indices)。原轮分数保持。
8. **跳过物理行后取有引号记录的数值列** · 1 分。skiprows=3再取两行，选择(3,0)得到int64[[27,100],[31,101]]。无quotechar时站点名被拆两列，原读取第3列的位置变为ok而无法转整数。 [区分物理行数和实际数据行数](index.html#loadtxt-line-limits) · [只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols) · [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records)
9. **分层抽取训练组再按原序对齐** · 1 分。各组分别无放回抽二，排序并同步取x与y，补集作验证。给定训练[0,1,4,5]、验证[2,3]，训练y=[101,201,103,203]、验证y=[102,202]，x为对应两列。 [每组无放回抽样需要独立调用](index.html#choice-batches) · [用同一随机排列同步重排关联数组](index.html#shuffle-pairs) · [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [排序时保留原数组还是就地修改](index.html#sort-copy-inplace) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
10. **按列求复数内积并比较模** · 0 分。vecdot 得 [2+0j,0j,1-1j]，最高分下标 0。直接逐元素乘加得 [0j,2+0j,1+1j]，最高分下标 1。 冻结版缺少 np.linalg.vecdot 的 axis、余轴广播和返回形状。 [复向量内积时确认是否需要取共轭](index.html#complex-inner-product) · [查询最大值的位置](index.html#argmax-axis)
   当前补充：[沿通道轴计算复数向量的内积](index.html#vecdot-axis)。原轮分数保持。

### 第 49 轮 · 构造边界、校验和记录处理

原题第 6、9、10 题已去重，以下为替换后的有效题。

1. **从字节包提取可空载荷并保存独立快照** · 1 分。检查总长至少4且载荷为偶数，offset=2、count=size//2。原两者[258,255]，修改后视图[259,255]且快照不变。零载荷得到(0,)。 [从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame)
2. **迭代器按行保留剩余数据，零行有二维形状** · 1 分。count=2得int16[[1,10],[2,20]]，下一项(3,30)。count=0仍有子数组的轴，shape=(0,2)。过短输入报ValueError。 [用 fromiter 从同一迭代器分批读入](index.html#fromiter-records)
3. **反向视图的C连续与数据独立是两件事** · 1 分。两条第一行都[3,2,1,0]；view步长(8,-2)，连续副本(8,2)。单列即使负步长也C连续，ascontiguousarray可复用，实际共享。可用copy后整理成C连续。 [用 strides 和 flags 读出内存布局](index.html#array-strides) · [需要 C 连续时判断是否会复制](index.html#contiguous-copy) · [修改切片会影响原数组吗](index.html#view-copy)
4. **两个参数分别定位批次和时刻** · 1 分。gain[:,None,:]为(2,1,2)，shift[None,:,None]为(1,2,1)。结果[[[102,106],[206,212]],[[150,220],[270,360]]]。直接计算分别用错时刻和通道。 [给每列加不同偏移](index.html#broadcast-columns) · [给每行加不同偏移](index.html#broadcast-rows) · [插入一个长度为 1 的轴](index.html#axis-insert)
5. **把重复设备的位标志逐事件合并** · 0 分。bitwise_or.at得uint8[12,0,11,16]，空事件原样；普通高级索引|=可能丢不同事件的位。 冻结课件没有把ufunc.at推广到按位或，也未讲两组整数位标志合并的行为。 [按重复下标累加每一笔](index.html#add-at)
   当前补充：[按重复下标逐次合并整数位](index.html#bitwise-or-at)。原轮分数保持。
6. **用divmod为跨天坐标的两输出缓冲赋值** · 1 分。day=[[-2,-1,-1,0],[0,1,1,2]]，minute=[[1439,0,1439,0],[1439,0,1,0]]。所有余数非负且能乘回。 [同时要商和余数时怎样提供输出](index.html#divmod-out) · [负数整除与余数的方向](index.html#floor-modulo)
7. **设备时间两键去重保留末行** · 1 分。lexsort稳定排序后同时比较相邻设备和时间，用组尾取原行[5,6,4,2]。空输入时跳过组尾追加。 [按站点分组并稳定排列组内分数](index.html#lexsort-keys) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
8. **允许缺失标记但拒绝无效数值** · 0 分。[[20.5,nan],[nan,3.25],[-1,0]]；单行(1,2)，oops在loose=False下抛ValueError。 未教loose=False让无法转换的坏字段报错，及与缺失填补、行数校验的区别。 [读取指定列并填补所选字段的缺失值](index.html#genfromtxt-usecols) · [读入缺失字段并保留位置](index.html#genfromtxt) · [缺失值读取也可以保留单行轴](index.html#genfromtxt-single-row)
   当前补充：[区分缺失字段和写坏的数字](index.html#genfromtxt-strict)。原轮分数保持。
9. **多项分配的批次轴扩到两个轮次** · 0 分。size=(2,3)输出(2,3,3)，各次行和按n，零n和零p保证对应计数0。size=2与参数轴3冲突并ValueError。 未讲提供显式size并使用多组n和p时，参数能否广播到整个指定形状的检查。 [为每批订单给出独立的次数和类别概率](index.html#multinomial-batches) · [生成分类计数数组](index.html#multinomial-counts)
   当前补充：[为多组类别概率指定共同的采样形状](index.html#multinomial-size-broadcast)。原轮分数保持。
10. **按轴分组求张量逆并恢复两张表** · 0 分。ind=1，逆张量形状 (2,2,4)。沿 readings 轴 1 和逆张量轴 2 收缩，得 [[[4,3],[5,3]],[[4,1],[-2,4]]]。默认 ind=2 时两组大小为 8 和 2，报 LinAlgError。 冻结版缺少 tensorinv 按 ind 分组、前后轴交换和 tensordot 指定两条收缩轴的规则。 [相同的值换一种形状](index.html#reshape) · [批量输入时 dot 和矩阵乘法的轴规则不同](index.html#dot-or-matmul)
   当前补充：[按轴分组求张量的逆](index.html#tensor-inverse)。原轮分数保持。

### 第 50 轮 · 低维输入、沿轴取值与数值接口

原题第 1、3、4、5、7、8、9、10 题已去重，以下为替换后的有效题。

1. **数组构造时用ndmin前置轴** · 0 分。a.shape=(1,2,3)，b.shape=(1,1,3)；二者int16，b是单批次一行三列。 未教np.array的ndmin从已有轴前面补单元素轴。 [形状、维数和元素数](index.html#shape) · [插入一个长度为 1 的轴](index.html#axis-insert)
   当前补充：[创建数组时从前面补轴](index.html#array-ndmin)。原轮分数保持。
2. **小端数值转换而非解释同一字节** · 1 分。大端a=[1,-2]。小端view=[256,-257]；astype保持[1,-2]，字节01 00 fe ff。 [从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame) · [用 dtype 视图按字节读同一段数据](index.html#view-dtype)
3. **用np.put原地写到跨列视图** · 0 分。ret=None，view=[[10,90],[80,60]]，原a=[[10,20,90],[80,50,60]]。扁平位置1、2属于视图自己的逻辑排列。 未教np.put使用目标的扁平下标、原地返回None及非连续视图写回。 [修改切片会影响原数组吗](index.html#view-copy) · [按行或按列遍历后摊平](index.html#layout-orders)
   当前补充：[用 put 一次写几个扁平位置](index.html#put-flat)。原轮分数保持。
4. **广播共用时间表并保留索引维度** · 0 分。峰值列号[[1],[0]]，时间[[200],[100]]，两者(2,1)。去掉keepdims时下标维数不匹配，ValueError。 未讲take_along_axis要求相同的ndim及非取值轴可广播。 [查询最大值的位置](index.html#argmax-axis) · [按每行各自的列下标取值](index.html#take-along-axis)
   当前补充：[为每行下标广播一份共用表](index.html#take-along-broadcast)。原轮分数保持。
5. **整数与浮点倒数的行为** · 0 分。int16倒数[0,-1,1,0]，float32倒数[-.25,-1,1,.5]。整数运算不保留小数。 未讲reciprocal对整数输入保持整数并向零截断，以及对float32输入的dtype。 [逐项取较大的值](index.html#ufunc-elementwise) · [转换类型并核对取值范围](index.html#astype-range) · [数组中的元素是什么类型](index.html#array-dtype)
   当前补充：[先确定 dtype 再逐项取倒数](index.html#reciprocal-dtype)。原轮分数保持。
6. **忽略缺测后ddof按实际个数应用** · 0 分。三行标准差[sqrt(2),nan,2]；只有一条有效观测时分母0，产生RuntimeWarning。 未教nanstd跳过NaN以实际有效计数确定分母和警告。 [直接计算方差并核对分母](index.html#variance)
   当前补充：[标准差按每行的有效计数计算](index.html#nanstd-ddof)。原轮分数保持。
7. **未排序的日志用sorter查最新生效项** · 1 分。pos=[0,1,3,3,4]，通过有序位置的前一项还原原下标，结果[?,B,D,D,A]。并列时间取原表靠后。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [从插入位置换回未排序表的记录下标](index.html#searchsorted-sorter) · [查找有序数组的插入位置](index.html#searchsorted)
8. **autostrip确定状态字段是否包含空格** · 0 分。raw状态=[原样带两侧空格的 OK ,OK]，数量4；clean两项均OK，合计7。 未教genfromtxt的autostrip参数决定是否去字段两端空白。 [查看普通字符串数组的固定长度](index.html#unicode-width) · [将带表头的文本读成结构化记录](index.html#genfromtxt-names)
   当前补充：[读取文本字段时决定是否去空白](index.html#genfromtxt-strip)。原轮分数保持。
9. **用发生率的倒数作为平均等待时间** · 0 分。两调用shape=(3,2)。原scale=rates给均值[2,8]秒；改用1/rates后均值[.5,.125]秒。 未讲Generator.exponential的scale为平均等待时间，而不是发生率。 [用数组指定均匀采样的上下界](index.html#uniform-bounds)
   当前补充：[给指数采样传入平均等待时间](index.html#exponential-scale)。原轮分数保持。
10. **批量求逆失败后逐矩阵保留成功位置** · 0 分。本机整批inv遇第二项奇异抛LinAlgError。逐矩阵捕获，ok=[T,F,T]，首项diag(.5,.25)，中项全nan，末项仍是交换矩阵。 未讲inv的批处理输入、某个奇异项令整次调用出错、LinAlgError与逐项策略。 [解方程并验算残差](index.html#linear-solve)
   当前补充：[检查批量求逆中的奇异项](index.html#inverse-batch)。原轮分数保持。

### 第 51 轮 · 数组边界、状态别名与接口参数

原题第 1、2、3、4、5、6、7、8、10 题已去重，以下为替换后的有效题。

1. **零维数组与 item 返回类型** · 0 分。两行分别是 () False 和 int16 int。无参 item 对两个元素抛 ValueError；item(1) 得 Python int 38。 冻结版未教 np.isscalar、零维整数数组的 a[()]，以及 item() 有无索引时的约定。 [一个数也可以是零维数组](index.html#zero-dimensional-array) · [取出一个数时，NumPy 标量是什么](index.html#numpy-scalar)
   当前补充：[取出一个数时，NumPy 标量是什么](index.html#numpy-scalar)。原轮分数保持。
2. **二维布尔掩码消费两个轴** · 1 分。picked 为 [[10,11],[14,15],[22,23]]，shape=(3,2)。补末轴后掩码长度与通道轴不符，IndexError。 [布尔掩码怎样选行或选值](index.html#mask-axes)
3. **空轴参与三维广播** · 0 分。第一处 shape=(2,0,3)，size=0；第二处长度 2 与 0 冲突，ValueError。 冻结版只在非零长度的例子解释扩展，未明确 1 与 0 的输出长度为 0。 [给每列加不同偏移](index.html#broadcast-columns) · [两组数两两组合成表](index.html#broadcast-grid) · [先找出冲突的轴](index.html#broadcast-mismatch)
   当前补充：[先找出冲突的轴](index.html#broadcast-mismatch)。原轮分数保持。
4. **较宽 out 无法挽回逐项平方溢出** · 1 分。wide 为 float64 但值是 inf；显式 dtype 路径为 float64、有有限值，值等于 2**140。 [同时检查 ufunc 的计算类型和输出存储类型](index.html#ufunc-dtype-out) · [局部设置浮点异常处理](index.html#errstate)
5. **加权均值附带权重和** · 0 分。mean=[9.5,11.5]，total_weight=[4,4]，两项均为 (2,)；省略 axis 后权重不同形，TypeError。 冻结版未解释显式权重配合 axis=None 时需要与输入同形，以及违例的 TypeError。 [沿一个轴给观测分配权重](index.html#weighted-average) · [用返回的权重和合并加权均值](index.html#average-weight-totals)
   当前补充：[用返回的权重和合并加权均值](index.html#average-weight-totals)。原轮分数保持。
6. **用 block 拼矩阵块** · 0 分。输出 [[1,2,10],[3,4,20],[30,40,90]]，shape=(3,3)。right.ravel 被解释成单行，与两行 core 无法横拼。 冻结版未讲 block 的列表嵌套层级、由末轴向前拼接和低维输入前补长度 1 的轴。 [沿已有轴连接数据](index.html#concatenate)
   当前补充：[按嵌套列表拼接矩阵块](index.html#block-layout)。原轮分数保持。
7. **moveaxis 同时移动多个轴** · 0 分。both=(5,3,2,4)，steps=(5,3,4,2)；both[3,1,0,2] = a[0,1,2,3] = 33。 冻结版只有单轴演示，未讲多轴 source 用原编号、destination 用最终编号。 [移动一条轴时保持其他轴的相对顺序](index.html#moveaxis)
   当前补充：[移动一条轴时保持其他轴的相对顺序](index.html#moveaxis)。原轮分数保持。
8. **导出自定义注释前缀后再读入** · 0 分。前两行分别为 // device,count 和 // unit=count，其后是 17,3 和 18,5。comments='//' 跳过两行并读得 (2,2) int64，默认 # 时 ValueError。 冻结版只讲默认前缀与关闭前缀，未讲多行 header 的每行前缀以及 loadtxt 显式 comments 匹配。 [写出保留指定小数位的文本](index.html#savetxt)
   当前补充：[写出保留指定小数位的文本](index.html#savetxt)。原轮分数保持。
9. **传入生成器后两处调用共享状态** · 0 分。local is rng 为 True；ref is rng 为 False；两次复现比较都为 True。local 与 rng 推进同一状态。 冻结版未讲 default_rng 直接返回传入的 Generator。 [重现连续两次抽样](index.html#random-state)
   当前补充：[重现连续两次抽样](index.html#random-state)。原轮分数保持。
10. **伪逆保值阈值及两个参数的冲突** · 0 分。rtol=1/16 保留 4 的倒数，舍弃等于阈值的 0.25；rtol=1/32 两项都保留，结果分别为 diag(.25,0) 和 diag(.25,4)。同时传入两个参数会报错。 冻结版只讲 rcond，未讲 rtol 和相互排斥的 ValueError。 [用 rcond 决定伪逆保留哪些奇异值](index.html#pinv-cutoff)
   当前补充：[用 rcond 决定伪逆保留哪些奇异值](index.html#pinv-cutoff)。原轮分数保持。

### 第 52 轮 · 单处变更的行为与参数校验

原题第 1、2、3、5、6、7、8、9 题已去重，以下为替换后的有效题。

1. **整数解释为哪种时间间隔单位** · 0 分。分钟输入转秒得到 [60,-60,120]，秒输入得到 [1,-1,2]，最终均 int64。 冻结版只讲整数到秒级时长、时间类型间的单位推进，未明确时长转整数返回当前单位计数。 [时间点加偏移时保留实际精度](index.html#datetime-offset-add) · [让两种时间刻度能精确合并](index.html#datetime-common-unit)
   当前补充：[分清经过时间与跨过的日期](index.html#datetime-duration)。原轮分数保持。
2. **未选中的 choose 候选也参与广播** · 0 分。两版均 (2,3)。编号 0 得 [[40,40,40],[60,60,60]]，编号 1 的两行都是 [10,20,30]。 冻结版未讲 choose 的选择器和所有选项共同广播的规则。 [给每列加不同偏移](index.html#broadcast-columns) · [两组数两两组合成表](index.html#broadcast-grid)
   当前补充：[按整数选择器从多个方案逐项选值](index.html#choose-broadcast)。原轮分数保持。
3. **expand_dims 的多轴位置针对最终形状** · 0 分。axis=(3,0) 得 (1,2,3,1)，(2,0) 得 (1,2,1,3)，前者满足轴顺序。 冻结版未教 expand_dims 用元组一次插轴，轴号指定的是结果中的位置。 [插入一个长度为 1 的轴](index.html#axis-insert)
   当前补充：[插入一个长度为 1 的轴](index.html#axis-insert)。原轮分数保持。
4. **带掩码除法写入原输入或独立 out** · 1 分。用独立缓冲时 reported=[.5,-1,2]，used 原样；使用 used 时两者共享最终 [.5,8,2]。 [只在指定位置做除法](index.html#ufunc-where) · [用 out 复用结果数组](index.html#ufunc-out) · [重叠输入输出仍按等价逐项结果计算](index.html#ufunc-overlap)
5. **有符号极差回绕及对所得字节重解释** · 0 分。ptp 得 int8 [-46,25]；uint8 view 得 [210,25]。 冻结版未教 ptp 沿轴取最大值减最小值并保留输入 dtype。 [在整数运算前扩大范围](index.html#integer-overflow) · [用 dtype 视图按字节读同一段数据](index.html#view-dtype)
   当前补充：[极差计算沿用整数 dtype](index.html#ptp-integer)。原轮分数保持。
6. **一维数组横拼时是否会转换为列** · 0 分。hstack 两类输入的维数不同会报错；column_stack 得 [[4,8,0],[3,6,1],[5,10,1]]。 冻结版未解释 hstack 和 column_stack 的不同维数约定。 [插入一个长度为 1 的轴](index.html#axis-insert) · [沿已有轴连接数据](index.html#concatenate)
   当前补充：[给二维表追加一维标签列](index.html#columns-stack)。原轮分数保持。
7. **argpartition 的位置不够保证前三项** · 1 分。kth=1 只保证前两项为 44、51；kth=3 时 [:3] 正好包含全部三个最小值，内部顺序未指定。 [用 argpartition 取出每行的前 k 个候选](index.html#argpartition-topk)
8. **fromstring 的文本分隔符必须匹配** · 0 分。sep=',' 得 int64 [12,7,9]，逗号周围的空白被接受。sep=' ' 遇到逗号，原生 2.4.6 抛 ValueError。 冻结版未讲 fromstring 的非空 sep、空白处理和不能完整解析时的错误。 [读取带表头的数值文本](index.html#loadtxt)
   当前补充：[从一个字符串读取一维数值](index.html#fromstring-text)。原轮分数保持。
9. **standard_normal 的 shape 由 out 或显式 size 约束** · 0 分。size=None 时返回 float32 的同一 (2,3) 缓冲区；size=(3,2) 虽总元素数相同，仍报 ValueError。 冻结版未讲 standard_normal 的 out 以及 size=None 优先用其形状。 [生成 float32 的标准正态样本](index.html#normal-dtype) · [生成随机数组时让 dtype 匹配输出缓冲](index.html#random-out-dtype)
   当前补充：[生成 float32 的标准正态样本](index.html#normal-dtype)。原轮分数保持。
10. **norm 按行的向量 1 范数与矩阵 1 范数** · 0 分。给 axis=1 得 (2,) 的 [7,8]；不传轴，二维输入整个矩阵的 1 范数是列和中较大的 10。 冻结版未讲 axis=None 的二维矩阵 ord=1 规则及最大绝对列和。 [用不同范数度量向量](index.html#vector-norm) · [按批次计算整张矩阵的 Frobenius 范数](index.html#matrix-frobenius)
   当前补充：[按批次计算整张矩阵的 Frobenius 范数](index.html#matrix-frobenius)。原轮分数保持。

### 第 53 轮 · 选择实现、输出约定与数值意义

原题第 1、4、5、6、7、8、9 题已去重，以下为替换后的有效题。

1. **可变长文本连接并保留缺失标记** · 0 分。A 为 ['id:A12','id:nan','id:nan']，B 中间仍为 np.nan，其他两项分别为 'id:A12' 和 'id:nan'。 冻结版未讲 StringDType 的 na_object 设置及同 dtype 下 strings.add 的缺失传播。 [在定宽和可变长字符串之间选择](index.html#variable-strings)
   当前补充：[给字符串加前缀并保留缺失标记](index.html#string-missing-add)。原轮分数保持。
2. **take 与 take_along_axis 对索引形状的解释** · 0 分。take 得 (3,3,2)，第一项 [[13,10],[11,11],[10,12]]；take_along_axis 得 (3,2) 及 [[13,10],[21,21],[30,32]]。 冻结版未讲 take 用整个索引形状替换被索引的轴。 [用 take 明确指定越界下标的处理方式](index.html#take-modes) · [按每行各自的列下标取值](index.html#take-along-axis) · [为每行下标广播一份共用表](index.html#take-along-broadcast)
   当前补充：[用 take 明确指定越界下标的处理方式](index.html#take-modes)。原轮分数保持。
3. **复制式 tile 与只读广播** · 0 分。tile 与源独立，可写第二行；广播的三行都会读到 base[0] 的新值 9，直接写 ValueError。 冻结版未讲 np.tile 重复数据并形成新的可写数组。 [区分广播视图和运算结果的内存](index.html#broadcast-memory) · [修改切片会影响原数组吗](index.html#view-copy)
   当前补充：[重复默认配置并分配独立存储](index.html#tile-owned)。原轮分数保持。
4. **divmod 的可选输出缓冲区** · 1 分。两版商矩阵 [[2,2],[3,3]]，余数都 [[1,1],[2,2]]。buffer_a 为商，buffer_b 为余数，相应返回对象引用原缓冲。 [同时要商和余数时怎样提供输出](index.html#divmod-out) · [给每列加不同偏移](index.html#broadcast-columns)
5. **累计和开头保留初值以覆盖空区间** · 0 分。reduceat 得 [9,6,21]，cumulative_sum 的前缀为 [0,4,9,15,22,30]，边界做差 [9,0,21]。 题面指定的 np.cumulative_sum(include_initial=True) 未讲。 [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments)
   当前补充：[区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments)。原轮分数保持。
6. **读取结构化单行时 unpack 改变返回类型** · 0 分。A 是 shape=(1,) 的记录数组；B 是两个数组的列表，分别 int32 [42] 和 float64 [18.5]。 冻结版只讲普通二维文本结果的 unpack，未讲结构化输入返回按字段分开的数组列表。 [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records) · [只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols)
   当前补充：[只转换指定数值列，并保留给定顺序](index.html#loadtxt-usecols)。原轮分数保持。
7. **unique_counts 与 unique 对 NaN 的分组不同** · 0 分。A 三组，有限值 1、2 的计数分别 1、2，NaN 计数 2。B 四组，各 NaN 占单独一组，分别计数 1。 冻结版未讲 unique 的 equal_nan 与 unique_counts 固定采用的 NaN 分组语义。 [统计每种标签并恢复原顺序](index.html#unique)
   当前补充：[分清缺失值的去重与计数](index.html#unique-nan-counts)。原轮分数保持。
8. **有限库存无放回与概率分类计数** · 1 分。两者均 (6,3)，每组和为 5。只有 multivariate_hypergeometric 保证各类不超过初始库存。 [生成分类计数数组](index.html#multinomial-counts) · [从有限库存按类返回无放回计数](index.html#hypergeometric-inventory)
9. **向量与矩阵的无穷范数** · 0 分。逐项绝对值最大值 [4,4]，接受两张；逐矩阵绝对行和最大值 [6,4]，只接受第二张。 冻结版未教 matrix_norm 与 vector_norm 公共入口、axis 元组及其无穷范数定义。 [按批次计算整张矩阵的 Frobenius 范数](index.html#matrix-frobenius)
   当前补充：[按批次计算整张矩阵的 Frobenius 范数](index.html#matrix-frobenius)。原轮分数保持。
10. **对称矩阵的特征值和奇异值不能互代** · 0 分。eigvalsh 得 [-1,5]，拒绝；svdvals 得 [5,1]，错误放行。 冻结版未讲题面明确使用的 svdvals，也未刻意说明奇异值非负，不能用于检测负特征值。 [让 eigvalsh 读取可信的半边矩阵](index.html#eigvalsh-triangle) · [从 SVD 的三个返回值重建矩形矩阵](index.html#svd-shapes) · [用 rcond 决定伪逆保留哪些奇异值](index.html#pinv-cutoff)
   当前补充：[从 SVD 的三个返回值重建矩形矩阵](index.html#svd-shapes)。原轮分数保持。

### 第 54 轮 · 边界输入、布局与读写可靠性

原题第 1、3、4、7、9、10 题已去重，以下为替换后的有效题。

1. **只从末尾裁去连续全零行** · 1 分。沿列用 any(records != 0, axis=1)，对结果作 flatnonzero 并取最后位置加 1。示例切至 4，全零或空表切至 0，保留列数和 dtype。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [用区间取一段](index.html#slicing) · [布尔掩码怎样选行或选值](index.html#mask-axes)
2. **浮点数组转 int16 要保留所有元素原值** · 0 分。astype(casting='same_value') 允许整数值和 -32768 边界，遇小数、32768、NaN 时 ValueError。 冻结版未教 NumPy 2.4 的 same_value 检查实际元素和具体失败类型。 [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[允许保值的窄类型转换](index.html#astype-same-value)。原轮分数保持。
3. **分块数超过行数时保留空块** · 1 分。五行分给三人是 (2,2),(2,2),(1,2)。七块时首五块 (1,2)，末两块 (0,2)。 [沿已有轴拆分成多个数组](index.html#split-batches)
4. **按日期轴计算完整窗口总量** · 1 分。可按列做 int64 cumsum 后在首行补零，prefix[days:]-prefix[:-days] 得 [[3,30],[5,50],[7,70]]，宽度过大返回 (0,2)。 [组合应用 · 用累计和计算窗口均值](index.html#moving-average) · [累计值也需要足够宽的类型](index.html#cumsum-dtype) · [分别选择行与列](index.html#two-axis-index)
5. **方阵按行求份额并保留零行** · 1 分。结果 [[.25,.75,0],[nan,nan,nan],[.25,.25,.5]]。空批次仍为 (0,3)。keepdims 将每行总量留作列向量，掩码跳过零分母。 [逐行归一化时防止广播悄悄改了列](index.html#row-normalization) · [只在指定位置做除法](index.html#ufunc-where) · [没有元素的最小值与没有输出位置不同](index.html#min-empty)
6. **同时归约日期轴和商品轴，空输入产出零** · 1 分。完整表为 [24,42]，无日期或无商品均为 [0,0]，结果都是一维 int64。 [一次归约多个轴](index.html#sum-axis-tuple) · [没有元素的最小值与没有输出位置不同](index.html#min-empty) · [用小整数存储时，求和在哪种类型中累计](index.html#sum-accumulator)
7. **压缩 NPZ 归档保留成员布局** · 0 分。用 savez_compressed(..., allow_pickle=False, totals=..., labels=...)；np.load 按键读回与原始形状/dtype 一致，禁用 pickle 写对象数组报错。 冻结版未讲题面要求的压缩归档写入接口 savez_compressed，及关闭 pickle 后写对象字段的异常。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [判断 NPZ 的对象成员何时需要 pickle](index.html#npz-object-members)
   当前补充：[在内存中读写 .npy 和 .npz](index.html#numpy-binary)。原轮分数保持。
8. **缺测成绩排最后且降序稳定** · 1 分。用 isnan 按原序分出有效位置和缺失位置，只对有效位置按负分数做稳定排序，再拼回原序缺失位置。结果 [1,3,2,0,4]，空时两部分都空。 [筛选可用的有限读数](index.html#nan-finite-mask) · [用同一组索引重排姓名和分数](index.html#argsort-stable) · [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [沿已有轴连接数据](index.html#concatenate)
9. **每列的闭区间上一点或多点抽样** · 1 分。integers(low, high, size=(draws,3), endpoint=True) 满足含端点，low==high 的列固定。零轮可显式建 (0,3) 空整数数组。 [每列用不同的随机整数范围](index.html#integers-per-column) · [用生成器模拟掷骰子](index.html#random-generator) · [先按形状准备初值](index.html#filled-arrays)
10. **实对称矩阵的单位特征向量按行返回** · 0 分。eigh 的特征值升序，向量按列。转置排成行，通过特征方程和正交性验证，非方阵 LinAlgError。 冻结版未讲特征值重合时该特征空间的正交基可变，及 eigh 对非方阵的异常。 [用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors) · [预测矩阵与向量相乘的形状](index.html#matmul-shapes) · [检查批量求逆中的奇异项](index.html#inverse-batch)
   当前补充：[用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors)。原轮分数保持。

### 第 55 轮 · 数组处理与可组合的 NumPy 规则

原题第 1、2、3、4、8、9、10 题已去重，以下为替换后的有效题。

1. **变长编号替换后仍能筛到完整前缀** · 1 分。使用 StringDType 保留 'ST-07'，按前缀筛得到 ['ST-07']。默认 U2 的新值截成 'ST'。 [在定宽和可变长字符串之间选择](index.html#variable-strings) · [用布尔数组按条件筛选](index.html#mask-select)
2. **按帧汇总和写回下偏移对角线** · 1 分。取行 [1,2]、列 [0,1]，两帧分别 [2,5]、[8,11]，和为 [7,19]；成对高级索引直接改原数组。 [从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal) · [行列下标配对与交叉取值](index.html#index-pairs) · [用 axis 选择合计方向](index.html#sum-axis)
3. **给每个站点应用自身通道权重并求和** · 1 分。用 (readings * weights[:,None,:]).sum(axis=-1) 得 [[4,10],[16,6]]，比较 >=10 得 [[F,T],[T,F]]。 [给每行加不同偏移](index.html#broadcast-rows) · [插入一个长度为 1 的轴](index.html#axis-insert) · [用 axis 选择合计方向](index.html#sum-axis)
4. **按题给累计持续时间规则求阈值** · 1 分。argsort 重排读数和时长，cumsum 得 [1,6,8]，searchsorted(..., side='left') 找 6 的位置，所以阈值 20，结果 [20,40]。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [查看每天的累计值](index.html#cumsum-axis) · [查找有序数组的插入位置](index.html#searchsorted) · [用布尔数组按条件筛选](index.html#mask-select)
5. **掩码最大值并把全无效行标为 NaN** · 1 分。max 使用 initial=-inf，随后用 where(good.any(axis=1), peak, np.nan)，结果 [-6,nan]。 [带条件求最大值时怎样选 initial](index.html#masked-max) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [用 where 查找位置和选择值](index.html#where)
6. **先编码再筛有效记录，保留所有设备** · 1 分。设备 ['A','B','C']，汇总 [3,5,0]。对有效位同时选择编码和权重，minlength 留住尾部空组。 [统计每种标签并恢复原顺序](index.html#unique) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [用布尔数组按条件筛选](index.html#mask-select)
7. **单行结构化 CSV 保留记录轴和缺失位** · 1 分。给 genfromtxt 明确字段类型、表头、NA、NaN，读后 reshape(-1) 得一条记录。按 isnan 筛出编号 42。 [将带表头的文本读成结构化记录](index.html#genfromtxt-names) · [读入缺失字段并保留位置](index.html#genfromtxt) · [相同的值换一种形状](index.html#reshape)
8. **裁剪越界邻居下标再向量化求均值** · 1 分。先得到 [[-1,1],[1,3]]，用 clip 将其改为 [[0,1],[1,2]]，直接整数索引得到 [[10,20],[20,40]]，均值分别 15、30。 [两组数两两组合成表](index.html#broadcast-grid) · [裁剪之前检查广播后每组上下界](index.html#clip-bounds) · [用二维整数下标选取整行](index.html#integer-index-shape) · [计算平均值和标准差](index.html#mean-std-ddof)
9. **三角分布的采样参数与广播** · 0 分。triangular(left,mode,right,size=(4,2)) 加两列基准，范围分别 [8,13]、[100,104]，mode 与 left 相等合法，因为 left < right。 冻结版未讲 triangular 的三个参数及允许众数等于边界的输入约束。 [为每列指定不同的正态分布](index.html#normal-broadcast)
   当前补充：[给三角采样指定下界、众数和上界](index.html#triangular-interval)。原轮分数保持。
10. **按每个矩阵的最大奇异值取相对阈值** · 1 分。用 svd(compute_uv=False) 取 [[100,1],[2,1]]，各行与首项的 5% 比较，再沿末轴计数，得到 [1,2]。 [用 rcond 决定伪逆保留哪些奇异值](index.html#pinv-cutoff) · [从 SVD 的三个返回值重建矩形矩阵](index.html#svd-shapes) · [对照绝对与相对阈值判断矩阵秩](index.html#matrix-rank-threshold)

### 第 56 轮 · 数组流程、采样与矩阵构造

原题第 1、2、3、6、7、8、9、10 题已去重，以下为替换后的有效题。

1. **按非负整数上限选最小 dtype** · 0 分。255 用 uint8，256 用 uint16。先用 max 选最大标量；整个一维数组传 min_scalar_type 返回输入 dtype int64。 未讲 min_scalar_type 选择标量类型和传非零维数组的行为。 [转换类型并核对取值范围](index.html#astype-range) · [查询最大值的位置](index.html#argmax-axis)
   当前补充：[按标量的值选择较窄的整数类型](index.html#min-scalar-type)。原轮分数保持。
2. **只去掉指定的多个单元素轴** · 0 分。squeeze(...,axis=(0,-1)) 得 (4,1) 及 [[0],[1],[2],[3]]；末轴变长 2 后 ValueError。 未讲 squeeze 可用元组指定多条轴及负轴编号。 [去掉长度为 1 的轴](index.html#squeeze-axis) · [用位置取一个值](index.html#index-first)
   当前补充：[去掉长度为 1 的轴](index.html#squeeze-axis)。原轮分数保持。
3. **只凭 shape 判断广播和空轴** · 0 分。broadcast_shapes 给 (3,0,5)，校准中间轴为 4 时第 2 轴冲突而抛 ValueError。 未讲 broadcast_shapes 直接接收 shape 元组。 [给每列加不同偏移](index.html#broadcast-columns) · [先找出冲突的轴](index.html#broadcast-mismatch)
   当前补充：[只用形状判断广播结果](index.html#broadcast-shapes-only)。原轮分数保持。
4. **首次刷新前缀最低值的位置** · 1 分。minimum.accumulate 为 [[8,8,7,7,6],[5,4,4,4,3]]。将当前值与上一列累计结果比较，True 位分别为 [2,4] 与 [1,4]。 [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [用区间取一段](index.html#slicing)
5. **按每条有效读数的权重归约多个轴** · 1 分。nanmean(axis=(0,2),keepdims=True) 给 [[[8],[9]]]。对第一天先求各设备均值再平均会给 6.75；保轴广播后 shape 保持 (2,2,2)。 [筛选可用的有限读数](index.html#nan-finite-mask) · [一次归约多个轴](index.html#sum-axis-tuple) · [保留聚合后的轴](index.html#keepdims) · [给每列加不同偏移](index.html#broadcast-columns)
6. **拼接时同时限定结果类型和转换规则** · 0 分。int16 可 safe 转 float32；int32 的 16777217 对 safe 报 TypeError，same_kind 则成功并舍入为 16777216。 未教 concatenate 的 dtype 与 casting 联用，以及 same_kind 允许该转换。 [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype) · [转换类型并核对取值范围](index.html#astype-range) · [数值变大后，加一可能被舍入掉](index.html#float32-spacing)
   当前补充：[为拼接指定能保留整数编号的类型](index.html#concatenate-dtype)。原轮分数保持。
7. **找名单对称差并标新增和删除** · 1 分。可以用 unique(concatenate(...)) 建全集，再用集合两侧各自的 isin 或广播布尔比较。仅命中一侧得到 [1,3,4,5]，新增 [3,5]，移除 [1,4]。 [统计每种标签并恢复原顺序](index.html#unique) · [沿已有轴连接数据](index.html#concatenate) · [两组数两两组合成表](index.html#broadcast-grid) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [用布尔数组按条件筛选](index.html#mask-select)
8. **含双引号的结构化文本读入** · 0 分。name=['A, west','B#2','C "lab"']，count=[7,9,11]。 未讲 quotechar 启用后成对双引号转成一个字面引号。 [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records)
   当前补充：[读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records)。原轮分数保持。
9. **不放回抽检返回第一类件数** · 0 分。hypergeometric(4,3,5,size=8) 结果 (8,)，次品计数在 2 到 4 间。 未讲 Generator.hypergeometric 的两类参数和只返回第一类计数。 [从有限库存按类返回无放回计数](index.html#hypergeometric-inventory)
   当前补充：[不放回抽取并统计其中一类](index.html#hypergeometric-first)。原轮分数保持。
10. **kron 调整分块，而 outer 先展平** · 0 分。kron 得 (4,6) 的分块表。outer 得 (6,4)，第 2 个下标那行是 [2,4,6,8]。 未讲 np.kron，以及并列出现的 np.outer 会展开两输入。 [用 outer 比较两组元素的所有配对](index.html#ufunc-outer) · [按嵌套列表拼接矩阵块](index.html#block-layout)
   当前补充：[把每个矩阵元素展开成一块](index.html#kron-blocks)。原轮分数保持。

### 第 57 轮 · 接口参数与运行诊断

原题第 1、2、3、5、6、7、8、9 题已去重，以下为替换后的有效题。

1. **判断 dtype 所属类别** · 0 分。kind='signed integer' 为 False；kind='integral' 为 True，uint16 属于整型。 未讲 isdtype 的类别判断及 integral 覆盖有符号和无符号整数。 [数组中的元素是什么类型](index.html#array-dtype) · [转换类型并核对取值范围](index.html#astype-range)
   当前补充：[检查数组的 dtype 类别](index.html#isdtype-category)。原轮分数保持。
2. **rot90 的旋转轴交换方向** · 0 分。(0,1) 给 [[3,6],[2,5],[1,4]]，(1,0) 给 [[4,1],[5,2],[6,3]]，两种都是 (3,2,2)。 未讲 rot90 的 axes 参数方向约定。 [交换行轴和列轴](index.html#transpose) · [沿一条或多条轴反转视图](index.html#flip-view)
   当前补充：[按两个图像轴旋转矩阵](index.html#rot90-axes)。原轮分数保持。
3. **合并后的共同 dtype 决定唯一项排序** · 0 分。整数为 i 与 [2,3,10]；混入文本为 U 与 ['10','2','3']。 未讲 union1d 将输入展平合并并去重排序，以及整数与 Unicode 合并后的文本结果。 [统计每种标签并恢复原顺序](index.html#unique) · [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype)
   当前补充：[区分集合运算和逐位置过滤](index.html#set-union-diff)。原轮分数保持。
4. **梯度边界的一阶二阶差分** · 0 分。edge_order=1 为 [1,2,4,5]，2 为 [0,2,4,6]。阈值 5.5，后者发告警。 未讲 gradient 的内点中心差分及 edge_order 只更改边界。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison)
   当前补充：[改变梯度估计的边界规则](index.html#gradient-edge-order)。原轮分数保持。
5. **nanmedian 在不同轴上跳过 NaN** · 0 分。axis=0 得 [3,8,8]；axis=1 得 [4,nan,8] 并有 RuntimeWarning。 未讲 nanmedian 及整组缺失警告。 [跳过 NaN 求每行最小值](index.html#nanmin-rows) · [分位数可以位于两个观测值之间](index.html#quantile-linear)
   当前补充：[沿一条轴取有效数的中位数](index.html#nanmedian-axis)。原轮分数保持。
6. **读取转换器只处理某列或处理所有列** · 0 分。字典只变第二列，结果 [[200,.25],[400,.5]]；单 callable 应用于每列，结果 [[2,.25],[4,.5]]。 未讲 loadtxt 给 converters 直接传 callable 会应用于每列。 [读取文本时按不同转换器解析字段](index.html#loadtxt-converters)
   当前补充：[读取文本时按不同转换器解析字段](index.html#loadtxt-converters)。原轮分数保持。
7. **环形采样的中心与集中参数** · 0 分。mu=0，kappa=0 是圆周均匀；kappa=4 的分布集中在 0 附近。示例 2.4.6 用特定种子实测均值约为 0.00 和 0.86。 未讲 vonmises 的 mu、kappa 与 kappa=0 的行为。 [生成均匀样本和正态样本](index.html#random-distributions) · [重现连续两次抽样](index.html#random-state)
   当前补充：[给圆周采样指定中心和集中程度](index.html#vonmises-angles)。原轮分数保持。
8. **一般实矩阵可能产出复特征值** · 0 分。在冻结运行时第一组 [−0.5j,0.5j]，iscomplexobj 为 True；第二组 [−.5,.5] 且返回实 dtype，可直接写实数列。 未讲 eigvals 的只读特征值入口与 iscomplexobj 判断 dtype。 [把 eig 返回的特征值和向量按列对应](index.html#eig-columns)
   当前补充：[把 eig 返回的特征值和向量按列对应](index.html#eig-columns)。原轮分数保持。
9. **解包时沿每行裁去末尾位** · 0 分。负 5 留下每行开头的 11 位，shape=(2,11)；正 5 留开头 5 位，shape=(2,5)。 冻结版未讲 unpackbits 的负 count 去掉每个所选轴末尾相应位数。 [把每行布尔标记编码成字节](index.html#mask-packbits)
   当前补充：[把每行布尔标记编码成字节](index.html#mask-packbits)。原轮分数保持。
10. **实数 FFT 长度决定参与元素和输出形状** · 0 分。n=2 裁掉尾部，输出 (2,) 且零频为 3。n=4 补零，结果 (3,) 且零频为 6。 未讲 rfft 的 n 裁剪/补零、实数输出长度 n//2+1 及默认变换的零频。 [形状、维数和元素数](index.html#shape) · [给数组边缘补上固定值](index.html#pad-constant)
   当前补充：[改变实数 FFT 的变换长度](index.html#rfft-length)。原轮分数保持。

### 第 58 轮 · 两种写法的数组与数值行为

原题第 1、2、3、4、5、6、7、8、9、10 题已去重，以下为替换后的有效题。

1. **共用运算 dtype 与 common_type** · 0 分。common_type 给标量类 np.float64；result_type 给 dtype('float32')。 未讲 common_type 的返回类型和整数参与时的浮点下限。 [数组中的元素是什么类型](index.html#array-dtype) · [预测 NumPy 2 的运算类型](index.html#numpy2-promotion)
   当前补充：[选择浮点缓冲的共同计算类型](index.html#common-type)。原轮分数保持。
2. **复数缺测的逐分量比较** · 0 分。array_equal 直接比较为 True；分别比较实虚部为 False；形状 (2,) 与 (2,1) 为 False。 未讲 array_equal 需要相同 shape，以及 equal_nan=True 对复数的任一分量规则。 [按容差比较浮点数](index.html#float-isclose) · [筛选可用的有限读数](index.html#nan-finite-mask)
   当前补充：[逐个复数比较与逐分量比较的区别](index.html#array-equal-complex)。原轮分数保持。
3. **extract 将条件与数据各按 C 顺序展开** · 0 分。保留原掩码得到 [20,11,12]，同转置掩码得到 [11,21,12]。两者 (3,) int16。 未讲 extract 独立展平数据和掩码，可匹配总数相同但形状不同的输入。 [按行或按列遍历后摊平](index.html#layout-orders) · [交换行轴和列轴](index.html#transpose) · [布尔掩码怎样选行或选值](index.html#mask-axes)
   当前补充：[条件和数据按各自的 C 顺序展开](index.html#extract-flat-mask)。原轮分数保持。
4. **广播对象耗尽后重置迭代** · 0 分。shape=(2,3)。首项 (10,1)，随后 [(10,2),(10,3),(20,1),(20,2),(20,3)]，耗尽时得 None。reset 后再次得到首项。 未讲 np.broadcast 逐位置返回配对元组和 reset。 [两组数两两组合成表](index.html#broadcast-grid) · [按行或按列遍历后摊平](index.html#layout-orders)
   当前补充：[按广播位置遍历输入配对](index.html#broadcast-pairs)。原轮分数保持。
5. **二阶差分的历史值补齐位置** · 0 分。补一项得到 [1,1,1]；补两项得到 [2,1,1,1]，保留四个时刻。 未讲 n 表示重复差分，prepend 在第一次差分前拼接一次。 [沿指定轴计算相邻记录的变化](index.html#diff-axis)
   当前补充：[沿指定轴计算相邻记录的变化](index.html#diff-axis)。原轮分数保持。
6. **不同值的差集与按原位置过滤** · 0 分。差集给 [2,7]；逐位置检查名单得到 [7,2,7,2]。 题面要求预测 setdiff1d，冻结版未教其默认去重与排序。 [统计每种标签并恢复原顺序](index.html#unique) · [用布尔数组按条件筛选](index.html#mask-select) · [两组数两两组合成表](index.html#broadcast-grid)
   当前补充：[区分集合运算和逐位置过滤](index.html#set-union-diff)。原轮分数保持。
7. **分区函数返回副本或原地修改** · 0 分。np.partition 返回副本，ndarray.partition 返回 None 且改写数组；两种结果后三项都是 [55,60,70] 的某个排列。 未教两个 partition 入口的返回值和修改约定。 [用 argpartition 取出每行的前 k 个候选](index.html#argpartition-topk) · [排序时保留原数组还是就地修改](index.html#sort-copy-inplace)
   当前补充：[就地分区与分区副本](index.html#partition-inplace)。原轮分数保持。
8. **保存路径追加后缀，打开的文件名保持原样** · 0 分。写出 by_path.bin.npy 和 by_stream.bin。第一个原路径不存在；实际名和二进制文件路径都读得 [[2,4]] int16。 未讲 np.save 接收路径时自动追加 .npy，以及文件对象路径不会变化。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary)
   当前补充：[在内存中读写 .npy 和 .npz](index.html#numpy-binary)。原轮分数保持。
9. **几何采样包含成功那一次** · 0 分。p=1 得四个零次失败（geometric 返回 1）；p=0 抛 ValueError。 未讲 geometric 的计数从 1 开始以及 p=0 不合法。 [用生成器模拟掷骰子](index.html#random-generator) · [用二项分布模拟多次独立试验的成功次数](index.html#binomial-count)
   当前补充：[区分首次成功的位置和失败次数](index.html#random-geometric)。原轮分数保持。
10. **矩阵连乘只允许首尾是一维** · 0 分。multi_dot 将两端当向量，给标量 38；把一维权重放中间抛 LinAlgError。 未讲 multi_dot 的一维端点和中间必须二维的约定。 [预测矩阵与向量相乘的形状](index.html#matmul-shapes) · [批量输入时 dot 和矩阵乘法的轴规则不同](index.html#dot-or-matmul)
   当前补充：[矩阵连乘的两个端点可以是一维向量](index.html#multi-dot-ends)。原轮分数保持。

### 第 59 轮 · 数据处理及公开接口选型

原题第 1、2、3、4、7、8、9、10 题已去重，以下为替换后的有效题。

1. **逐元素遍历同时获得完整坐标** · 0 分。二维输入取 [((1,0),9),((1,1),8)]，零维输入只取 [((),9)]。 未讲 ndenumerate 的坐标和值元组，以及零维唯一坐标 ()。 [一个数也可以是零维数组](index.html#zero-dimensional-array) · [找出所有并列最大值的坐标](index.html#max-coordinates)
   当前补充：[遍历元素时同时获得完整坐标](index.html#ndenumerate-coordinates)。原轮分数保持。
2. **日历月长度要在日精度下比较** · 0 分。将相邻月初都转为日后作差得到 [29,31]；先作差得到一月，再转固定日单位是 [30,30]。 未讲日历月单位的时长强制转为固定日单位采用平均长度。 [分清经过时间与跨过的日期](index.html#datetime-duration) · [时间点加偏移时保留实际精度](index.html#datetime-offset-add)
   当前补充：[分清经过时间与跨过的日期](index.html#datetime-duration)。原轮分数保持。
3. **用 tolist 递归转换维度和数值类型** · 0 分。矩阵转成 Python int 的嵌套列表，零维直接得 int 9。list(matrix) 得两个数组，list(scalar) 抛 TypeError。 未讲 tolist 在零维返回标量及 list 对 ndarray 只迭代第一轴。 [取出一个数时，NumPy 标量是什么](index.html#numpy-scalar) · [一个数也可以是零维数组](index.html#zero-dimensional-array)
   当前补充：[取出一个数时，NumPy 标量是什么](index.html#numpy-scalar)。原轮分数保持。
4. **insert 标量和序列位置的值轴差异** · 0 分。标量位置各行插 90 和 80 的一列；[1] 时两行均插 90 和 80 两列。二维列输入 [[90],[80]] 可恢复单列。 未讲 np.insert 标量与单元素序列下标的值轴对齐。 [插入一个长度为 1 的轴](index.html#axis-insert) · [给二维表追加一维标签列](index.html#columns-stack) · [给每列加不同偏移](index.html#broadcast-columns)
   当前补充：[插入位置的标量和列表为何结果不同](index.html#insert-position-shape)。原轮分数保持。
5. **通过广播计算两组区间全配对** · 1 分。两向量不升轴时结果 [1,1]；列对行广播得到 [[1,0],[1,1]]。 [两组数两两组合成表](index.html#broadcast-grid) · [裁剪之前检查广播后每组上下界](index.html#clip-bounds)
6. **沿给定时间顺序积分与同步排序** · 0 分。按原序 x=[0,2,1]，两段是 4 和 -2，积分为 2。先同步按时刻排序后两段为 1 和 2，积分为 3。 未讲 trapezoid 沿输入 x 顺序保留有符号区间宽度。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison)
   当前补充：[沿给定采样顺序做梯形积分](index.html#trapezoid-order)。原轮分数保持。
7. **从集合构造 NumPy 的排除掩码** · 0 分。将 set 转输入序列后只保留 [17,17]；直接传 set 成为一个对象元素，本题全部位置都被保留。 未讲 isin 的 invert 以及直接传集合时不会把集合展开为各成员。 [用布尔数组按条件筛选](index.html#mask-select) · [object 数组保存的是 Python 对象引用](index.html#object-reference)
   当前补充：[区分集合运算和逐位置过滤](index.html#set-union-diff)。原轮分数保持。
8. **loadtxt 的 encoding 决定转换器接收类型** · 0 分。UTF-8 的 str 经转换读得 [[15,40],[7,12]]。bytes 模式调到 bytes.removesuffix('ms') 时出错，loadtxt 报 ValueError。 未讲 encoding='bytes' 与显式文本编码对 converters 的入参类型影响。 [读取文本时按不同转换器解析字段](index.html#loadtxt-converters)
   当前补充：[读取文本时按不同转换器解析字段](index.html#loadtxt-converters)。原轮分数保持。
9. **lognormal 参数使用取指数前的尺度** · 0 分。适用 mean=log([1,2,5])，shape=(4,3)。零 sigma 第三列恒为 5；误用中位数作为 mean 得 exp(5) 约 148.413。 未讲 lognormal 的 mean/sigma 对应取指数之前的正态变量。 [为每列指定不同的正态分布](index.html#normal-broadcast)
   当前补充：[对数正态采样在取指数前设置参数](index.html#random-lognormal)。原轮分数保持。
10. **cross 沿指定长度为 3 的向量轴配对** · 0 分。axis=0 时 [[0,1],[-1,0],[0,0]]。默认末轴长度不等于 3，ValueError。 未讲 np.linalg.cross 的向量轴长度约束和广播。 [沿通道轴计算复数向量的内积](index.html#vecdot-axis) · [给每列加不同偏移](index.html#broadcast-columns)
   当前补充：[按向量分量所在轴计算叉积](index.html#cross-axis)。原轮分数保持。

### 第 60 轮 · 数组规则的多步使用

原题第 2、3、9 题已去重，以下为替换后的有效题。

1. **逐字段提升结构化 dtype 并统一字节序** · 0 分。共同 dtype 为具名 id=int32,value=float64 的本机字节序；转换保留数值。 未讲 promote_types 对字段完全对应的记录类型逐字段提升及规范字节序。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame)
   当前补充：[逐字段选共同类型与本机字节序](index.html#structured-promote)。原轮分数保持。
2. **append 默认展平而指定 axis 要同维** · 0 分。不传 axis 得长度 9 的一维数组。指定 axis=0 要先给行加前导轴，得到 (3,3)；直接一维输入报 ValueError。 冻结版未讲 append 的默认展平以及显式轴时使用连接规则。 [沿已有轴连接数据](index.html#concatenate) · [插入一个长度为 1 的轴](index.html#axis-insert) · [摊平后是否仍共享内存](index.html#flatten-ravel)
   当前补充：[追加数据时保留表格维数](index.html#append-axis)。原轮分数保持。
3. **unstack 移除选中的通道轴** · 0 分。返回长度 3 的元组，子数组为 (2,2)，首份 [[1,2],[7,8]]，沿 axis=1 stack 可恢复。 未讲 unstack 的返回元组和逐项移除轴的规则。 [用新轴保存批次](index.html#stack)
   当前补充：[逐项取出一条轴并去掉该轴](index.html#unstack-axis)。原轮分数保持。
4. **浮点数分解成尾数与二进制指数** · 0 分。frexp 得 [-.75,0,.625] 与 [3,0,3]，再用 ldexp 逐项还原。 未讲 frexp、ldexp 双向配合及零的输出。 [逐项取较大的值](index.html#ufunc-elementwise) · [同时要商和余数时怎样提供输出](index.html#divmod-out)
   当前补充：[拆开和还原浮点数的二进制尺度](index.html#frexp-ldexp)。原轮分数保持。
5. **用递减分箱处理恰好在端点的值** · 0 分。digitize(x,bins,right=True) 得 [0,1,1,2,2,3,3]。内部区间满足前一边界大于等于值、当前边界严格小于值。 未讲 digitize 的递减 bins 和 right 参数如何决定端点归属。 [查找有序数组的插入位置](index.html#searchsorted) · [直方图的末箱包含右端点](index.html#histogram-counts)
   当前补充：[按递减阈值分箱时判断端点归属](index.html#digitize-descending)。原轮分数保持。
6. **按列忽略 NaN 计算多个分位点** · 1 分。可逐列用 isnan 过滤后执行两项 q 的 quantile，再把结果按列拼成 [[2.5,6],[10,12]]，首轴是 q。 [筛选可用的有限读数](index.html#nan-finite-mask) · [分位数可以位于两个观测值之间](index.html#quantile-linear) · [读懂多个分位数产生的新轴](index.html#quantile-axes) · [给二维表追加一维标签列](index.html#columns-stack)
7. **整张白名单按集合筛每个位置** · 1 分。把批准表按条件给定地展平，比较后归约并取反。[[F,T,F],[F,T,T]]；各行数为 1、2。 [摊平后是否仍共享内存](index.html#flatten-ravel) · [两组数两两组合成表](index.html#broadcast-grid) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [沿轴统计满足条件的位置](index.html#count-nonzero)
8. **读取时清理结构化字段名称** · 0 分。genfromtxt 用 names=True、case_sensitive='lower'、replace_space='_'、deletechars='!'，读得 batch_id、temp_c，温度 [20,25]。 未讲 genfromtxt 读取后规范化字段名的选项。 [将带表头的文本读成结构化记录](index.html#genfromtxt-names)
   当前补充：[读取时规范化字段名](index.html#genfromtxt-field-names)。原轮分数保持。
9. **Gamma 省略 size 时按数组尺度采样** · 0 分。输出 (3,) 且非负，首项和末项恒为零。 未讲 Generator.gamma 的 shape、scale 和零尺度的输出边界。 [为每列指定不同的正态分布](index.html#normal-broadcast) · [让泊松参数按列或按行生成计数](index.html#poisson-size)
   当前补充：[省略 size 时由 Gamma 参数确定样本形状](index.html#gamma-zero-scale)。原轮分数保持。
10. **张量方程按末轴确定未知数组** · 0 分。tensorsolve 得 (2,2) 的 [[1,2],[3,4]]，用 tensordot(a,x,axes=2) 回代得到 b。 未讲指定的 tensorsolve 接口和用整数 axes 指定连续两组收缩轴。 [按轴分组求张量的逆](index.html#tensor-inverse)
   当前补充：[按张量系数轴求出二维未知量](index.html#tensorsolve-shape)。原轮分数保持。

### 第 61 轮 · 观测对齐、掩码与边界组合

原题第 2、3、4、7、8、10 题已去重，以下为替换后的有效题。

1. **保留缺测与无符号读数的真实负偏移** · 1 分。先 float64 转换，再减 512 除 4，以原始 65535 掩码填 NaN，得到 [0,-.5,nan,-128,128]。提前减法将 510 对应值回绕为 65534。 [在整数运算前扩大范围](index.html#integer-overflow) · [先区分标量超范围与计算回绕](index.html#integer-scalar-range) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
2. **逐行选择第一份满足条件的完整观测** · 1 分。三份有效性分别用 isfinite(...).all(axis=1) 与湿度、时间条件。选源 [0,1,2,-1]，结果 [[19,50],[21,45],[-2,42],[nan,nan]]。 [筛选可用的有限读数](index.html#nan-finite-mask) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [布尔掩码怎样选行或选值](index.html#mask-axes) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
3. **给计划日志配对并截到前两个匹配** · 1 分。计划和日志增轴比较；布尔累计得到每个计划下已命中数量，保留 True 且累计≤2。候选数 [1,3,0,1]，坐标 [[0,1],[1,0],[1,2],[3,5]]。 [两组数两两组合成表](index.html#broadcast-grid) · [查看每天的累计值](index.html#cumsum-axis) · [布尔加法怎样得到整数计数](index.html#bool-add-reduce) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [给二维表追加一维标签列](index.html#columns-stack)
4. **两次邻接升温都满足时间与有效性条件** · 1 分。先清理非有限位置并保留原掩码，再对时间和读数相邻作差。两份错一列的有效间隔掩码相交，得到 [[0,0],[0,1]] 和 [T,F,F,F]。 [筛选可用的有限读数](index.html#nan-finite-mask) · [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
5. **同时给出有效数和最低电压** · 1 分。可逐行用 isfinite 筛到有效读数，再对非空组取 min，空组 NaN。计数 [2,0,3]，最低 [6,nan,5]。带掩码的 min 初值 0 会影响第一、第三行。 [筛选可用的有限读数](index.html#nan-finite-mask) · [用布尔数组按条件筛选](index.html#mask-select) · [没有元素的最小值与没有输出位置不同](index.html#min-empty) · [带条件求最大值时怎样选 initial](index.html#masked-max) · [沿轴统计满足条件的位置](index.html#count-nonzero)
6. **按两个分组键保留最高质量且最后到达的记录** · 1 分。多键 lexsort 将站点、分钟、较高质量、较晚原位置依次作为优先级；切片比较相邻两项组合键，得到原行 [2,4,3]、读数 [30,42,22]。空输入保留空位置。 [按站点分组并稳定排列组内分数](index.html#lexsort-keys) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [一次取多个指定位置](index.html#fancy-index)
7. **用两次键对应定位原表、校准和质检** · 1 分。按名读成员。两次 intersect1d 的第二层下标需要经过第一次映射找回原观测、校准行，筛质检后按原行排序。结果 [30,10,80] 与 [8,3,3]。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [找共同值并定位两侧首次记录](index.html#intersect-first-indices) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
8. **将随机误差广播到各通道并检查换算前后边界** · 1 分。uniform(-.5,.5,size=raw.shape)*width 后加到原读数，最后逐列缩放平移。对有限输入误差分别限制在 width/2 和 abs(scale)*width/2，零宽列等于基准，保留 NaN，重建同种子可重放。 [用数组指定均匀采样的上下界](index.html#uniform-bounds) · [重现连续两次抽样](index.html#random-state) · [给每列加不同偏移](index.html#broadcast-columns) · [筛选可用的有限读数](index.html#nan-finite-mask) · [按容差比较浮点数](index.html#float-isclose)
9. **逐通道设置非对称容差并排除非有限输入** · 1 分。输出 [[F,T],[T,F],[T,T],[F,F]]。第一项以 100 作参考允许 10，以 111 作参考允许 11.1，故反向通过。 [按容差比较浮点数](index.html#float-isclose) · [给每列加不同偏移](index.html#broadcast-columns) · [筛选可用的有限读数](index.html#nan-finite-mask)
10. **先验对称和有限，再对每批最小特征值分类** · 1 分。前三项依次正定、临界、负，第四第五无效，末项临界。最小值 [3-sqrt(2),0,-1,nan,nan,-5e-10]。默认读取下三角会让第四看似是单位矩阵。 [只交换两个轴后再展开](index.html#swapaxes-reshape) · [一次归约多个轴](index.html#sum-axis-tuple) · [筛选可用的有限读数](index.html#nan-finite-mask) · [让 eigvalsh 读取可信的半边矩阵](index.html#eigvalsh-triangle)

### 第 62 轮 · 多维批处理、有效窗口与数值汇总

原题第 1、8 题已去重，以下为替换后的有效题。

1. **逐样本无损窄化并区分正负零** · 0 分。先筛有限范围，窄化后拓宽，逐元素比值并检查符号位，沿最后一轴 all 后广播回。不通过的整样本填 NaN。示例 [.5,-0.] 通过，另外两例不通过。 冻结版未讲如何检测 -0.0 和 +0.0 的符号位；数值相等不能检查此条件。 [分别替换 NaN 与正负无穷](index.html#nan-to-num) · [允许保值的窄类型转换](index.html#astype-same-value) · [数值变大后，加一可能被舍入掉](index.html#float32-spacing) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis)
   当前补充：[比较数值时另外检查零的符号位](index.html#signbit-zero)。原轮分数保持。
2. **稳定取各批有限分数的前 K 项并保留原列号** · 1 分。降序键对无效项置 inf，逐行稳定排序，读取编号和有效性后写 -1。K=0 两个数组均保留空列。并列与字段配对都保留。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [按每行各自的列下标取值](index.html#take-along-axis) · [筛选可用的有限读数](index.html#nan-finite-mask) · [用 where 查找位置和选择值](index.html#where)
3. **分别兼容共用标定和按批次标定** · 1 分。分别对两类参数用 [...,None,:]，广播到读数。先屏蔽无效值的减法，再用同一掩码执行除法，保留 NaN。 [插入一个长度为 1 的轴](index.html#axis-insert) · [给每列加不同偏移](index.html#broadcast-columns) · [两组数两两组合成表](index.html#broadcast-grid) · [只在指定位置做除法](index.html#ufunc-where) · [筛选可用的有限读数](index.html#nan-finite-mask)
4. **用平方总量和计数合并不等大的块** · 1 分。在有效处用 float64 做差再平方，去掉两条空间轴。加总两块平方和与计数，对有效计数开方。不同块不能直接平均各自的 RMSE。 [同时检查 ufunc 的计算类型和输出存储类型](index.html#ufunc-dtype-out) · [只在指定位置做除法](index.html#ufunc-where) · [一次归约多个轴](index.html#sum-axis-tuple) · [沿轴统计满足条件的位置](index.html#count-nonzero) · [没有元素的最小值与没有输出位置不同](index.html#min-empty)
5. **按有效前缀约束各通道的滑窗峰谷差** · 1 分。滑窗加末轴 W；窗口尾下标 < length 才有效。可按每批只对有效窗口求最大最小再用完整输出架构写回；其余位置 NaN。 [查看重叠的窗口如何读取同一位置](index.html#sliding-window-view) · [两组数两两组合成表](index.html#broadcast-grid) · [带条件求最大值时怎样选 initial](index.html#masked-max) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
6. **闭开分箱保持每批固定箱数** · 1 分。用右插点减一并滤掉异常。按 batch*K+bin 编码为一维键，bincount 指定 minlength=B*K 再 reshape。样例 [1,3]。 [查找有序数组的插入位置](index.html#searchsorted) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [把多轴坐标映成扁平下标](index.html#ravel-multi-index-modes) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [相同的值换一种形状](index.html#reshape)
7. **从大 NPY 分块选列到新建映射文件** · 0 分。源使用 r 映射，目标 open_memmap(mode='w+',dtype=float32,shape=...)。对每个块切片再取 channels，目标赋值执行窄化；最终文件保持顺序和重复。 冻结版缺少 open_memmap 创建有指定头部、形状和 dtype 的分块输出文件。 [读取大数组时怎样使用只读映射](index.html#mmap-readonly) · [映射数据写入是否会保存到文件](index.html#mmap-modes) · [一次取多个指定位置](index.html#fancy-index) · [元素赋值按已有 dtype 转换](index.html#assignment-casting)
   当前补充：[给分块写入创建有形状的 NPY 文件](index.html#open-memmap-output)。原轮分数保持。
8. **按批随机编号并对本批阈值做全配对** · 1 分。上界先设 max(limit,1) 并补列轴；按批抽样。再给编号和阈值增加不同尾轴，用 >= 计数。零范围批 -1，单候选批全编号 0 且档号 2。 [每列用不同的随机整数范围](index.html#integers-per-column) · [用生成器模拟掷骰子](index.html#random-generator) · [两组数两两组合成表](index.html#broadcast-grid) · [沿轴统计满足条件的位置](index.html#count-nonzero) · [用 where 查找位置和选择值](index.html#where)
9. **每批用独立相对阈值截断拟合多个右端** · 1 分。已实跑另一方案。对每批单独 pinv(a_i,rtol=tolerance[i])，随后 @ 观测，多列一起计算。用向量范数沿观测轴汇总残差后 stack；零设计矩阵产生 0 系数。 [用 rcond 决定伪逆保留哪些奇异值](index.html#pinv-cutoff) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [逐行归一化时防止广播悄悄改了列](index.html#row-normalization) · [用新轴保存批次](index.html#stack)
10. **通过共轭转置与矩阵乘法形成互谱** · 1 分。先按帧掩码把失效数据替换为零并转 complex128。最后两轴共轭转置后乘原形状，得到 (B,C,C)，再用各批有效计数安全除法，取对角线实部。 [复向量内积时确认是否需要取共轭](index.html#complex-inner-product) · [只交换两个轴后再展开](index.html#swapaxes-reshape) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [只在指定位置做除法](index.html#ufunc-where) · [从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal)

### 第 63 轮 · 质量检查及配套验证

原题第 6、7、10 题已去重，以下为替换后的有效题。

1. **校正亮度同时统计两端真正饱和的次数** · 1 分。宽类型中间值 [-20,10,220,250,470]，两个严格越界方向各 1 次。裁剪再转 uint8 得 [0,10,220,250,255]。 [在整数运算前扩大范围](index.html#integer-overflow) · [沿轴统计满足条件的位置](index.html#count-nonzero) · [裁剪之前检查广播后每组上下界](index.html#clip-bounds)
2. **按坐标改写独立的行连续帧** · 1 分。先复制并指定 order='C'，再用成对坐标更新，得到 [[0,40,8],[2,6,100]]。原缓冲不变。 [修改切片会影响原数组吗](index.html#view-copy) · [需要 C 连续时判断是否会复制](index.html#contiguous-copy) · [按行或按列遍历后摊平](index.html#layout-orders) · [行列下标配对与交叉取值](index.html#index-pairs)
3. **只累计合法下标并返回被拒行** · 1 分。先筛合法桶号，按重复索引 at 累加。新库存 [102,0,10,0]；拒绝行 [3,4]，总变化 5 等于合法更新和。 [用位置取一个值](index.html#index-first) · [按重复下标累加每一笔](index.html#add-at) · [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [用 axis 选择合计方向](index.html#sum-axis)
4. **等长批次与列校准后输出告警坐标** · 1 分。校正矩阵 [[1,6,4],[0,4,2.5],[-3,0,7.5]]，阈值命中 [[0,1],[0,2],[2,2]]。不补批次轴时 [0,1] 不等于 6。 [给每行加不同偏移](index.html#broadcast-rows) · [给每列加不同偏移](index.html#broadcast-columns) · [找出所有并列最大值的坐标](index.html#max-coordinates)
5. **同时汇总窗级与设备级失败率** · 1 分。按窗做掩码除法，设备率对原计数先按行归约再除。输出窗口 [[.5,.25,nan],[nan,nan,nan],[.5,0,.5]]，设备 [.3,nan,.4375]。 [用 axis 选择合计方向](index.html#sum-axis) · [用小整数存储时，求和在哪种类型中累计](index.html#sum-accumulator) · [只在指定位置做除法](index.html#ufunc-where) · [用 where 查找位置和选择值](index.html#where)
6. **按排序分组检测全部未复核并选首条** · 1 分。稳定排序后组分 [2,6,8,9,10]，组长 [2,3,3,2,1]，复核标记 [F,F,T,F,F]。可对各分段用 any；选原行 [3,9]。 [用同一组索引重排姓名和分数](index.html#argsort-stable) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
7. **两份具名摘要按同一键合并三项聚合** · 1 分。按名读取后拼接相同字段，按站点分组累加计数和和值。站点 [10,20,30]，数 [4,4,0]，和 [80,120,0]，均值 [20,30,nan]。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [统计每种标签并恢复原顺序](index.html#unique) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [只在指定位置做除法](index.html#ufunc-where)
8. **派生后验证两路互不消费，并从中间重放主状态** · 1 分。派生两个 RNG，另造同种控制。保存主状态，独立核验流多抽 100 次，主后 8 项仍相同；恢复到同位生成器型后，后 8 项逐项复现。 [从一棵种子树创建多条随机流](index.html#seedsequence-spawn) · [用状态检查点重放后续抽样](index.html#random-checkpoint)
9. **在同一批定位秩不足、病态和可求逆项** · 1 分。依次找秩不足索引 [1]、病态 [2]，合格 [0,3]。主答也可逐矩阵 cond，再只为合格输入求逆并核对乘积。 [对照绝对与相对阈值判断矩阵秩](index.html#matrix-rank-threshold) · [小残差不总意味着解误差小](index.html#condition-residual) · [检查批量求逆中的奇异项](index.html#inverse-batch) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul)
10. **两边使用不同分摊矩阵并保留批次** · 1 分。主答用 origin_share @ shipments @ destination_share.T。报告 [[[10.25,3.75],[.75,5.25]],[[6.5,2.5],[7.5,1.5]]]，两批和 [20,18]。 [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [交换行轴和列轴](index.html#transpose) · [一次归约多个轴](index.html#sum-axis-tuple)

### 第 64 轮 · 按任务组合多个数组操作

原题第 6 题已去重，以下为替换后的有效题。

1. **结构化记录保留编码及分列精确乘法** · 1 分。固定 U5、两字段 u2 存原数据。宽类型乘得 int64 [80000,750]，直接 uint16 首项回绕为 14464。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [在整数运算前扩大范围](index.html#integer-overflow)
2. **对称汇合双向边并且只累计一次** · 1 分。主答可用 row,col=nonzero(i<j) 生成严格上三角批次坐标。结果 [[3,7,6],[7,4,3],[6,3,5]]，迹加各唯一配对得 28。 [两组数两两组合成表](index.html#broadcast-grid) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [行列下标配对与交叉取值](index.html#index-pairs) · [为批量 trace 选择每张矩阵的行列轴](index.html#trace-axes)
3. **取得能回写原缓冲的批次对角线** · 0 分。einsum('...ii->...i',network) 给 (2,3) 的可写共享视图；布尔赋值令第一批第二项与第二批第一、三项归零。 题面需要可写共享对角线视图，冻结版未教单输入 einsum 重复标签并保留该标签的写回行为。 [从批量矩阵取对角线时选择正确的轴](index.html#batched-diagonal) · [修改切片会影响原数组吗](index.html#view-copy) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
   当前补充：[从每张矩阵取得可写对角线视图](index.html#einsum-writable-diagonal)。原轮分数保持。
4. **在报价与门店之间配对后按商品汇总** · 1 分。报价 [[24,21],[19,21]]。门店门槛用列向量，数量和价格分别展开成 (店,1,商品) 与 (1,报价,商品)，求和消去商品轴。 [给每行加不同偏移](index.html#broadcast-rows) · [两组数两两组合成表](index.html#broadcast-grid) · [用 where 查找位置和选择值](index.html#where) · [用 axis 选择合计方向](index.html#sum-axis)
5. **固定仓库和状态两个轴做联合计数** · 1 分。坐标编码为 warehouse*2+outcome，minlength=8 再 reshape 得 [[0,2],[2,0],[0,1],[0,0]]，行和 [2,2,1,0]。 [把多轴坐标映成扁平下标](index.html#ravel-multi-index-modes) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [相同的值换一种形状](index.html#reshape) · [用 axis 选择合计方向](index.html#sum-axis)
6. **把终止位当作下一跳表中的安全哨兵** · 1 分。在表尾补终止列，先按同一批索引取第一跳，然后第一跳作为第二次下标。first=[[2,-1,3],[3,0,-1]]，second=[[3,-1,-1],[1,3,-1]]，费用 [[70,0,40],[62,52,0]]。 [给数组边缘补上固定值](index.html#pad-constant) · [用位置取一个值](index.html#index-first) · [按每行各自的列下标取值](index.html#take-along-axis) · [为每行下标广播一份共用表](index.html#take-along-broadcast)
7. **窗口内连续离线时间承接前一段状态** · 1 分。前次在线列作前缀最大值，稍早的历史值为 -1-previous_run。日号减去该位置得到 [[3,4,0,1,2],[0,1,0,1,0],[2,0,1,2,3]]，最长 [4,1,3]。 [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [用 where 查找位置和选择值](index.html#where) · [给每行加不同偏移](index.html#broadcast-rows) · [查询最大值的位置](index.html#argmax-axis)
8. **CSV 始终保持编号和额度缺失标记** · 1 分。读取具名字段，保留 U3 和缺失掩码；分别写出首行表头和每行格式，缺失留空，另两项为 0.0、12.5。 [将带表头的文本读成结构化记录](index.html#genfromtxt-names) · [用缺失掩码区分实测零和缺测](index.html#masked-array-input) · [缺失值读取也可以保留单行轴](index.html#genfromtxt-single-row) · [写出保留指定小数位的文本](index.html#savetxt) · [按字段保存大整数编号和小数](index.html#savetxt-structured)
9. **每批置换之后分互补的审计和剩余组** · 1 分。逐批各生成一个排列，分别取首尾两段并同时索引两个字段。种子 7 的两组示例已核验；保证每条记录恰出现一次。 [区分整列共用排列与每行单独排列](index.html#permuted-axis) · [随机重排时保留原数组](index.html#permutation-shuffle) · [用同一随机排列同步重排关联数组](index.html#shuffle-pairs) · [为每行下标广播一份共用表](index.html#take-along-broadcast)
10. **只核验各批启用通道形成的主子块** · 1 分。取每批行列笛卡尔积，子块 [[[4,2],[2,4]],[[1,2],[2,1]]]。特征值 [[2,6],[-1,3]]，通过 [T,F]，迹 [8,2]。 [行列下标配对与交叉取值](index.html#index-pairs) · [先用稀疏坐标，再按需要拼成配对表](index.html#coordinate-tables) · [让 eigvalsh 读取可信的半边矩阵](index.html#eigvalsh-triangle) · [为批量 trace 选择每张矩阵的行列轴](index.html#trace-axes)

### 第 65 轮 · 可复用数组变换与归约

原题第 2、6 题已去重，以下为替换后的有效题。

1. **把标量和零维数值规范为共享的一维输入** · 1 分。先 np.asarray(dtype=np.float32)，再 reshape(-1) 用现有规则取得一维数组。两种 float32 输入共享，float64 先转换后不共享。 [把输入作为数组使用](index.html#asarray-reuse) · [相同的值换一种形状](index.html#reshape) · [一个数也可以是零维数组](index.html#zero-dimensional-array)
2. **将满足行列和值约束的位置映回原坐标** · 1 分。主答可直接广播行列条件再配合数值掩码，nonzero 产生 [[0,0],[0,3],[2,0],[2,2]]。若先切子矩阵，用行列下标数组各自回映。 [两组数两两组合成表](index.html#broadcast-grid) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [行列下标配对与交叉取值](index.html#index-pairs)
3. **区分有检查全过、存在失败和无检查** · 1 分。先 has=checked.any(axis=1)，fail=(checked&~passed).any(axis=1)。全过 has&~fail，空集 ~has。三组分别 [T,F,F]、[F,F,T]、[F,T,F]。 [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [组合两个筛选条件](index.html#mask-combine)
4. **累计最近已知位置后用位置前向填充** · 1 分。用 known 将非命中列号置 -1，前缀最大值为 [[-1,1,1,3],[-1,1,1,1]]。终点查值后把无历史位置置 -1，得到 [[-1,5,5,2],[-1,0,0,0]]。 [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [用 where 查找位置和选择值](index.html#where) · [行列下标配对与交叉取值](index.html#index-pairs) · [按每行各自的列下标取值](index.html#take-along-axis)
5. **用各组计数均值方差按题给公式合并** · 1 分。可逐行筛有限输入中的非 NaN 项后计算 mean/var。n=[2,3,1]，m=[1,4,4]，v=[1,8/3,0]。按 n 加权，整体均值 3 和样本方差 4.4。 [筛选可用的有限读数](index.html#nan-finite-mask) · [计算平均值和标准差](index.html#mean-std-ddof) · [直接计算方差并核对分母](index.html#variance) · [沿一个轴给观测分配权重](index.html#weighted-average)
6. **候选值在多份闭区间中的覆盖次数** · 1 分。建立 (3,6) 的匹配表，沿第 0 轴计数得 [1,2,0,2,1,0]，多重覆盖按原序为 [3,4]。 [两组数两两组合成表](index.html#broadcast-grid) · [沿轴统计满足条件的位置](index.html#count-nonzero) · [用布尔数组按条件筛选](index.html#mask-select)
7. **混合 dtype 两路归档后用各自比较条件核验** · 1 分。归档名为 ids、reading。分别恢复 U3 (2,) 与 float32 (2,1)，保住前导零和 NaN 位。读数等值另比较 NaN 掩码或使用 equal_nan=True。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [查看普通字符串数组的固定长度](index.html#unicode-width) · [逐个复数比较与逐分量比较的区别](index.html#array-equal-complex) · [筛选可用的有限读数](index.html#nan-finite-mask)
8. **对每个三元素上升窗口回填原输入形状** · 1 分。可以用相邻 diff 先判断正差，再对重叠的两份切片取与。先得到 [[T,F],[F,F]]，右补两项 False 保持列数。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [组合两个筛选条件](index.html#mask-combine) · [给数组边缘补上固定值](index.html#pad-constant)
9. **合并同名权重之后抽两个不同标签** · 1 分。键 A、B、C 合并权重 [0,3,3]，概率 [0,.5,.5]。无放回恰好抽齐 B 和 C，次序可变。 [统计每种标签并恢复原顺序](index.html#unique) · [按非负整数分组做计数或求和](index.html#bincount-groups) · [设置候选位置的抽样概率](index.html#weighted-choice)
10. **从谱分解重建并同时复核保留谱和误差** · 1 分。eigh 的 w=[-2,-1,3]。将负项裁成 0 后按列缩放 v 再乘 v.T，得到 [[1.5,1.5,0],[1.5,1.5,0],[0,0,0]]。新谱 [0,0,3]，谱范数差 2。 [用对应的列读取对称矩阵特征向量](index.html#eigh-triangle-vectors) · [让 eigvalsh 读取可信的半边矩阵](index.html#eigvalsh-triangle) · [给每列加不同偏移](index.html#broadcast-columns) · [按批次计算整张矩阵的 Frobenius 范数](index.html#matrix-frobenius)

### 第 66 轮 · 监测数组与采样反馈流程

原题第 1、3、7、8、9、10 题已去重，以下为替换后的有效题。

1. **统一两种计量单位并保留结构化字段** · 1 分。具名字段保住 U2 编码与 int16 原值。转成 float64 后，只对 dF 位置应用题给公式，得到 [23,25,-20,-1.5]。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [转换类型并核对取值范围](index.html#astype-range) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
2. **使用共享滑窗获取各窗口的极差** · 1 分。沿时间轴滑动，window=(2,3,3)，共享原数组，默认只读。沿追加的最后一轴对每窗求极差得 [[4,2,4],[2,4,4]]。 [查看重叠的窗口如何读取同一位置](index.html#sliding-window-view) · [极差计算沿用整数 dtype](index.html#ptp-integer)
3. **抽出报警坐标和值再还原为网格** · 1 分。报警索引行 [0,0,0,1,2]、列 [0,2,3,1,3]、值 [11,16,19,14,15]。用同坐标写入 NaN 初始化的网格。 [筛选可用的有限读数](index.html#nan-finite-mask) · [给每列加不同偏移](index.html#broadcast-columns) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [行列下标配对与交叉取值](index.html#index-pairs) · [先按形状准备初值](index.html#filled-arrays)
4. **按位检查状态，再进行按站计数** · 1 分。可用 floor_divide 和 remainder 抽取二进制第 0、1、3 位，再与、取反并计数。可用矩阵 [[T,F,T,F],[F,T,F,F]]，计数 [2,1]。 [负数整除与余数的方向](index.html#floor-modulo) · [组合两个筛选条件](index.html#mask-combine) · [沿轴统计满足条件的位置](index.html#count-nonzero)
5. **以各时刻的运行下界识别首次告警** · 1 分。用 minimum.accumulate 取得每行的运行最低值；差 [[0,0,1,0,4],[0,2,0,1,1],[0,0,0,0,1]]。首次 [4,1,-1]。 [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [用 argmax 找命中位置时先确认存在命中](index.html#first-hit)
6. **沿时间轴求不等间隔采样的加权平均** · 1 分。用平均两份相邻切片乘 np.diff(time)，沿末轴求和。面积 [92,123]，归一化后 [15.333…,20.5]。 [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [给每列加不同偏移](index.html#broadcast-columns) · [用 axis 选择合计方向](index.html#sum-axis)
7. **保存平铺数据边界与空批的统计信息** · 1 分。拼接原值 [1.5,3,2.5]，长度前缀边界 [0,0,2,2,3,3]。可对非空切片分别 max；数组 [nan,3,nan,2.5,nan]。全空时拼接仍为空，保留所有空批。 [沿已有轴连接数据](index.html#concatenate) · [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments) · [查看每天的累计值](index.html#cumsum-axis) · [用区间取一段](index.html#slicing) · [没有元素的最小值与没有输出位置不同](index.html#min-empty)
8. **校验两个 CSV 唯一键再依原顺序连接** · 1 分。保留行轴读取两表，去重长度及排序值都一致才连接。结果 [[19,350,10,2],[7,80,7,1],[12,200,8,0]]，换成重复或不相同键均报错。 [单行输入也保留行列轴](index.html#loadtxt-ndmin) · [统计每种标签并恢复原顺序](index.html#unique) · [用同一组索引重排姓名和分数](index.html#argsort-stable) · [逐个复数比较与逐分量比较的区别](index.html#array-equal-complex) · [查找有序数组的插入位置](index.html#searchsorted) · [给二维表追加一维标签列](index.html#columns-stack)
9. **采样噪声后核对边界产生的报警次数** · 1 分。integers(-1,2,size=(4,3)) 加逐列基线，首行加未扰动值，得到 (5,3)。最低列 0 次、最高列 5 次，中间为 1 加噪声非负的次数。 [用生成器模拟掷骰子](index.html#random-generator) · [给每列加不同偏移](index.html#broadcast-columns) · [沿已有轴连接数据](index.html#concatenate) · [沿轴统计满足条件的位置](index.html#count-nonzero)
10. **以行列式和双轴矩阵积分类变换** · 1 分。det=[1,-1,2,0]，A.T@A 检查正交性为 [T,T,F,F]。分类依次旋转、反射、其他可逆、退化。 [用符号和对数读一批矩阵的行列式](index.html#slogdet-sign) · [只交换两个轴后再展开](index.html#swapaxes-reshape) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [按容差比较浮点数](index.html#float-isclose) · [按优先级给多种条件赋状态码](index.html#select-priority)

### 第 67 轮 · 结构化记录、数据筛选与状态更新

原题第 1、2、4、7、8、9 题已去重，以下为替换后的有效题。

1. **解码状态字并同时考虑复核与无效记录** · 1 分。可用整数整除和取模取得低位状态、重传位和高位读数。复核 [[T,F,F],[T,T,T]]，无效数 [1,0]。 [负数整除与余数的方向](index.html#floor-modulo) · [给每列加不同偏移](index.html#broadcast-columns) · [组合两个筛选条件](index.html#mask-combine) · [沿轴统计满足条件的位置](index.html#count-nonzero)
2. **按结构化的双字段键对齐并筛状态变化** · 1 分。用两字段分别广播匹配出一对一交集，筛状态不一致项并同步索引；或用 intersect1d。原位置 [0,2]，旧 down/ok，新 ok/down。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [找共同值并定位两侧首次记录](index.html#intersect-first-indices) · [两组数两两组合成表](index.html#broadcast-grid) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates)
3. **按设备检查共享滑窗并将起点回映为中心** · 1 分。滑窗 (2,3,3)。有限性和极差同时筛得 [[T,F,F],[F,F,T]]，中心为记录列下标加一，结果设备 [0,1]、时刻 [20,40]。 [查看重叠的窗口如何读取同一位置](index.html#sliding-window-view) · [筛选可用的有限读数](index.html#nan-finite-mask) · [极差计算沿用整数 dtype](index.html#ptp-integer) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [给每行加不同偏移](index.html#broadcast-rows)
4. **选能容纳商品且体积最小的箱子** · 1 分。比较所有商品与箱子的三个尺寸，再沿最后轴 all。体积 [160,100,100,96]；逐商品取合格箱的最小值首位，得到 [1,3,-1]。 [两组数两两组合成表](index.html#broadcast-grid) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [查询最大值的位置](index.html#argmax-axis) · [用 argmax 找命中位置时先确认存在命中](index.html#first-hit)
5. **有效分值分母与归一化共用掩码** · 1 分。按行有限且非负的和 [[8],[0],[4]]。只给有效位置且总和为正的行做除法，得到 [[.25,nan,.75],[nan,nan,nan],[.5,.5,nan]]。 [筛选可用的有限读数](index.html#nan-finite-mask) · [对有限值求和时直接使用 where](index.html#masked-sum) · [逐行归一化时防止广播悄悄改了列](index.html#row-normalization) · [只在指定位置做除法](index.html#ufunc-where)
6. **同一分箱累加频数和分配权重** · 1 分。两箱频数 [2,3]、曝光 [4,11]，外部曝光 11，段内占比 [4/15,11/15]。 [直方图的末箱包含右端点](index.html#histogram-counts) · [密度按箱宽计算面积而非直接相加](index.html#histogram-density) · [用布尔数组按条件筛选](index.html#mask-select) · [按非负整数分组做计数或求和](index.html#bincount-groups)
7. **在写时复制映射试修并单独导出指定行** · 1 分。从 c 映射中先裁剪回填，再将 [1,2] 两行另存。原文件保持，当前映射含新值，导出 [[0,100],[90,100]]。 [映射数据写入是否会保存到文件](index.html#mmap-modes) · [裁剪之前检查广播后每组上下界](index.html#clip-bounds) · [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [一次取多个指定位置](index.html#fancy-index)
8. **先生成分类计数再按位置展开工单** · 1 分。每站 multinomial 计数合计 [4,3,0]，零概率列计数为 0。按计数重复行列坐标，总计 7 条；可以逐站生成，再用 repeat 与广播掩码回验。 [生成分类计数数组](index.html#multinomial-counts) · [为每批订单给出独立的次数和类别概率](index.html#multinomial-batches) · [按次数展开记录和对应下标](index.html#repeat-counts) · [把多轴坐标映成扁平下标](index.html#ravel-multi-index-modes) · [沿轴统计满足条件的位置](index.html#count-nonzero)
9. **验证每批路由的完整合法性后做矩阵幂** · 1 分。分别检验元素范围和行和，valid=[T,T,F,F,F]。合格输出 [[5.5,2.5],[2.5,5.5]]，其余全 NaN。 [筛选可用的有限读数](index.html#nan-finite-mask) · [按指数分批计算矩阵幂后写回](index.html#matrix-power-groups) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [按容差比较浮点数](index.html#float-isclose) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
10. **同标签重新进入时独立计算段内前缀** · 1 分。相邻标签变化得到新段起点，累积最大位置传播为 [0,0,2,2,4,4]；前缀差得到 int64 [5,3,4,5,-3,0]。 [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [从含缺测数据的前缀取峰值](index.html#fmax-prefix) · [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments) · [累计值也需要足够宽的类型](index.html#cumsum-dtype)

### 第 68 轮 · 批次合并与可逆处理

原题第 1、2、4、7、9 题已去重，以下为替换后的有效题。

1. **把两种输入列按目标精度合成二维特征表** · 1 分。ticks 先补列轴，拼接明示 float64。(2,3),(1,3),(0,3) 三种形状，16777217 与 16777219 均保留。 [插入一个长度为 1 的轴](index.html#axis-insert) · [沿已有轴连接数据](index.html#concatenate) · [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype) · [数值变大后，加一可能被舍入掉](index.html#float32-spacing)
2. **乱序反馈只回填有返回的补测位置** · 1 分。待补测坐标 [[0,0],[0,2],[1,1]]；任务号先索引扁平位置，再写回独立副本得 [[11,4,-1],[7,22,9]]，待补测 [[0,2]]。 [用相邻变化标出连续区段](index.html#flatnonzero-runs) · [把多轴坐标映成扁平下标](index.html#ravel-multi-index-modes) · [用 flat 按逻辑位置改写转置视图](index.html#flat-write) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates)
3. **倒时间先交换轴再独立打包并逆变换** · 1 分。打包 [[2,5,1,4,0,3],[8,11,7,10,6,9]]。末轴通道先读、复制保证连续和独立；按相反顺序 reshape、交换和倒序即可恢复。 [用区间取一段](index.html#slicing) · [只交换两个轴后再展开](index.html#swapaxes-reshape) · [按行或按列遍历后摊平](index.html#layout-orders) · [需要 C 连续时判断是否会复制](index.html#contiguous-copy) · [修改切片会影响原数组吗](index.html#view-copy)
4. **合并带空格点的分批统计摘要** · 1 分。以正计数过滤 NaN 统计占位；总计数 [4,4]、均值 [3,3]、方差 [5,6]。 [用 where 查找位置和选择值](index.html#where) · [筛选可用的有限读数](index.html#nan-finite-mask) · [用 axis 选择合计方向](index.html#sum-axis) · [给每列加不同偏移](index.html#broadcast-columns)
5. **只对至少有一个有效项的行执行稳定指数计算** · 1 分。有效行先减本行峰值，权重 [[.5,.5,0],[.5,0,.5],[0,0,0]]，对数总量 [1000+ln2,-1000+ln2,-inf]。 [指数归一化先减去最大值](index.html#stable-exponential) · [筛选可用的有限读数](index.html#nan-finite-mask) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
6. **同一次前缀和对平铺批次汇总两种度量** · 1 分。长度前缀边界 [0,0,2,2,5,5]，以值和是否达标两列作为累计输入，输出 [[0,0],[2,1],[0,0],[10,2],[0,0]]。 [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments) · [给二维表追加一维标签列](index.html#columns-stack) · [查看每天的累计值](index.html#cumsum-axis) · [累计值也需要足够宽的类型](index.html#cumsum-dtype)
7. **识别包含首尾的每行连续告警段** · 1 分。每行两端补零并做有符号 diff，用 +1 与 -1 配对端点。保留 [[0,0,2],[0,3,6],[1,2,4],[2,0,7]]。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [用布尔差分找相邻状态的变化](index.html#diff-bool) · [用 nonzero 返回每个轴的坐标](index.html#nonzero-coordinates) · [给二维表追加一维标签列](index.html#columns-stack)
8. **结构字段的大编号用于分组对齐** · 1 分。按结构化类型读各列，目标顺序求和为 [7,3,0]。大整数没有经过 float64，空选取的加法单位元为 0。 [读取引号内含逗号或注释字符的字段](index.html#loadtxt-quoted-records) · [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype) · [用小整数存储时，求和在哪种类型中累计](index.html#sum-accumulator) · [没有元素的最小值与没有输出位置不同](index.html#min-empty)
9. **以联合采样计数核对变更前后均值** · 1 分。每个位置抽到的次数共用于三种均值。可按位抽下标，或对 multinomial 的 count 乘 before、after 及其差后沿位置轴求和；第一批差全为 2。 [生成分类计数数组](index.html#multinomial-counts) · [插入一个长度为 1 的轴](index.html#axis-insert) · [用 axis 选择合计方向](index.html#sum-axis) · [用二维整数下标选取整行](index.html#integer-index-shape)
10. **只对数值满秩的矩阵求解并回填原位** · 1 分。满秩掩码 [T,F,T]，按掩码只对两组求解，回填 [[2,1],[nan,nan],[1,2]] 后代回验算。 [对照绝对与相对阈值判断矩阵秩](index.html#matrix-rank-threshold) · [批量求解时给每组一个列向量](index.html#batched-solve) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)

### 第 69 轮 · 数组输入核验与多轴组合

原题第 1、2、3、4、6、8、10 题已去重，以下为替换后的有效题。

1. **按两份计量记录各自的公共类型拼接** · 1 分。编号单独拼接保 uint64。计量 int16 和 uint16 结合得 int32[-1,65535]。int64 与 uint64 的共同类型为 float64，依约定拒绝。 [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype) · [选择浮点缓冲的共同计算类型](index.html#common-type) · [预测 NumPy 2 的运算类型](index.html#numpy2-promotion)
2. **在任意顺序的行列组合内择位更新** · 1 分。ix_ 或两套增轴索引取完整区域。靠 locked 引用替换赋值，在独立副本输出 [[0,80,2,81],[4,5,6,7],[8,90,10,11]]。 [先用稀疏坐标，再按需要拼成配对表](index.html#coordinate-tables) · [行列下标配对与交叉取值](index.html#index-pairs) · [用 where 查找位置和选择值](index.html#where) · [修改切片会影响原数组吗](index.html#view-copy) · [统计每种标签并恢复原顺序](index.html#unique)
3. **同号重新出现时另起段并计算宽类型极差** · 1 分。区间 [[0,2],[2,3],[3,5]]；先按每段取最大最小，在 int32 中作差得到 [65535,0,3]。 [先比较相邻项，再归约判断整行顺序](index.html#adjacent-comparison) · [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments) · [在整数运算前扩大范围](index.html#integer-overflow) · [极差计算沿用整数 dtype](index.html#ptp-integer)
4. **按批次和设备配对所有规格再归约传感器** · 1 分。插入规格轴得到 (B,D,R,C) 比较，末轴 all。输出 [[[T,F,F],[F,F,T]],[[T,T,F],[F,T,F]]]。 [两组数两两组合成表](index.html#broadcast-grid) · [插入一个长度为 1 的轴](index.html#axis-insert) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [筛选可用的有限读数](index.html#nan-finite-mask)
5. **逐列聚合缺测且拒绝范围以外值** · 1 分。NaN 保留为缺测，其他值先检验范围。分列和、计数、安全除法得到 [2,8,nan]，inf 超范围抛 ValueError。 [筛选可用的有限读数](index.html#nan-finite-mask) · [对有限值求和时直接使用 where](index.html#masked-sum) · [沿轴统计满足条件的位置](index.html#count-nonzero) · [只在指定位置做除法](index.html#ufunc-where)
6. **按位解包后验证无需使用的位为零** · 1 分。按行 little 展开两字节，先核验尾部，再切前 9 位。有效开启坐标是 [0,7,8] 和 [1]；置了填充位时拒绝。 [把每行布尔标记编码成字节](index.html#mask-packbits) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [用相邻变化标出连续区段](index.html#flatnonzero-runs)
7. **归档同时验证键名、形状与计算精度** · 1 分。确认只有 price、qty 且各自类型已约定，拒绝缺成员。只对合法数据按 float64 乘得 [3,6]。 [在内存中读写 .npy 和 .npz](index.html#numpy-binary) · [筛选可用的有限读数](index.html#nan-finite-mask) · [同时检查 ufunc 的计算类型和输出存储类型](index.html#ufunc-dtype-out)
8. **只重排行内被允许移动的值** · 1 分。按行取 ~locked，再 permutation，写回同一掩码。第一行可移动部分排序为 [3,3,4]，第二行完全不变。 [直接掩码赋值与修改筛选副本](index.html#mask-assignment) · [随机重排时保留原数组](index.html#permutation-shuffle) · [用同一组索引重排姓名和分数](index.html#argsort-stable) · [重现连续两次抽样](index.html#random-state)
9. **验证行归一的转移规则再做两步连乘** · 1 分。对转移矩阵各行求和并绝对容差检查，随后 p @ T @ T 得 [.6875,.3125]；修改最后一行概率后拒绝。 [用 axis 选择合计方向](index.html#sum-axis) · [按容差比较浮点数](index.html#float-isclose) · [预测矩阵与向量相乘的形状](index.html#matmul-shapes) · [矩阵连乘的两个端点可以是一维向量](index.html#multi-dot-ends)
10. **权重矩阵逐输出跳过或传播缺测** · 1 分。先用已知值填 0 计算点积，另外用 ((weights!=0) & missing[:,None,:]).any(axis=-1) 检查缺测参与。输出 [[6,nan],[nan,0]]。 [筛选可用的有限读数](index.html#nan-finite-mask) · [用 where 查找位置和选择值](index.html#where) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [两组数两两组合成表](index.html#broadcast-grid)

### 第 70 轮 · 混合类型、索引映射与数值核验

原题第 3、6、8、10 题已去重，以下为替换后的有效题。

1. **用结构化记录保存大整数和有符号计量并保持排序关联** · 1 分。结构字段别开，沿原记录 argsort 编号，得到 [(9007199254740992,3),(9007199254740993,-2)]。拼成同构列则提升 float64 并丢掉相邻整数区分。 [用结构化 dtype 表示传感器记录](index.html#structured-dtype) · [为拼接指定能保留整数编号的类型](index.html#concatenate-dtype) · [用同一组索引重排姓名和分数](index.html#argsort-stable)
2. **沿设备的列扫描顺序打破窗口并列峰值** · 1 分。窗口是 [[8,20,90],[5,90,6]]。F 顺序第一个 90 位于窗口 (1,1)，原板坐标 (2,3) 和扁平位置 11。 [reshape 按同一种索引顺序读取和填入](index.html#reshape-orders) · [按行或按列遍历后摊平](index.html#layout-orders) · [查询最大值的位置](index.html#argmax-axis) · [把多轴坐标映成扁平下标](index.html#ravel-multi-index-modes) · [恢复 .npy 布局后用匹配的顺序还原坐标](index.html#npy-layout-indices) · [用区间取一段](index.html#slicing)
3. **把每班班初库存加回该班内的前缀变化** · 1 分。用相邻起点差展开所属班，累计从对应起点扣减，再加所在班库存。结果 [[3,3],[-1,0],[7,2],[5,1],[2,-1],[8,2]]，负库存位置 [[1,0],[4,1]]。 [沿指定轴计算相邻记录的变化](index.html#diff-axis) · [按次数展开记录和对应下标](index.html#repeat-counts) · [区间起点重复时检查 reduceat 的结果](index.html#reduceat-segments) · [找出所有并列最大值的坐标](index.html#max-coordinates)
4. **只在各支条件索引有效的区域求值** · 1 分。先 float64，分别用布尔掩码写入平方/10、sqrt、除 2，得到 [[.4,1.5,sqrt(8)],[0,sqrt(7),2.5]]，避免在负值求 sqrt。 [转换类型并核对取值范围](index.html#astype-range) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment) · [用 where 查找位置和选择值](index.html#where) · [数学结果是整数也不能决定输出 dtype](index.html#sqrt-output-type)
5. **按列取真实观测当阈值，再输出严格越阈位置** · 1 分。可逐列布尔筛除 NaN，再计算 higher 的 0.75 分位，结果 [[16,40,8]]。坐标 [[2,2],[4,1],[5,0]]。 [筛选可用的有限读数](index.html#nan-finite-mask) · [按百分数选择插值或较高的实际位置](index.html#percentile-higher) · [给每列加不同偏移](index.html#broadcast-columns) · [找出所有并列最大值的坐标](index.html#max-coordinates)
6. **先将两表裁剪到共同全局坐标范围** · 1 分。公共原点 [2,0]，差 [[-3,0,3],[2,-3,2]]。两表从各自起点减去表原点得到半开片段，指定全局点差值 -3。 [用区间取一段](index.html#slicing) · [分别选择行与列](index.html#two-axis-index) · [形状、维数和元素数](index.html#shape) · [逐项选较大值时怎样处理 NaN](index.html#nan-maximum)
7. **带尾部填充的结构化报文各字段可用不同字节序** · 1 分。针对三个定长记录可先用字节偏移读为 uint8，reshape 为 (3,5)，将两个字段段各自拷贝后按 <u2/>i2 view，再筛缺测。编号 [0,258,300]，温度 [-1,12.3,nan]。 [从二进制帧中取共享存储的整数字段](index.html#frombuffer-frame) · [用 dtype 视图按字节读同一段数据](index.html#view-dtype) · [相同的值换一种形状](index.html#reshape) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment)
8. **一份随机扰动生成镜像配对结果** · 1 分。生成标准正态形状 (5,3,4)，按列乘尺度。正负方案用 stack 得 (5,2,3,4)，沿方案轴 mean 得基准广播，零尺度列不变。 [生成 float32 的标准正态样本](index.html#normal-dtype) · [为每列指定不同的正态分布](index.html#normal-broadcast) · [用新轴保存批次](index.html#stack) · [给每列加不同偏移](index.html#broadcast-columns) · [计算平均值和标准差](index.html#mean-std-ddof)
9. **复数批量变换按逆序撤销并用矩阵逆复核** · 1 分。D 后 S 输出 [[3-j,-2+j],[3+j,2-j],[-2+2j,1-4j]]。逆序应用共轭转置和对合成矩阵求逆一致，普通转置或正向换序不一致。 [复向量内积时确认是否需要取共轭](index.html#complex-inner-product) · [只交换两个轴后再展开](index.html#swapaxes-reshape) · [矩阵逐批相乘时，前面的轴怎样对齐](index.html#batched-matmul) · [检查批量求逆中的奇异项](index.html#inverse-batch)
10. **逐行检查零方向并分解为投影与残量** · 1 分。只处理 [T,T,F,T]；投影的有效行为 [[3.6,4.8,0],[0,0,-3],[1,0,1]]。用内积或乘加归约核对残量与方向正交。 [沿通道轴计算复数向量的内积](index.html#vecdot-axis) · [分别检查一行是否有一项或全部达标](index.html#any-all-axis) · [逐行归一化时防止广播悄悄改了列](index.html#row-normalization) · [直接掩码赋值与修改筛选副本](index.html#mask-assignment) · [按容差比较浮点数](index.html#float-isclose)
