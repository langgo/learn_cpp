import warnings

import torch
from torch import nn

layer = nn.Linear(2, 1, bias=False)
with torch.no_grad():
    layer.weight.zero_()
optimizer = torch.optim.SGD(layer.parameters(), lr=1.)
layer(torch.tensor([[3., 4.]])).sum().backward()

make_list = True
params = list(layer.parameters()) if make_list else layer.parameters()
print("日志梯度", [parameter.grad.tolist() for parameter in params])
with warnings.catch_warnings(record=True) as caught:
    warnings.simplefilter("always")
    norm = nn.utils.clip_grad_norm_(params, 1.)
optimizer.step()
print("裁剪警告", any("empty generator" in str(w.message) for w in caught))
print("原范数", norm.item())
print("新权重", [round(v, 3) for v in layer.weight.flatten().tolist()])
