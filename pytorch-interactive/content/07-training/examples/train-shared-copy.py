from copy import deepcopy
import torch
from torch import nn

first = nn.Linear(1, 1, bias=False)
with torch.no_grad():
    first.weight.fill_(2)
second = first
heads = nn.ModuleList([first, second])
print("同一权重", heads[0].weight is heads[1].weight)
print("参数个数", len(list(heads.parameters())))

x = torch.ones(1, 1)
targets = (1, 3)
loss = sum((layer(x) - target).square().sum() / 2 for layer, target in zip(heads, targets))
loss.backward()
print("梯度", [p.grad.item() for p in heads.parameters()])
torch.optim.SGD(heads.parameters(), lr=1).step()
print("输出", [layer(x).item() for layer in heads])
