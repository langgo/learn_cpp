import torch
from torch import nn

old = nn.Parameter(torch.zeros((), dtype=torch.float64))
new = nn.Parameter(torch.zeros((), dtype=torch.float64))
optimizer = torch.optim.SGD([{"params": [old]}, {"params": [new]}], lr=.125, momentum=.75)
keep_old_momentum = True
# 旧组的上下界相等，新组从 .75 向 .25 循环。
low = [.75, .25] if keep_old_momentum else [.25, .25]
schedule = torch.optim.lr_scheduler.CyclicLR(
    optimizer, base_lr=.125, max_lr=.5, step_size_up=2, step_size_down=2,
    base_momentum=low, max_momentum=[.75, .75],
)
for index in range(3):
    optimizer.zero_grad()
    ((old - 4).square() + (new - 4).square()).div(2).backward()
    rates = [group["lr"] for group in optimizer.param_groups]
    momentum = [group["momentum"] for group in optimizer.param_groups]
    optimizer.step()
    print(index + 1, rates, momentum, [old.item(), new.item()])
    schedule.step()
