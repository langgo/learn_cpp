import torch
from torch import nn

early = nn.Parameter(torch.tensor(1.0))
later = nn.Parameter(torch.tensor(2.0), requires_grad=False)
optimizer = torch.optim.SGD([early], lr=0.25)

def step():
    optimizer.zero_grad(set_to_none=True)
    loss = 0.5 * (early + later).square()
    loss.backward()
    optimizer.step()

step()
print(early.item(), later.item())
later.requires_grad_(True)
optimizer.add_param_group({"params": [later], "lr": 0.125})
step()
print(later.grad.item(), early.item(), later.item())
