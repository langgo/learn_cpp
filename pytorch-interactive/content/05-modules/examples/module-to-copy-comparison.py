from copy import deepcopy

import torch
from torch import nn

model = nn.Linear(2, 1, bias=False)
with torch.no_grad():
    model.weight.copy_(torch.tensor([[2., -1.]]))

duplicate = True
comparison = (deepcopy(model) if duplicate else model).to(dtype=torch.float64)
with torch.no_grad():
    comparison.weight.add_(1)

sample = torch.tensor([[4., 2.]])
converted = sample.to(dtype=torch.float64)
print("对照是否仍是原模块", comparison is model)
print("模块权重类型", model.weight.dtype, comparison.weight.dtype)
print("输入类型", sample.dtype, converted.dtype)
try:
    print("原入口评分", model(sample).item())
except RuntimeError as error:
    print("原入口失败", type(error).__name__)
print("对照评分", comparison(converted).item())
