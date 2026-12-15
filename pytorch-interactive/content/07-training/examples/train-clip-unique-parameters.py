import torch
from torch import nn

model = nn.Module()
model.left = nn.Linear(1, 1, dtype=torch.float64)
model.right = nn.Linear(1, 1, bias=False, dtype=torch.float64)
model.right.weight = model.left.weight
weight, bias = model.left.weight, model.left.bias
with torch.no_grad():
    weight.zero_()
    bias.zero_()

use_unique = True
optimizer = torch.optim.SGD(model.parameters(), lr=0.25)
(weight * 3 + bias * 4).sum().backward()
params = (list(model.parameters()) if use_unique else
          list(model.left.parameters()) + list(model.right.parameters()))
original_norm = nn.utils.clip_grad_norm_(params, 2.5, foreach=False)
print("列表长度与原始范数", len(params), round(original_norm.item(), 6))
print("裁剪梯度", [round(p.grad.item(), 6) for p in (weight, bias)])
optimizer.step()
print("参数", [round(p.item(), 6) for p in (weight, bias)])
