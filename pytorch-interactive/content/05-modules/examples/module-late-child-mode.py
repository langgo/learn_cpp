import torch
from torch import nn

def inspect(parent, x):
    print(parent.training, parent.child.training, parent.child(x).tolist())

x = torch.tensor([3.0, 4.0])
parent = nn.Module()
parent.eval()
parent.child = nn.Dropout(p=1.0)
inspect(parent, x)

# 构建完成后，统一设置当前模块树的模式。
parent.eval()
inspect(parent, x)
