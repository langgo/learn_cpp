import torch
from torch import nn
from torch.nn import functional as F

base = torch.tensor(3., requires_grad=True)
derived = torch.stack((base, 2 * base)).reshape(1, 2)
weight = derived
score = F.linear(torch.tensor([[2., 1.]]), weight).sum()
base_grad, weight_grad = torch.autograd.grad(score, (base, weight), allow_unused=True)
print("分数", score.item())
print("权重是叶子", weight.is_leaf)
print("原标量梯度", None if base_grad is None else base_grad.item())
print("权重梯度", weight_grad.tolist())
