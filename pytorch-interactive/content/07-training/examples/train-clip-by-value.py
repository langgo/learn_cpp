import torch
from torch import nn

p = nn.Parameter(torch.zeros(2))
step = torch.optim.SGD([p], lr=0.5)
(p * torch.tensor([3., 4.])).sum().backward()
nn.utils.clip_grad_norm_([p], 1.0)
print("梯度", [round(x, 4) for x in p.grad.tolist()])
step.step()
print("步后参数", [round(x, 4) for x in p.tolist()])
print("位移长度", round(p.norm().item(), 4))
