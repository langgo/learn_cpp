import math

import torch
from torch import nn

weight = torch.empty(2, 8)
reference = torch.empty_like(weight)
gain = 1.0
torch.manual_seed(19)
nn.init.xavier_uniform_(reference, gain=1.0)
torch.manual_seed(19)
nn.init.xavier_uniform_(weight, gain=gain)
outputs, inputs = weight.shape
bound = gain * math.sqrt(6 / (inputs + outputs))
print("输入、输出和范围", inputs, outputs, round(bound, 6))
print("同种子缩放", torch.allclose(weight, reference * gain))
print("在均匀范围内", bool((weight.abs() <= bound).all()))
