import torch
from torch import nn

values = torch.tensor([-1., 0., 1.], dtype=torch.float64)
trained = nn.GELU(approximate="tanh")
use_default = True
# 两路只改变激活公式，输入和精度保持一致。
candidate = nn.GELU() if use_default else nn.GELU(approximate="tanh")
reference = trained(values)
replayed = candidate(values)
print("训练输出", [round(x, 8) for x in reference.tolist()])
print("移植输出", [round(x, 8) for x in replayed.tolist()])
print("逐项通过", torch.isclose(reference, replayed, atol=1.e-10, rtol=0.).tolist())
