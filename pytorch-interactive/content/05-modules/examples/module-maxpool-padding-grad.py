import torch
from torch import nn
from torch.nn import functional as F

for explicit in (False, True):
    x = torch.tensor([[[-3.0, -2.0, -4.0]]], requires_grad=True)
    if explicit:
        output = nn.MaxPool1d(3, stride=1)(F.pad(x, (1, 1), value=0))
    else:
        output = nn.MaxPool1d(3, stride=1, padding=1)(x)
    output.sum().backward()
    print("显式补零", explicit, "输出", output.flatten().tolist())
    print("输入梯度", x.grad.flatten().tolist())
