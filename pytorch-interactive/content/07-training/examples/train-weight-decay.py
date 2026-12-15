import torch
from torch import nn

weighted = nn.Parameter(torch.tensor(2.))
plain = nn.Parameter(torch.tensor(2.))
optimizer = torch.optim.SGD([
    {"params": [weighted], "weight_decay": 0.5},
    {"params": [plain]},
], lr=0.25)
loss = weighted + plain
loss.backward()
print("反传", weighted.grad.item(), plain.grad.item())
optimizer.step()
print("更新后", weighted.item(), plain.item())
print("保存的梯度", weighted.grad.item(), plain.grad.item())
