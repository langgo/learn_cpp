import torch
from torch import nn

a = nn.Parameter(torch.tensor(1.))
b = nn.Parameter(torch.tensor(0.))
optimizers = [torch.optim.SGD([a], lr=.1), torch.optim.SGD([b], lr=.1)]
scaler = torch.amp.GradScaler("cpu", init_scale=8.)
loss = a.square() + b.sqrt()
scaler.scale(loss).backward()

joint = True
if joint:
    # 分别记录反缩放的结果，再决定是否更新两组。
    for optimizer in optimizers:
        scaler.unscale_(optimizer)
    finite = all(torch.isfinite(parameter.grad).item() for parameter in (a, b))
else:
    finite = True

if finite:
    for optimizer in optimizers:
        scaler.step(optimizer)
scaler.update()
print("参数", round(a.item(), 4), b.item())
print("下一步倍率", scaler.get_scale())
