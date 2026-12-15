import torch
from torch import nn

layer = nn.Linear(4, 1, bias=False)
weight = layer.weight
mean = 2.0
std = 0.25
torch.manual_seed(24)
returned = nn.init.normal_(weight, mean=mean, std=std)
torch.manual_seed(24)
standard = torch.empty_like(weight).normal_()
expected = mean + std * standard
print("原参数", returned is weight, layer.weight is weight)
print("仍可求导", weight.requires_grad, weight.is_leaf)
print("对应均值和标准差", torch.allclose(weight, expected))
print("全部等于均值", bool((weight == mean).all()))
