from math import log
import torch
from torch import nn

head = nn.Linear(1, 2, dtype=torch.float64)
with torch.no_grad():
    head.weight.zero_()
    head.bias.copy_(torch.tensor([2.0, 0.0], dtype=torch.float64))

raw = head(torch.ones((1, 1), dtype=torch.float64))
lower = raw[:, 0]
gap = nn.Softplus()(raw[:, 1])
upper = lower + gap
interval = torch.stack((lower, upper), dim=1)
print("区间", tuple(interval.shape), [[round(v, 6) for v in row] for row in interval.tolist()])
print("上界是 2+ln(2)", abs(upper.item() - (2 + log(2))) < 1e-12)

direct, = torch.autograd.grad(upper.sum(), head.bias, retain_graph=True)
print("上界梯度", direct.tolist())
target = torch.tensor([[0.0, 4.0]], dtype=torch.float64)
(interval - target).square().mean().backward()
print("端点损失梯度", [round(v, 6) for v in head.bias.grad.tolist()])
