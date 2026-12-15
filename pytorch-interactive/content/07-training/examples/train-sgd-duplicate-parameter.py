import warnings

import torch
from torch import nn

w = nn.Parameter(torch.tensor(2.))
left = [w]
right = [w]
parameters = list(dict.fromkeys(left + right))

with warnings.catch_warnings(record=True) as notices:
    warnings.simplefilter("always")
    step = torch.optim.SGD(parameters, lr=0.125, foreach=False, fused=False)
print("重复参数警告", any("duplicate parameters" in str(m.message) for m in notices))

loss = (w - 1).square() + (w - 2).square()
loss.backward()
print("合并梯度", w.grad.item())
step.step()
print("步后权重", w.item())
