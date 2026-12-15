import torch
from torch import nn

scores = torch.tensor([1.0, 1.5, 2.0], dtype=torch.float64)
threshold = 3.0
# 逐项比较 beta * x 与 threshold。
opening = nn.Softplus(beta=2.0, threshold=threshold)
result = opening(scores)
print([round(value, 4) for value in result.tolist()])
print("本例直接取原值", (result == scores).tolist())
