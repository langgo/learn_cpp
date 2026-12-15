# NumPy 课程拓展小节归档

这里收录从 NumPy 互动教程主线移出的 9 节拓展内容，按原课程顺序保留问题、示例代码、输出、分步讲解、动手实验和理解题。示例只需 Python 和 NumPy，可逐节复制运行。

## 目录

- [04.08 单位换算怎样改变方差](#单位换算怎样改变方差)
- [06.13 用四分位距确定数据处理边界](#用四分位距确定数据处理边界)
- [08.04 可复现的数据不等于独立重复实验](#可复现的数据不等于独立重复实验)
- [08.13 独立正态变量的线性组合](#独立正态变量的线性组合)
- [08.15 零相关不能一般推出独立](#零相关不能一般推出独立)
- [08.16 正态样本均值的波动会随样本数缩小](#正态样本均值的波动会随样本数缩小)
- [08.17 二项成功比例的均值和方差](#二项成功比例的均值和方差)
- [08.20 裁剪正态样本不等于截断正态分布](#裁剪正态样本不等于截断正态分布)
- [08.21 按圆面积均匀采样时怎样选择半径](#按圆面积均匀采样时怎样选择半径)

## 原第 04 章 · 逐元素计算与聚合

### 单位换算怎样改变方差

**原课节 04.08** · **先修** [直接计算方差并核对分母](index.html#variance)、[用一行运算校准读数](index.html#vector-arithmetic)

每项先乘2再加10，方差会像均值一样乘2加10吗？

```python
import numpy as np

values = np.array([1.0, 3.0, 5.0])
factor = 2
converted = factor * values + 10
print(float(np.var(values, ddof=1)))
print(float(np.var(converted, ddof=1)))
```

```text
4.0
16.0
```

#### 分步讲解

1. **加同一常数不改变离均差**

   对应代码为 `converted = factor * values + 10`。每项和均值都增加10，彼此的差保持，所以加常数不改变方差。
2. **乘系数使平方差乘系数平方**

   对应代码为 `np.var(converted, ddof=1)`。每个离均差乘factor，平方和乘factor²，观测数和ddof没变，因此Var(aX+b)=a²Var(X)。本例样本方差从4变为16。

#### 动手实验

将 `factor = 2` 改为 `factor = 3`。把倍数改为3，预测新方差而不是只把原方差乘3。

#### 理解题

原方差5，所有数乘-2后加100，新方差是多少？

- A. 20
- B. -10

<details>
<summary>查看答案</summary>

**A. 20**

负系数平方也为4，方差非负；加常数不影响。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/generated/numpy.var.html)


## 原第 06 章 · 筛选与整理数据

### 用四分位距确定数据处理边界

**原课节 06.13** · **先修** [分位数可以位于两个观测值之间](index.html#quantile-linear)、[范围截断与删除越界记录不同](index.html#clip-filter)

按常用IQR约定识别极端值时，边界怎样从Q1和Q3计算？

```python
import numpy as np

values = np.array([-5.0, 0.0, 5.0, 10.0, 100.0])
first, third = np.quantile(values, [0.25, 0.75])
width = third - first
multiplier = 1.5
lower = first - multiplier * width
upper = third + multiplier * width
print([float(first), float(third)])
print([float(lower), float(upper)])
print(np.clip(values, lower, upper).tolist())
```

```text
[0.0, 10.0]
[-15.0, 25.0]
[-5.0, 0.0, 5.0, 10.0, 25.0]
```

#### 分步讲解

1. **四分位距衡量中间一半的跨度**

   对应代码为 `width = third - first`。Q1为25%分位数、Q3为75%，IQR=Q3-Q1。本例Q1=0、Q3=10，所以IQR=10。
2. **按明确策略选择边界**

   对应代码为 `multiplier = 1.5`。常用界限`Q1-1.5*IQR`与`Q3+1.5*IQR`，本例[-15,25]。系数是处理约定，不是要求所有任务都删越界记录；此例选择clip，保持记录数。

#### 动手实验

将 `multiplier = 1.5` 改为 `multiplier = 3.0`。改变策略系数，预测边界与100的截断值。

#### 理解题

Q1=2、Q3=6，IQR是多少？

- A. 4
- B. 8

<details>
<summary>查看答案</summary>

**A. 4**

IQR是两个分位数的差。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/generated/numpy.quantile.html)


## 原第 08 章 · 随机模拟与统计验证

### 可复现的数据不等于独立重复实验

**原课节 08.04** · **先修** [重现连续两次抽样](index.html#random-state)、[生成均匀样本和正态样本](index.html#random-distributions)

同种子生成两份完全相同的随机数据，能把它们当作两次独立实验吗？

```python
import numpy as np

# 固定种子用于重现样本，不能把重复数据当作独立实验。
first_rng = np.random.default_rng(7)
second_rng = np.random.default_rng(7)
first = first_rng.normal(size=100)
second = second_rng.normal(size=100)
print(np.array_equal(first, second))
```

```text
True
```

#### 分步讲解

1. **独立描述概率关系而非数值不同**

   对应代码为 `print(np.array_equal(first, second))`。概率模型里独立意味着一个变量取值不改变另一个变量的概率分布。两份完全复制的模拟数据不能作为独立重复实验；两个结果不同也不能证明独立。
2. **按模拟设计使用随机流**

   对应代码为 `second_rng = np.random.default_rng(7)`。相同种子和调用顺序重现相同数据。连续使用一个生成器可以按独立样本模型模拟多轮，但伪随机算法本身是确定的，数值不同与统计独立不能混为一谈。

#### 动手实验

将 `second_rng = np.random.default_rng(7)` 改为 `second_rng = first_rng`。改成共享并继续同一随机流，预测本例比较，并判断False本身是否证明独立。

#### 理解题

两次生成的数组不相同，能直接证明实验独立吗？

- A. 不能，需检查概率模型与模拟设计
- B. 能，独立就是数值不同

<details>
<summary>查看答案</summary>

**A. 不能，需检查概率模型与模拟设计**

数值比较不能替代概率独立性的定义。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/random/compatibility.html)

### 独立正态变量的线性组合

**原课节 08.13** · **先修** [cov的变量轴与返回矩阵](index.html#covariance-columns)、[单位换算怎样改变方差](#单位换算怎样改变方差)、[可复现的数据不等于独立重复实验](#可复现的数据不等于独立重复实验)

一个标准正态信号混入独立标准正态噪声后，均值和方差怎样计算？

```python
import numpy as np

rng = np.random.default_rng(7)
samples = rng.standard_normal((1000, 2))
amplitude = 0.8
noise = 0.6
x = samples[:, 0]
y = amplitude * x + noise * samples[:, 1]
model_variance = amplitude**2 + noise**2
print(y.shape)
print(round(model_variance, 6))
print(np.allclose(y - amplitude * x, noise * samples[:, 1]))
```

```text
(1000,)
1.0
True
```

#### 分步讲解

1. **standard_normal 生成标准正态样本**

   对应代码为 `rng.standard_normal((1000, 2))`。标准正态的理论均值0、方差1，等同于normal(loc=0,scale=1)。本模型两列独立，独立时协方差为0。
2. **均值线性变化，方差包含平方系数**

   对应代码为 `model_variance = amplitude**2 + noise**2`。独立正态的线性组合仍为正态。y均值0，方差amplitude²+noise²=1，交叉协方差项为0。有限样本均值和方差不必精确等于理论值。

#### 动手实验

将 `noise = 0.6` 改为 `noise = 0.2`。只改变噪声系数，预测理论方差和构造关系检查。

#### 理解题

独立标准正态X、Z的2X+3Z方差是多少？

- A. 13
- B. 5

<details>
<summary>查看答案</summary>

**A. 13**

方差为2²+3²，独立使交叉项为0。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/random/generated/numpy.random.Generator.standard_normal.html)

### 零相关不能一般推出独立

**原课节 08.15** · **先修** [corrcoef返回相关矩阵](index.html#correlation-coefficient)、[可复现的数据不等于独立重复实验](#可复现的数据不等于独立重复实验)、[用布尔数组按条件筛选](index.html#mask-select)

三个等概率状态X=-1、0、1，令Y=X²。相关系数为0，还能说它们独立吗？

```python
import numpy as np

# 三项是等概率的可能状态，不是一次随机抽样。
states = np.array([-1.0, 0.0, 1.0])
values = states**2
correlation = np.corrcoef(states, values)[0, 1]
unconditional = np.mean(values == 0)
conditional = np.mean(values[states == 0] == 0)
print(round(float(correlation), 6))
print(round(float(unconditional), 6))
print(float(conditional))
```

```text
0.0
0.333333
1.0
```

#### 分步讲解

1. **对称关系让线性相关为零**

   对应代码为 `correlation = np.corrcoef(states, values)[0, 1]`。三个值表示等概率的可能状态，不是一次随机抽样。Y为[1,0,1]，正负方向的交叉离均差抵消，协方差及相关系数为0；Y并不是常数。
2. **条件概率变化说明仍有依赖**

   对应代码为 `conditional = np.mean(values[states == 0] == 0)`。Y=0的原概率为1/3；已知X=0后，Y=0概率为1。知道X改变Y的概率，因此不独立。零相关只限制线性关系，不能一般推出独立；联合正态是特殊情形。

#### 动手实验

将 `values = states**2` 改为 `values = states`。改为Y=X，预测相关系数与两个概率，是否变成独立？

#### 理解题

一般情况下，相关系数0足够证明独立吗？

- A. 不够，可能有非线性依赖
- B. 足够，零相关就是独立

<details>
<summary>查看答案</summary>

**A. 不够，可能有非线性依赖**

本例Y由X平方决定，条件概率明显变化。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/generated/numpy.corrcoef.html)

### 正态样本均值的波动会随样本数缩小

**原课节 08.16** · **先修** [独立正态变量的线性组合](#独立正态变量的线性组合)、[整数输入的平均值默认用什么类型](index.html#mean-dtype)、[单位换算怎样改变方差](#单位换算怎样改变方差)

每组25个独立正态观测，单个观测标准差2。组均值标准差还是2吗？

```python
import numpy as np

rng = np.random.default_rng(7)
count = 25
data = rng.normal(loc=10, scale=2, size=(1000, count))
means = data.mean(axis=1)
standard_error = 2 / np.sqrt(count)
interval = np.array([10 - 1.96 * standard_error, 10 + 1.96 * standard_error])
print(means.shape)
print(round(float(standard_error), 6))
print(interval.round(6).tolist())
```

```text
(1000,)
0.4
[9.216, 10.784]
```

#### 分步讲解

1. **均值是独立变量之和再除以n**

   对应代码为 `standard_error = 2 / np.sqrt(count)`。n个独立观测、方差sigma²，其均值方差sigma²/n，标准差sigma/sqrt(n)。这里2/sqrt25=.4，称为均值的标准误。
2. **正态观测的均值分布仍为正态**

   对应代码为 `10 - 1.96 * standard_error`。原观测独立且正态，组均值精确服从均值10、标准差.4的正态分布。±1.96个标准误覆盖约95%的组均值。其它原始分布不能直接套用这一精确正态结论。
3. **概率覆盖不等于实际频数**

   对应代码为 `print(means.shape)`。1000个组均值的形状为(1000,)。实际落在区间内的比例会波动，不保证950组，也不保证每组均值等于10。

#### 动手实验

将 `count = 25` 改为 `count = 100`。只增加每组观测数，预测标准误和理论覆盖区间。

#### 理解题

每组观测数扩大4倍，标准误怎样变化？

- A. 变为一半
- B. 变为四分之一

<details>
<summary>查看答案</summary>

**A. 变为一半**

标准误与sqrt(n)成反比。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/random/generated/numpy.random.Generator.normal.html)

### 二项成功比例的均值和方差

**原课节 08.17** · **先修** [用二项分布模拟多次独立试验的成功次数](index.html#binomial-count)、[单位换算怎样改变方差](#单位换算怎样改变方差)、[可复现的数据不等于独立重复实验](#可复现的数据不等于独立重复实验)

20次机会、每次成功概率.3。成功比例为什么波动，能用正态分布精确描述吗？

```python
import numpy as np

rng = np.random.default_rng(7)
trials = 20
probability = 0.3
rates = rng.binomial(trials, probability, size=1000) / trials
model_variance = probability * (1 - probability) / trials
print(rates.shape)
print(probability, round(model_variance, 6))
print(trials + 1)
```

```text
(1000,)
0.3 0.0105
21
```

#### 分步讲解

1. **二项计数的理论均值np、方差np(1-p)**

   对应代码为 `rng.binomial(trials, probability, size=1000)`。一次0/1试验均值p、方差p(1-p)。n次独立相加，计数均值np、方差np(1-p)。这里成功比例是计数除以n。
2. **除以n使方差除以n平方**

   对应代码为 `model_variance = probability * (1 - probability) / trials`。比例均值p=.3，方差p(1-p)/n=.0105。比例只取0、1/n到1的n+1种值，因此不是严格的连续正态分布。增加模拟次数不会改变原来的离散分布。

#### 动手实验

将 `trials = 20` 改为 `trials = 100`。增加每组机会数，预测比例方差和可取值数量；模拟组数仍1000。

#### 理解题

成功比例的理论均值是多少？

- A. p
- B. n*p

<details>
<summary>查看答案</summary>

**A. p**

计数均值np除以n。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/random/generated/numpy.random.Generator.binomial.html)

### 裁剪正态样本不等于截断正态分布

**原课节 08.20** · **先修** [范围截断与删除越界记录不同](index.html#clip-filter)、[独立正态变量的线性组合](#独立正态变量的线性组合)、[沿轴统计满足条件的位置](index.html#count-nonzero)

把超出±1的数压到端点，是否等于只接受±1以内的正态样本？

```python
import numpy as np

samples = np.array([-2.0, -0.5, 0.0, 0.5, 2.0])
clipped = np.clip(samples, -1, 1)
accepted = samples[(samples >= -1) & (samples <= 1)]
print(clipped.tolist())
print(accepted.tolist())
print(np.count_nonzero(clipped == 1))
```

```text
[-1.0, -0.5, 0.0, 0.5, 1.0]
[-0.5, 0.0, 0.5]
1
```

#### 分步讲解

1. **clip 把越界概率集中到端点**

   对应代码为 `clipped = np.clip(samples, -1, 1)`。五个示意值展示裁剪规则，并非概率抽样。对标准正态Z，clip(Z,-1,1)在1的概率等于P(Z>=1)，约.1587；在-1也形成概率质量。
2. **截断分布是条件接受后重新归一化**

   对应代码为 `accepted = samples[(samples >= -1) & (samples <= 1)]`。截断正态相当于只接受区间内的值，按被接受的概率重新归一化，不把越界样本压到端点。固定一批样本直接筛选会改变数量；实际端点频数不能当作精确理论概率。

#### 动手实验

将 `np.clip(samples, -1, 1)` 改为 `np.clip(samples, -0.5, 0.5)`。只改变裁剪边界，预测裁剪数组和恰好等于1的计数。

#### 理解题

裁剪与条件截断的关键差异是什么？

- A. 裁剪把越界值集中到端点，截断只接受范围内样本
- B. 没有差异，只要输出范围相同

<details>
<summary>查看答案</summary>

**A. 裁剪把越界值集中到端点，截断只接受范围内样本**

相同输出范围不代表相同概率分布。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/generated/numpy.clip.html)
- [条件截断正态分布的说明](https://docs.scipy.org/doc/scipy/reference/generated/scipy.stats.truncnorm.html)

### 按圆面积均匀采样时怎样选择半径

**原课节 08.21** · **先修** [生成均匀样本和正态样本](index.html#random-distributions)、[为每列指定不同的正态分布](index.html#normal-broadcast)、[按容差比较浮点数](index.html#float-isclose)

在单位圆内按面积均匀选点。半径也均匀取0到1，为什么会偏向中心？

```python
import numpy as np

rng = np.random.default_rng(42)
uniform = rng.random(6)
radii = np.sqrt(uniform)
angles = rng.random(6) * (2 * np.pi)
x = radii * np.cos(angles)
y = radii * np.sin(angles)
print(np.allclose(radii**2, uniform))
print(np.allclose(x**2 + y**2, radii**2))
print(0.5**2)
```

```text
True
True
0.25
```

#### 分步讲解

1. **面积随半径平方增加**

   对应代码为 `radii = np.sqrt(uniform)`。半径r的圆占单位圆面积r²。要按面积均匀，P(R<=r)应为r²。令U在[0,1)均匀、R=sqrt(U)，就有这个概率关系；半径直接用U则中心半径.5内概率.5，而面积只有.25。
2. **均匀角度和半径组合成坐标**

   对应代码为 `angles = rng.random(6) * (2 * np.pi)`。pi是圆周率，角度以弧度在[0,2*pi)均匀取样。cos与sin分别给x、y投影。本例用坐标平方和核对半径；6个点不能证明分布均匀，数学概率关系才是规则依据。
3. **有限频数只做近似观察**

   对应代码为 `print(0.5**2)`。半径不超过.5的理论概率是.25。很多点的频数应接近它，有限次采样不保证恰好.25，不以某次频数作为硬断言。

#### 动手实验

将 `radii = np.sqrt(uniform)` 改为 `radii = uniform`。只改变半径规则，预测第一项构造检查，以及中心区域的理论概率。

#### 理解题

单位圆按面积均匀选点时，半径<=0.2的概率是多少？

- A. 0.04
- B. 0.2

<details>
<summary>查看答案</summary>

**A. 0.04**

相应圆面积占比是0.2²。

</details>

- [NumPy 2.4 官方文档](https://numpy.org/doc/2.4/reference/random/generated/numpy.random.Generator.random.html)
