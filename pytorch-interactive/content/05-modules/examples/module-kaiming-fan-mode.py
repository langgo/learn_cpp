import math

import torch
from torch import nn

layer = nn.Linear(8, 2, bias=False)
mode = "fan_in"
nn.init.kaiming_uniform_(layer.weight, mode=mode, nonlinearity="relu")
outputs, inputs = layer.weight.shape
fan = inputs if mode == "fan_in" else outputs
gain = nn.init.calculate_gain("relu")
standard_deviation = gain / math.sqrt(fan)
bound = math.sqrt(3) * standard_deviation
print("权重形状", tuple(layer.weight.shape))
print("参与计算的 fan", fan)
print("正态初始化的标准差", round(standard_deviation, 6))
print("均匀分布的范围上限", round(bound, 6))
print("抽样值在范围内", bool((layer.weight.abs() <= bound).all()))
