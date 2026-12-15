import torch
from torch import nn

a = nn.Parameter(torch.tensor(4.))
b = nn.Parameter(torch.tensor(4.))
alpha = torch.optim.SGD([a], lr=0.25)
beta = torch.optim.SGD([b], lr=0.25)
scaler = torch.amp.GradScaler("cpu", init_scale=8., growth_interval=1)
early_update = False
scaler.scale(2 * a).backward()
scaler.scale(4 * b).backward()
print("已存梯度", a.grad.item(), b.grad.item())
scaler.step(alpha)
if early_update:
    scaler.update()
print("第二个 step 的倍率", scaler.get_scale())
scaler.step(beta)
if not early_update:
    scaler.update()
print("更新后的权重", a.item(), b.item())
